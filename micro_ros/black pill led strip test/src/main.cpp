// #include <Arduino.h>
// #include "FastLED.h"

// #define ledPin PB12
// #define ledNum 24

// CRGB leds[ledNum];
// char colour ;

// void setup() {
//   // put your setup code here, to run once:
//   Serial.begin(115200);
//   FastLED.addLeds<WS2812, ledPin, GRB>(leds, ledNum);
//   pinMode(PB13, OUTPUT);
//   digitalWrite(PB13, HIGH);
// }

// void loop() {
//   // put your main code here, to run repeatedly:
//   Serial.println("Enter the Colour : ");
//   while(Serial.available()==0){}
//   colour = Serial.read();
//   Serial.println(colour);

//   if(colour == 'r'){
//     for(int i =0; i<ledNum; i++){
//       leds[i] = CRGB(255, 0, 0);
//       FastLED.show();
//       delay(10);
//     }
//   }

//   else if(colour == 'b'){
//     for(int i =0; i<ledNum; i++){
//       leds[i] = CRGB(0, 0, 255);
//       FastLED.show();
//       delay(10);
//     }
//   }

//   else if(colour == 'g'){
//     for(int i =0; i<ledNum; i++){
//       leds[i] = CRGB(0, 255, 0);
//       FastLED.show();
//       delay(10);
//     }
//   }

//   else if(colour == 'y'){
//     for(int i =0; i<ledNum; i++){
//       leds[i] = CRGB(255, 255, 0);
//       FastLED.show();
//       delay(10);
//     }
//   }
  
//   else if(colour == 'p'){
//     for(int i =0; i<ledNum; i++){
//       leds[i] = CRGB(150, 0, 255);
//       FastLED.show();
//       delay(10);
//     }
//   }

//   else if(colour == 'o'){
//     for(int i =0; i<ledNum; i++){
//       leds[i] = CRGB(255, 90, 0);
//       FastLED.show();
//       delay(10);
//     }
//   }

//   // else if(colour == 'x'){
//   //   int a = 60;
//   //   // int i,j;
//   //   while(a>0){
//   //     for(int i = 43; i>=a; i = i - 1){
//   //       leds[i] = CRGB(255, 150, 150);
//   //       FastLED.show();
//   //   // delay(8);
//   //     }
//   //     for(int j = 0; j<=43; j = j+1){
//   //       leds[j]= CRGB(0,0,0);
//   //       FastLED.show();
//   //     }
//   //     a--;
//   //   }


//   //   for(int i = 43; i>=0; i--){
//   //       leds[i] = CRGB(0, 0, 255);
//   //       FastLED.show();
//   //       delay(8);
//   //       // leds[i] = CRGB(0, 0, 0);
//   //     }
//   //     delay(2000);
//   //   for(int i = 0; i<=43; i++){
//   //     leds[i] = CRGB(0, 0, 0);
//   //     FastLED.show();
//   //     // delay(10);
//   //     // leds[i] = CRGB(0, 0, 0);
//   //   }

//   // }
// }

// NeoPixel Ring simple sketch (c) 2013 Shae Erisson
// Released under the GPLv3 license to match the rest of the
// Adafruit NeoPixel library

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

// Which pin on the Arduino is connected to the NeoPixels?
#define PIN PB12 // On Trinket or Gemma, suggest changing this to 1

// How many NeoPixels are attached to the Arduino?
#define NUMPIXELS 24 // Popular NeoPixel ring size

// When setting up the NeoPixel library, we tell it how many pixels,
// and which pin to use to send signals. Note that for older NeoPixel
// strips you might need to change the third parameter -- see the
// strandtest example for more information on possible values.
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

#define DELAYVAL 500 // Time (in milliseconds) to pause between pixels

void setup() {
  // These lines are specifically to support the Adafruit Trinket 5V 16 MHz.
  // Any other board, you can remove this part (but no harm leaving it):
#if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
  clock_prescale_set(clock_div_1);
#endif
  // END of Trinket-specific code.

  pixels.begin(); // INITIALIZE NeoPixel strip object (REQUIRED)
}

void loop() {
  pixels.clear(); // Set all pixel colors to 'off'

  // The first NeoPixel in a strand is #0, second is 1, all the way up
  // to the count of pixels minus one.
  for(int i=0; i<NUMPIXELS; i++) { // For each pixel...

    // pixels.Color() takes RGB values, from 0,0,0 up to 255,255,255
    // Here we're using a moderately bright green color:
    pixels.setPixelColor(i, pixels.Color(0, 150, 0));

    pixels.show();   // Send the updated pixel colors to the hardware.

    delay(DELAYVAL); // Pause before next pass through loop
  }
}