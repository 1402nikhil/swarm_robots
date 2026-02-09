#include <Arduino.h>

// defines pins
#define stepPin 3
#define dirPin 5
#include <AccelStepper.h>

AccelStepper stepper(1, stepPin, dirPin); // use functions to step
long start = 0;

void setup() {
  // put your setup code here, to run once:
  stepper.setMaxSpeed(20000.0);	
  stepper.setAcceleration(10.0f);
  pinMode(13, OUTPUT);
  // pinMode(stepPin, OUTPUT);
  // pinMode(dirPin, OUTPUT);
    // stepper.setCurrentPosition(0);
  // stepper.stop();
  // digitalWrite(dirPin, HIGH);
    start = millis();
}

void loop() {
  // put your main code here, to run repeatedly:

    if(millis() - start > 5000){
      // digitalWrite(13, HIGH);
      stepper.setSpeed(5000.0f);
      stepper.runSpeed();
    }
    else{
      stepper.setSpeed(5000.0f);
      stepper.runSpeed();
    }

    // if(millis() - start > 5000){
    //   digitalWrite(stepPin, HIGH);
    //   delayMicroseconds(20);
    //   digitalWrite(stepPin, LOW);
    //   delayMicroseconds(20);

    // }
    // else{
    //   digitalWrite(stepPin, HIGH);
    //   delayMicroseconds(100);
    //   digitalWrite(stepPin, LOW);
    //   delayMicroseconds(100);
    // }

  // delay(5000);
  // stepper.setSpeed(16000);
  // stepper.runSpeed();
  // while(1);

}
