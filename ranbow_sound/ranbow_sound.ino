#include <FastLED.h>

#define NUM_LEDS  240
#define LED_PIN   21
const int potPin = 36;

CRGB leds[NUM_LEDS];

uint8_t hue = 0;
int potValue = 0;
uint8_t brightness = 0;

void setup() {
  Serial.begin(115200);
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(50);
}

void loop() {
  if(analogRead(potPin)< potValue*0.5)
      potValue = potValue -50 ;
  else
      potValue = analogRead(potPin);
  uint8_t brightness = map (potValue, 0, 4095, 100,255);
  Serial.println(brightness);
 
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 10), brightness, brightness);
  }

  EVERY_N_MILLISECONDS(15){
    hue++;
  }

  FastLED.show();
}
