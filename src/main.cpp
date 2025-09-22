// Le code minimal

#include <FastLED.h>
#include <Arduino.h> 
#include <MicroOscSlip.h>
#define MA_BROCHE_BOUTON 39
#define MA_BROCHE_ANGLE 32

CRGB pixelAtom;

MicroOscSlip<128> monOsc(&Serial);

void setup() {
  Serial.begin(115200);
  pinMode( MA_BROCHE_BOUTON , INPUT );
  FastLED.addLeds<WS2812, 27, GRB>(&pixelAtom, 1); 
  
}

void loop() {
  int maLectureBouton = digitalRead( MA_BROCHE_BOUTON );
  int maLectureAnalogique = analogRead(MA_BROCHE_ANGLE);
  

  monOsc.sendInt( "/but" , maLectureBouton); // Pr le bouton
  monOsc.sendInt( "/pot" , maLectureAnalogique); // Pr le analog

  delay(50);

  if (maLectureAnalogique > 4095 / 2) {
    pixelAtom = CRGB(0, 0, 255);
  } else {
    pixelAtom = CRGB(255, 255, 0);
  }


  FastLED.show();
  
}