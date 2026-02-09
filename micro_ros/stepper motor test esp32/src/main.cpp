#include <Arduino.h>

// put function declarations here:

void setup() {
  // put your setup code here, to run once:
  pinMode(25, OUTPUT);
  pinMode(26, OUTPUT);

  digitalWrite(26, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(25, HIGH);
  delayMicroseconds(500);
  digitalWrite(25, LOW);
  delayMicroseconds(500);
}
