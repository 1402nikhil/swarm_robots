#include <Arduino.h>
void setup() {
 
  Serial.begin(9600);
}
 
void loop() {
 
  float average = 0;
  for(int i = 0; i < 1000; i++) {
    // average = average + (.0264 * analogRead(A0) -13.51) / 1000;
    average = average + (.044 * analogRead(A0) -3.78) / 1000;//this is 
    //for the 5A mode, if 20A or 30A mode, need to modify this formula to 
    //(.19 * analogRead(A0) -25) for 20A mode and 
    //(.044 * analogRead(A0) -3.78) for 30A mode
    delay(1);
  }
  Serial.println(average);  
}

// #include <Arduino.h>

// void setup() {
 
//   Serial.begin(115200);
//   pinMode(PB0, INPUT);
// }
 
// void loop() {
 
//   // float average = 0;
//   // for(int i = 0; i < 1000; i++) {
//   //   int val = analogRead(PB0);
//     // average = average + (0.0264 * val -13.51) / 1000;//this is 
//   //   //for the 5A mode, if 20A or 30A mode, need to modify this formula to 
//   //   //(.19 * analogRead(A0) -25) for 20A mode and 
//   //   //(.044 * analogRead(A0) -3.78) for 30A mode
//   //   // Serial.println(val);
//   //   delay(1);
//   // }
//   int val = analogRead(PB0);
//   float volt = (val * 5) / 1023;
//   float current = (volt - 2.5) / 0.185;
//   Serial.print(val);
//   Serial.print("  ");
//   Serial.print(volt);
//   Serial.print("  ");
//   Serial.println(current);

//   delay(300);
// }