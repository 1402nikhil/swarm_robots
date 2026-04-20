#include <Arduino.h>
#include "FastAccelStepper.h"
#include "Wire.h"

#define SDA_PIN 21
#define SCL_PIN 22
#define SLAVE_ADD 8

// #define ENCODER_0_PIN_A 18  //A8  //left encoder
// #define ENCODER_0_PIN_B 19  //A9

// As in StepperDemo for Motor 1 on ESP32

#define leftDirPinStepper 16
#define leftStepPinStepper 4  //tx2
#define rightDirPinStepper 2  //rx2
#define rightStepPinStepper 15

FastAccelStepperEngine engine = FastAccelStepperEngine();
FastAccelStepper *leftStepper = NULL;
FastAccelStepper *rightStepper = NULL;

uint8_t speed[5] = {0};
uint16_t left_wheel_vel = 0, right_wheel_vel = 0, dir = 0;
bool flag = false;

void motor_speed(){
  left_wheel_vel = speed[1];
  left_wheel_vel = (left_wheel_vel << 8) | speed[0];
  right_wheel_vel = speed[3];
  right_wheel_vel = (right_wheel_vel << 8) | speed[2];
  dir = speed[4];

  if(left_wheel_vel == 0) leftStepper->stopMove();
  else{
    leftStepper->setSpeedInHz(left_wheel_vel);
    if(!(dir & B00000001)) leftStepper->runForward();
    else leftStepper->runBackward();
  }

  if(right_wheel_vel == 0) rightStepper->stopMove();
  else{
    rightStepper->setSpeedInHz(right_wheel_vel);
    if(!(dir & B00000010)) rightStepper->runBackward();
    else rightStepper->runForward();
  }

  flag = false;
}

void receiveEvent(int howMany) {

  (void)howMany;
  if (Wire.available()) {  // loop through all but the last
    Wire.readBytes(speed, 5);         // receive byte as a character
  }
  flag = true;
}

// void encoder_callback_0() {
//     bool A = digitalRead(ENCODER_0_PIN_A);
//     bool B = digitalRead(ENCODER_0_PIN_B);

//     if (A != last_A0) {
//         if (A == B) {
//             encoder_count++;
//         } else {
//             encoder_count--;
//         }
//         last_A0 = A;
//     }
// }

void setup() {
  // Serial.begin(115200);
  // Serial.println("START");

  Wire.begin(SLAVE_ADD);  // new syntax: join i2c bus (address required for slave)
  Wire.onReceive(receiveEvent);             // register event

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

}

void loop() {
  // we are using non-blocking mode to demonstrate, how to use that
  if(flag == true) motor_speed();


  // Serial.print(left_wheel_vel);
  // Serial.print("  ");
  // Serial.println(right_wheel_vel);

  // delay(100);
       
}
