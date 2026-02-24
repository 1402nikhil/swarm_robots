#include <Arduino.h>

#include "Wire.h"

#include <micro_ros_platformio.h>
#include <rmw_microros/rmw_microros.h>

#include <rcl/rcl.h>
#include <rcl/time.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

#include <std_msgs/msg/int32.h>
#include <std_msgs/msg/float32_multi_array.h>
#include <std_msgs/msg/u_int16_multi_array.h>
#include <std_msgs/msg/bool.h>
#include <geometry_msgs/msg/twist.h>
#include <sensor_msgs/msg/range.h>
#include "rosidl_runtime_c/string_functions.h"

#if !defined(MICRO_ROS_TRANSPORT_ARDUINO_SERIAL)
#error This example is only avaliable for Arduino framework with serial transport.
#endif

#define left_stepPin PB13   //B13
#define left_dirPin PB12    //B12
#define right_stepPin PA7  //A7
#define right_dirPin PB0   //B0

#define ENCODER_0_PIN_A PA8  //A8  //left encoder
#define ENCODER_0_PIN_B PA9  //A9
#define ENCODER_1_PIN_A PB3  //B3  //right encoder
#define ENCODER_1_PIN_B PB4  //B4

#define SLAVE_ADD 8

rcl_publisher_t encoder_readings_pub_;

rcl_subscription_t wheel_vel_sub_;

std_msgs__msg__Float32MultiArray encoder_readings_;
std_msgs__msg__UInt16MultiArray wheel_vel_;

rclc_executor_t executor;
rclc_support_t support;
rcl_allocator_t allocator;

rcl_node_t mc_node;

rcl_timer_t encoder_readings_timer;
rcl_timer_t step_timer;

volatile int32_t encoder_count[2] = {0};
volatile bool last_A0 = 0;
volatile bool last_A1 = 0;

float encoder_readings_buf[2];
uint16_t wheel_vel_buff[4];

uint16_t left_wheel_vel = 0, left_wheel_dir = 0, right_wheel_vel = 0, right_wheel_dir = 0;
uint8_t right_speed[2] = {0}, left_speed[2] = {0}, speed[5] = {20, 20, 20, 20, 20};
long st = 0;
long last_nav_cmd_time = 0;
bool send_vel_flag = false;

enum states {
  WAITING_AGENT,
  AGENT_AVAILABLE,
  AGENT_CONNECTED,
  AGENT_DISCONNECTED
} state;

HardwareTimer *MyTim = new HardwareTimer(TIM2);

#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){error_loop();}}
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){}}

#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){error_loop();}}
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if((temp_rc != RCL_RET_OK)){}}
#define EXECUTE_EVERY_N_MS(MS, X)  do { \
  static volatile int64_t init = -1; \
  if (init == -1) { init = uxr_millis();} \
  if (uxr_millis() - init > MS) { X; init = uxr_millis();} \
} while (0)\

// Error handle loop
void error_loop() {
  while(1) {
    delay(100);
  }
}

void enc_read_callback(rcl_timer_t * timer, int64_t last_call_time) {
  RCLC_UNUSED(last_call_time);
  if (timer != NULL) {
    RCSOFTCHECK(rcl_publish(&encoder_readings_pub_, &encoder_readings_, NULL));
  }
}

void wheel_vel_callback(const void * msgin)
{  
  if(msgin == NULL){
    return;
  }
  const std_msgs__msg__UInt16MultiArray * msg = (const std_msgs__msg__UInt16MultiArray *)msgin;

  if((msg->data.data == NULL) || (msg->data.size < 2)){
    return;
  }

  left_wheel_vel = msg->data.data[0];
  left_wheel_dir = msg->data.data[1];
  right_wheel_vel = msg->data.data[2];
  right_wheel_dir = msg->data.data[3];

  speed[0] = left_wheel_vel & B11111111;
  speed[1] = left_wheel_vel >> 8;
  speed[2] = right_wheel_vel & B11111111;
  speed[3] = right_wheel_vel >> 8;
  speed[4] = left_wheel_dir | (right_wheel_dir << 1);

  send_vel_flag = true;

  last_nav_cmd_time = millis();
}

void encoder_callback_0() {
    bool A = digitalRead(ENCODER_0_PIN_A);
    bool B = digitalRead(ENCODER_0_PIN_B);

    if (A != last_A0) {
        if (A == B) {
            encoder_count[0]++;
        } else {
            encoder_count[0]--;
        }
        last_A0 = A;
    }
}

void encoder_callback_1() {
    bool A = digitalRead(ENCODER_1_PIN_A);
    bool B = digitalRead(ENCODER_1_PIN_B);

    if (A != last_A1) {
        if (A == B) {
            encoder_count[1]++;
        } else {
            encoder_count[1]--;
        }
        last_A1 = A;
    }
}

void encoderReadings(){
  encoder_readings_.data.data[0] = encoder_count[0];
  encoder_readings_.data.data[1] = encoder_count[1];
}

// void moveMotors(rcl_timer_t * timer, int64_t last_call_time){
//   RCLC_UNUSED(last_call_time);
//   if (timer != NULL) {
//     left_stepper.setSpeed(left_wheel_vel);
//     left_stepper.runSpeed();

//     right_stepper.setSpeed(right_wheel_vel);
//     right_stepper.runSpeed();
//   }
//   digitalWrite(PC13, HIGH);
// }

bool create_entities()
{
  allocator = rcl_get_default_allocator();

  //create init_options
  RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));

  // create node
  RCCHECK(rclc_node_init_default(&mc_node, "micro_ros_node", "", &support));

  // create publisher
  RCCHECK(rclc_publisher_init_default(
    &encoder_readings_pub_,
    &mc_node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Float32MultiArray),
    "wheel_encoders"));

  // create subscriber
  RCCHECK(rclc_subscription_init_default(
    &wheel_vel_sub_,
    &mc_node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, UInt16MultiArray),
    "wheel_velocity"));

  // create timer,
  const unsigned int timer_timeout = 10;
  RCCHECK(rclc_timer_init_default(
    &encoder_readings_timer,
    &support,
    RCL_MS_TO_NS(timer_timeout),
    enc_read_callback));

  // // create timer,
  // const unsigned int step_timer_timeout = 1;
  // RCCHECK(rclc_timer_init_default(
  //   &step_timer,
  //   &support,
  //   RCL_MS_TO_NS(step_timer_timeout),
  //   moveMotors));

  // create executor
  executor = rclc_executor_get_zero_initialized_executor();
  RCCHECK(rclc_executor_init(&executor, &support.context, 2, &allocator));
  
  RCCHECK(rclc_executor_add_timer(&executor, &encoder_readings_timer));

  // RCCHECK(rclc_executor_add_timer(&executor, &step_timer));
  
  RCCHECK(rclc_executor_add_subscription(&executor, &wheel_vel_sub_, &wheel_vel_, &wheel_vel_callback, ON_NEW_DATA));

  return true;
}

void destroy_entities()
{
  rmw_context_t * rmw_context = rcl_context_get_rmw_context(&support.context);
  (void) rmw_uros_set_context_entity_destroy_session_timeout(rmw_context, 0);

  rcl_subscription_fini(&wheel_vel_sub_, &mc_node);
  rcl_publisher_fini(&encoder_readings_pub_, &mc_node);
  rcl_timer_fini(&encoder_readings_timer);
  // rcl_timer_fini(&step_timer);
  rclc_executor_fini(&executor);
  rcl_node_fini(&mc_node);
  rclc_support_fini(&support);
}

void setup() {
  // Configure serial transport
  Serial.begin(115200);
  set_microros_serial_transports(Serial);
  delay(2000);

  pinMode(PC13, OUTPUT);

  Wire.begin();

  state = WAITING_AGENT;

  create_entities();

  pinMode(ENCODER_0_PIN_A, INPUT_PULLUP);
  pinMode(ENCODER_0_PIN_B, INPUT_PULLUP);
  pinMode(ENCODER_1_PIN_A, INPUT_PULLUP);
  pinMode(ENCODER_1_PIN_B, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(ENCODER_0_PIN_A), encoder_callback_0, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_1_PIN_A), encoder_callback_1, CHANGE);


  // encoder_readings_ = { .data = { .data = NULL, .size = 0, .capacity = 0}};
  encoder_readings_.data.size = 2;
  encoder_readings_.data.capacity = 2;
  encoder_readings_.data.data = encoder_readings_buf;
  
  wheel_vel_.data.size = 4;
  wheel_vel_.data.capacity = 4;
  wheel_vel_.data.data = wheel_vel_buff;
  st = millis();
}

void loop() {
  
  encoderReadings();

  if(((millis() - st) > 30) && send_vel_flag == true)
  {
    Wire.beginTransmission(SLAVE_ADD);  // transmit to device #8
    Wire.write(speed, sizeof(speed));                      // sends one byte
    Wire.endTransmission();             // stop transmitting
    st = millis();
  }

  // moveMotors();

    // left_stepper.runSpeed();
    // right_stepper.runSpeed();

  // switch (state) {
  //   case WAITING_AGENT:
  //     EXECUTE_EVERY_N_MS(500, state = (RMW_RET_OK == rmw_uros_ping_agent(100, 1)) ? AGENT_AVAILABLE : WAITING_AGENT;);
  //     break;
  //   case AGENT_AVAILABLE:
  //     state = (true == create_entities()) ? AGENT_CONNECTED : WAITING_AGENT;
  //     if (state == WAITING_AGENT) {
  //       destroy_entities();
  //     };
  //     break;
  //   case AGENT_CONNECTED:
  //     EXECUTE_EVERY_N_MS(200, state = (RMW_RET_OK == rmw_uros_ping_agent(100, 1)) ? AGENT_CONNECTED : AGENT_DISCONNECTED;);
  //     if (state == AGENT_CONNECTED) {
  //       rclc_executor_spin_some(&executor, RCL_MS_TO_NS(10));
  //     }
  //     break;
  //   case AGENT_DISCONNECTED:
  //     destroy_entities();
  //     state = WAITING_AGENT;
  //     break;
  //   default:
  //     break;
  // }

  // if(state == WAITING_AGENT || state == AGENT_AVAILABLE || state == AGENT_DISCONNECTED || (millis() - last_nav_cmd_time) > 2000) {

  // }

  rclc_executor_spin_some(&executor, RCL_MS_TO_NS(10));
}