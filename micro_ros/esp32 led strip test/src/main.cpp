#include <Arduino.h>
#include "FastLED.h"

#define ledPin 16
#define ledNum 24

CRGB leds[ledNum];
char colour ;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  FastLED.addLeds<WS2812, ledPin, GRB>(leds, ledNum);
  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("Enter the Colour : ");
  while(Serial.available()==0){}
  colour = Serial.read();
  Serial.println(colour);

  if(colour == 'r'){
    for(int i =0; i<ledNum; i++){
      leds[i] = CRGB(255, 0, 0);
      FastLED.show();
      delay(10);
    }
  }

  else if(colour == 'b'){
    for(int i =0; i<ledNum; i++){
      leds[i] = CRGB(0, 0, 255);
      FastLED.show();
      delay(10);
    }
  }

  else if(colour == 'g'){
    for(int i =0; i<ledNum; i++){
      leds[i] = CRGB(0, 255, 0);
      FastLED.show();
      delay(10);
    }
  }

  else if(colour == 'y'){
    for(int i =0; i<ledNum; i++){
      leds[i] = CRGB(255, 255, 0);
      FastLED.show();
      delay(10);
    }
  }
  
  else if(colour == 'p'){
    for(int i =0; i<ledNum; i++){
      leds[i] = CRGB(150, 0, 255);
      FastLED.show();
      delay(10);
    }
  }

  else if(colour == 'o'){
    for(int i =0; i<ledNum; i++){
      leds[i] = CRGB(255, 90, 0);
      FastLED.show();
      delay(10);
    }
  }

  // else if(colour == 'x'){
  //   int a = 60;
  //   // int i,j;
  //   while(a>0){
  //     for(int i = 43; i>=a; i = i - 1){
  //       leds[i] = CRGB(255, 150, 150);
  //       FastLED.show();
  //   // delay(8);
  //     }
  //     for(int j = 0; j<=43; j = j+1){
  //       leds[j]= CRGB(0,0,0);
  //       FastLED.show();
  //     }
  //     a--;
  //   }


  //   for(int i = 43; i>=0; i--){
  //       leds[i] = CRGB(0, 0, 255);
  //       FastLED.show();
  //       delay(8);
  //       // leds[i] = CRGB(0, 0, 0);
  //     }
  //     delay(2000);
  //   for(int i = 0; i<=43; i++){
  //     leds[i] = CRGB(0, 0, 0);
  //     FastLED.show();
  //     // delay(10);
  //     // leds[i] = CRGB(0, 0, 0);
  //   }

  // }
}
