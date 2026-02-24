#include <Arduino.h>

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(A0, INPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);

  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  analogWrite(5, 100);

}

void loop() {
  // put your main code here, to run repeatedly:
  int val = analogRead(A0);
    Serial.print(">");

  Serial.print("val:");
  Serial.print(val);
  Serial.println();
  // delay(100);
}