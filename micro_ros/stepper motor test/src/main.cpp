// #include <Arduino.h>
// // #include "FastAccelStepper.h"

// // As in StepperDemo for Motor 1 on AVR
// // #define dirPinStepper    5
// // #define enablePinStepper 6
// // #define stepPinStepper   9  // OC1A in case of AVR

// // As in StepperDemo for Motor 1 on ESP32
// #define dirPinStepper PB12
// // #define enablePinStepper 26
// #define stepPinStepper PB13

// // FastAccelStepperEngine engine = FastAccelStepperEngine();
// // FastAccelStepper *stepper = NULL;

// int val = 0;
// long st = 0;
// bool flag = false;

// void setup() {
//   Serial.begin(115200);
//   Serial.println("START");

//   pinMode(stepPinStepper, OUTPUT);
//   pinMode(dirPinStepper, OUTPUT);

//   digitalWrite(dirPinStepper, HIGH);

//   // engine.init();

//   // stepper = engine.stepperConnectToPin(stepPinStepper, DRIVER_RMT);

//   // if (stepper) {
//   //   Serial.println("HAVE STEPPER");
//   //   stepper->setDirectionPin(dirPinStepper);
//   //   stepper->setEnablePin(enablePinStepper);
//   //   stepper->setAutoEnable(true);

//   //   // If auto enable/disable need delays, just add (one or both):
//   //   // stepper->setDelayToEnable(50);
//   //   // stepper->setDelayToDisable(1000);

//   //   // speed up in ~0.025s, which needs 625 steps without linear mode
//   //   // stepper->setSpeedInHz(50000);
//   //   // stepper->setAcceleration(500);
//   // } else {
//   //   while (true) {
//   //     Serial.println("NO STEPPER");
//   //     delay(1000);
//   //   }
//   // }
//   st = micros();
// }

// void loop() {
//   // we are using non-blocking mode to demonstrate, how to use that
//     if(Serial.available()){
//       val = Serial.parseInt();
//       Serial.println(val);
//       // stepper->setSpeedInHz(val);
//       // stepper->runForward();
//       flag = true;
//     }

//     if(((micros() - st) > val) && flag == true){
//       digitalWrite(stepPinStepper, HIGH);
//       delayMicroseconds(10);
//       digitalWrite(stepPinStepper, LOW);
//       st = micros();
//     }
       
// }

// #include <Arduino.h>

// #define leftDirPinStepper    PA6
// #define leftStepPinStepper   PA5
// #define rightDirPinStepper    PB0 //PB0
// #define rightStepPinStepper   PA7 //PA7

// // FastAccelStepperEngine engine = FastAccelStepperEngine();
// // FastAccelStepper *stepper = NULL;
// HardwareTimer *LeftTim = new HardwareTimer(TIM3);
// // HardwareTimer *RightTim = new HardwareTimer(TIM2);

// uint8_t val = 10;
// long st = 0;
// bool flag = false;
// int acc = 50;
// int speed = 1000;

// void leftCallback(){
//   digitalWrite(leftStepPinStepper, HIGH);
//   digitalWrite(rightStepPinStepper, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(leftStepPinStepper, LOW);
//   digitalWrite(rightStepPinStepper, LOW);
// }

// void rightCallback(){
//   digitalWrite(rightStepPinStepper, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(rightStepPinStepper, LOW);
// }


// void setup() {
//   Serial.begin(115200);
//   Serial.println("START");

//   pinMode(leftStepPinStepper, OUTPUT);
//   pinMode(leftDirPinStepper, OUTPUT);
//   pinMode(rightStepPinStepper, OUTPUT);
//   pinMode(rightDirPinStepper, OUTPUT);

//   pinMode(PC13, OUTPUT);

//   digitalWrite(leftDirPinStepper, HIGH);
//   digitalWrite(rightDirPinStepper, HIGH);

//   LeftTim->setOverflow(1000, MICROSEC_FORMAT); // Start at 1Hz (1 second)
//   LeftTim->attachInterrupt(leftCallback);
//   LeftTim->pause();

//   // RightTim->setOverflow(1000, MICROSEC_FORMAT); // Start at 1Hz (1 second)
//   // RightTim->attachInterrupt(rightCallback);
//   // RightTim->pause();
// }

// void loop() {
//   // we are using non-blocking mode to demonstrate, how to use that
//     if(Serial.available()){
//       val = Serial.parseInt();
//       Serial.println(val);
//       if(val == 0){
//         LeftTim->pause();
//         // RightTim->pause();
//         digitalWrite(PC13, HIGH);
//       }
//       else{
//         LeftTim->resume();
//         // RightTim->resume();
//         digitalWrite(PC13, LOW);
//       }
//     }

//     if(((millis() - st) > 200) && val != speed){
//       if(abs(val - speed) < acc) speed = val;
//       else if(val > speed) speed += acc;
//       else if(val < speed) speed -= acc;

//       LeftTim->setOverflow(speed, MICROSEC_FORMAT);
//       // RightTim->setOverflow(speed, MICROSEC_FORMAT);
//       st = millis();
//     }

//     if(((micros() - st) > val) && flag == true){
//       st = micros();
//     }
       
// }


#include <Arduino.h>
#include "Wire.h"

#define SDA_PIN 7
#define SCL_PIN 6
#define SLAVE_ADD 8

uint8_t val = 10;

void setup() {
  // delay(2000);
  Serial.begin(115200);
  Serial.println("START");

  Wire.begin();

  pinMode(PC13, OUTPUT);

}

void loop() {
  // we are using non-blocking mode to demonstrate, how to use that
    if(Serial.available()){
      val = Serial.parseInt();
      Serial.println(val);
      if(val == 0){
        digitalWrite(PC13, HIGH);
      }
      else{
        digitalWrite(PC13, LOW);
      }
      Wire.beginTransmission(SLAVE_ADD);  // transmit to device #8
      Wire.write(val);                      // sends one byte
      Wire.endTransmission();             // stop transmitting
    }
       
}