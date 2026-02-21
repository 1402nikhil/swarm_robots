// #include <Arduino.h>
// #include "FastAccelStepper.h"

// // As in StepperDemo for Motor 1 on AVR
// #define dirPinStepper    5
// #define enablePinStepper 6
// #define stepPinStepper   9  // OC1A in case of AVR

// FastAccelStepperEngine engine = FastAccelStepperEngine();
// FastAccelStepper *stepper = NULL;

// int val = 0;

// void setup() {
//   Serial.begin(115200);
//   Serial.println("START");
//   engine.init();

//   stepper = engine.stepperConnectToPin(stepPinStepper);
  
//   if (stepper) {
//     Serial.println("HAVE STEPPER");
//     stepper->setDirectionPin(dirPinStepper);
//     stepper->setEnablePin(enablePinStepper);
//     stepper->setAutoEnable(true);

//     // If auto enable/disable need delays, just add (one or both):
//     // stepper->setDelayToEnable(50);
//     // stepper->setDelayToDisable(1000);

//     // speed up in ~0.025s, which needs 625 steps without linear mode
//     stepper->setSpeedInHz(20000);
//     stepper->setAcceleration(1000);
//   } else {
//     while (true) {
//       Serial.println("NO STEPPER");
//       delay(1000);
//     }
//   }
// }

// void loop() {
//   // we are using non-blocking mode to demonstrate, how to use that
//   if(Serial.available()){
//     val = Serial.parseInt();
//     // if(val == 0) stepper->stopMove();
//     stepper->setSpeedInHz(val);
//   }

//     // int32_t pos = 10000000;
//     if(val == 0) stepper->stopMove();
//     else stepper->runForward();
// }


#include <Arduino.h>
#include <TimerOne.h>

// As in StepperDemo for Motor 1 on AVR
#define dirPinStepper    5
#define enablePinStepper 6
#define stepPinStepper   9  // OC1A in case of AVR

// FastAccelStepperEngine engine = FastAccelStepperEngine();
// FastAccelStepper *stepper = NULL;

int val = 1000;
long st = 0;
bool flag = false;
int acc = 50;
int speed = 1000;

void myCallback(){
  digitalWrite(stepPinStepper, HIGH);
  delayMicroseconds(10);
  digitalWrite(stepPinStepper, LOW);
}

void setup() {
  Serial.begin(115200);
  Serial.println("START");

  pinMode(stepPinStepper, OUTPUT);
  pinMode(dirPinStepper, OUTPUT);

  digitalWrite(dirPinStepper, HIGH);

  Timer1.initialize(val);
  Timer1.attachInterrupt(myCallback);
  Timer1.stop();
}

void loop() {
  // we are using non-blocking mode to demonstrate, how to use that
    if(Serial.available()){
      val = Serial.parseInt();
      Serial.println(val);
      // stepper->setSpeedInHz(val);
      // stepper->runForward();
      if(val == 0) Timer1.stop();
      else{
        // Timer1.setPeriod(val);
        Timer1.start();
      }
    }

    if(((millis() - st) > 200) && val != speed){
      if(abs(val - speed) < acc) speed = val;
      else if(val > speed) speed += acc;
      else if(val < speed) speed -= acc;

      Timer1.setPeriod(speed);
      st = millis();
    }

    if(((micros() - st) > val) && flag == true){
      st = micros();
    }
       
}
