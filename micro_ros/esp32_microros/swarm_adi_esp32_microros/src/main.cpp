#include <Arduino.h>
#include "FastAccelStepper.h"

#include <micro_ros_platformio.h>
#include <rmw_microros/rmw_microros.h>

#include <rcl/rcl.h>
#include <rcl/time.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

#include <std_msgs/msg/u_int16_multi_array.h>
#include "rosidl_runtime_c/string_functions.h"

#define leftDirPinStepper 16  //rx2
#define leftStepPinStepper 4 
#define rightDirPinStepper 2
#define rightStepPinStepper 15

rcl_subscription_t wheel_vel_sub_;

std_msgs__msg__UInt16MultiArray wheel_vel_;

rclc_executor_t executor;
rclc_support_t support;
rcl_allocator_t allocator;

rcl_node_t mc_node;

uint16_t wheel_vel_buff[4];

FastAccelStepperEngine engine = FastAccelStepperEngine();
FastAccelStepper *leftStepper = NULL;
FastAccelStepper *rightStepper = NULL;

uint8_t speed[5] = {0};
uint16_t left_wheel_vel = 0, left_wheel_dir = 0, right_wheel_vel = 0, right_wheel_dir = 0;
bool flag = true;
long last_nav_cmd_time = 0;

enum states {
  WAITING_AGENT,
  AGENT_AVAILABLE,
  AGENT_CONNECTED,
  AGENT_DISCONNECTED
} state;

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

  last_nav_cmd_time = millis();
  flag = true;

  digitalWrite(2, HIGH);
}

void motor_speed(){

  if(left_wheel_vel == 0) leftStepper->stopMove();
  else{
    leftStepper->setSpeedInHz(left_wheel_vel);
    if(!left_wheel_dir) leftStepper->runForward();
    else leftStepper->runBackward();
  }

  if(right_wheel_vel == 0) rightStepper->stopMove();
  else{
    rightStepper->setSpeedInHz(right_wheel_vel);
    if(!right_wheel_dir) rightStepper->runBackward();
    else rightStepper->runForward();
  }

  // digitalWrite(2, HIGH);
  flag = false;
}

bool create_entities()
{
  allocator = rcl_get_default_allocator();

  //create init_options
  RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));

  // create node
  RCCHECK(rclc_node_init_default(&mc_node, "esp32_micro_ros_node", "adi", &support));

  // create subscriber
  RCCHECK(rclc_subscription_init_default(
    &wheel_vel_sub_,
    &mc_node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, UInt16MultiArray),
    "wheel_velocity"));

  // create executor
  executor = rclc_executor_get_zero_initialized_executor();
  RCCHECK(rclc_executor_init(&executor, &support.context, 1, &allocator));
  
  RCCHECK(rclc_executor_add_subscription(&executor, &wheel_vel_sub_, &wheel_vel_, &wheel_vel_callback, ON_NEW_DATA));

  if (rmw_uros_sync_session(1000) != RMW_RET_OK) {
    // Synchronization failed - handle error
  }
  return true;
}

void destroy_entities()
{
  rmw_context_t * rmw_context = rcl_context_get_rmw_context(&support.context);
  (void) rmw_uros_set_context_entity_destroy_session_timeout(rmw_context, 0);

  rcl_subscription_fini(&wheel_vel_sub_, &mc_node);
  rclc_executor_fini(&executor);
  rcl_node_fini(&mc_node);
  rclc_support_fini(&support);
}

void setup() {
  // Configure serial transport
  Serial.begin(115200);
  set_microros_serial_transports(Serial);
  delay(2000);

  pinMode(2, OUTPUT);

  state = WAITING_AGENT;

  engine.init();

  leftStepper = engine.stepperConnectToPin(leftStepPinStepper);
  if (leftStepper) {
    leftStepper->setDirectionPin(leftDirPinStepper);

    leftStepper->setSpeedInHz(1);
    leftStepper->setAcceleration(12000);
  }

  rightStepper = engine.stepperConnectToPin(rightStepPinStepper);
  if (rightStepper) {
    rightStepper->setDirectionPin(rightDirPinStepper);

    rightStepper->setSpeedInHz(1);
    rightStepper->setAcceleration(12000);
  }

  wheel_vel_.data.size = 4;
  wheel_vel_.data.capacity = 4;
  wheel_vel_.data.data = wheel_vel_buff;
}

void loop() {
  // we are using non-blocking mode to demonstrate, how to use that
  if(flag == true) motor_speed();

  // delay(100);

  switch (state) {
    case WAITING_AGENT:
      EXECUTE_EVERY_N_MS(500, state = (RMW_RET_OK == rmw_uros_ping_agent(100, 1)) ? AGENT_AVAILABLE : WAITING_AGENT;);
      break;
    case AGENT_AVAILABLE:
      state = (true == create_entities()) ? AGENT_CONNECTED : WAITING_AGENT;
      if (state == WAITING_AGENT) {
        destroy_entities();
      };
      break;
    case AGENT_CONNECTED:
      EXECUTE_EVERY_N_MS(200, state = (RMW_RET_OK == rmw_uros_ping_agent(100, 1)) ? AGENT_CONNECTED : AGENT_DISCONNECTED;);
      if (state == AGENT_CONNECTED) {
        rclc_executor_spin_some(&executor, RCL_MS_TO_NS(10));
      }
      break;
    case AGENT_DISCONNECTED:
      destroy_entities();
      state = WAITING_AGENT;
      break;
    default:
      break;
  }


  if(state == WAITING_AGENT || state == AGENT_AVAILABLE || state == AGENT_DISCONNECTED || (millis() - last_nav_cmd_time) > 2000) {
    leftStepper->stopMove();
    rightStepper->stopMove();
    last_nav_cmd_time ==millis();
  }
  digitalWrite(2, LOW);
}