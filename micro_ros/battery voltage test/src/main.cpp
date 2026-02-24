#include <Arduino.h>

#define iterations 50

void setup() {
  // put your setup code here, to run once:
  pinMode(PA0, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  float avg = 0;
  int val = 0;
  for(int i = 0; i < iterations; i++){
    val = analogRead(PA0);
    avg += val;
  }
  avg = avg / iterations;
  float volts = (avg * 24.15) / 938;

  Serial.print(avg);
  Serial.print("  ");
  Serial.println(volts);

  delay(100);
}
