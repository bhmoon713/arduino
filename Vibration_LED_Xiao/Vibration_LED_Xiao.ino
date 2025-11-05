#include <FastLED.h>
#include <OneButton.h>

#define NUM_LEDS  113
#define LED_PIN   D7       // LED lights
#define LED_PIN2   D6      //status indicator
#define BTN_PIN   D10    

const int potPin = A1;
 

uint8_t hue = 0;
int potValue = 0;
uint8_t brightness = 0;

CRGB leds[NUM_LEDS];

uint8_t patternCounter = 0;

const unsigned long patternChangeInterval = 10000; // Interval for changing patterns (in milliseconds)
unsigned long previousMillis = 0; // Store the last time the pattern was changed
// Push button connected between pin 7 and GND (no resistor required)
OneButton btn = OneButton(BTN_PIN, true, true);

void setup() {
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(50);
  Serial.begin(57600);
  pinMode(LED_PIN2, OUTPUT);
  digitalWrite(LED_PIN2, HIGH);   // turn the LED on (HIGH is the voltage level)
  //btn.attachClick(nextPattern);
}

void loop() {

  fill_solid(leds, NUM_LEDS, CRGB::White);
}
