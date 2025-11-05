#include <FastLED.h>
#include <OneButton.h>

#define NUM_LEDS  150     //86
#define LED_PIN   D7       // LED lights
#define LED_PIN2   D5      //status indicator
#define BTN_PIN   D10    

const int potPin = A1;
 

uint8_t hue = 0;
int potValue = 0;
uint8_t brightness = 0;

CRGB leds[NUM_LEDS];

uint8_t patternCounter = 0;

// Push button connected between pin 7 and GND (no resistor required)
OneButton btn = OneButton(BTN_PIN, true, true);

void setup() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(50);
  Serial.begin(57600);
  pinMode(LED_PIN2, OUTPUT);
  digitalWrite(LED_PIN2, HIGH);   // turn the LED on (HIGH is the voltage level)
  btn.attachClick(nextPattern);
}

void loop() {
  
  switch (patternCounter) {

    case 0:
      rainbowFast();
      break;
    case 1:
      rainbowSlow();
      break;
    }
  
  FastLED.show();
  btn.tick();
}

void nextPattern() {
  patternCounter = (patternCounter + 1) % 2;           // Change the number after the % to the number of patterns you have
}

//------- Put your patterns below -------//

void movingDots() {
  
  uint16_t posBeat  = beatsin16(30, 0, NUM_LEDS - 1, 0, 0);
  uint16_t posBeat2 = beatsin16(60, 0, NUM_LEDS - 1, 0, 0);

  uint16_t posBeat3 = beatsin16(30, 0, NUM_LEDS - 1, 0, 32767);
  uint16_t posBeat4 = beatsin16(60, 0, NUM_LEDS - 1, 0, 32767);

  // Wave for LED color
  uint8_t colBeat  = beatsin8(45, 0, 255, 0, 0);

  leds[(posBeat + posBeat2) / 2]  = CHSV(colBeat, 255, 255);
  leds[(posBeat3 + posBeat4) / 2]  = CHSV(colBeat, 255, 255);

  fadeToBlackBy(leds, NUM_LEDS, 10);
}


void rainbowBeat() {
  
  uint16_t beatA = beatsin16(30, 0, 255);
  uint16_t beatB = beatsin16(20, 0, 255);
  fill_rainbow(leds, NUM_LEDS, (beatA+beatB)/2, 8);
}


void rainbowFast() {
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 5), 255, 255);
  }

  EVERY_N_MILLISECONDS(10){
    hue++;
  }

  FastLED.show();
}
void rainbowSlow() {
 
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 1/250), 255, 255);
  }

  EVERY_N_MILLISECONDS(100){
    hue++;
  }

  FastLED.show();
  
}

void rainbowSensor() {
  if(analogRead(potPin)< potValue*0.5)
      potValue = potValue -50 ;
  else
      potValue = analogRead(potPin);
  uint8_t brightness = map (potValue, 0, 4095, 50,255);
 
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 2), brightness, brightness);
  }

  EVERY_N_MILLISECONDS(15){
    hue++;
  }

  FastLED.show();
}

void rainbowSensorSensitive() {
  if(analogRead(potPin)< potValue*0.5)
      potValue = potValue -50 ;
  else
      potValue = analogRead(potPin);
  uint8_t brightness = map (potValue, 0, 4095, 100,255);
 
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 5), brightness, brightness);
  }

  EVERY_N_MILLISECONDS(15){
    hue++;
  }

  FastLED.show();
}


void rainbowSlowSensor() {
  if(analogRead(potPin)< potValue*0.5)
      potValue = potValue -50 ;
  else
      potValue = analogRead(potPin);
  uint8_t brightness = map (potValue, 0, 4095, 150,255);
 
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 1/10), brightness, brightness);
  }

  EVERY_N_MILLISECONDS(100){
    hue++;
  }

  FastLED.show();
}


void rainbowSlowSensorSensitive() {
  if(analogRead(potPin)< potValue*0.5)
      potValue = potValue -50 ;
  else
      potValue = analogRead(potPin);
  uint8_t brightness = map (potValue, 0, 4095, 150,255);
 
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 1/500), brightness, brightness);
  }

  EVERY_N_MILLISECONDS(100){
    hue++;
  }

  FastLED.show();
}
void twinkle() {
  
  if (random(5) == 1) {
    uint16_t i = random(NUM_LEDS);
    int hue = random(256);
    leds[i] = CHSV(hue, 255, 255*0.5);
    leds[i+1] = CHSV(hue, 255, 255*0.7);
    leds[i+2] = CHSV(hue, 255, 255);
    leds[i+3] = CHSV(hue, 255, 255*0.7);
    leds[i+4] = CHSV(hue, 255, 255*0.5);
  }
  fadeToBlackBy(leds, NUM_LEDS, 15);
 
  FastLED.show();
  //delay(1);
}
