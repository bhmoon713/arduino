#include <FastLED.h>
#include <OneButton.h>
#include <MPU6050_tockn.h>
#include <Wire.h>

#define NUM_LEDS  72
#define LED_PIN   D7       // LED lights
#define LED_PIN2   D6      //status indicator
#define BTN_PIN   D10    

MPU6050 mpu6050(Wire);
const int potPin = D1;

float accX, accY, accZ;
float accXSquared, accYSquared, accZSquared;
float accTotal ; 
float netaccZ ;
float prevaccTotal =1 ;

#define BUFFER_SIZE 500

float accZBuffer[BUFFER_SIZE]; // Circular buffer for accZ values
int bufferIndex = 0;           // Current index in the buffer
float accZSum = 0;             // Sum of the last 100 accZ values
float accZAverage = 0;         // Running average of accZ
float accZMax = -INFINITY;     // Running maximum of accZ


uint8_t hue = 0;
int potValue = 0;
uint8_t brightness = 255 ;
uint8_t prevBrightness = 0;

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
  btn.attachClick(nextPattern);
  Wire.begin();
  mpu6050.begin();
  //mpu6050.calcGyroOffsets(true);
}

void loop() {
  unsigned long currentMillis = millis();

  // Check if it's time to change the pattern
  //if (currentMillis - previousMillis >= patternChangeInterval) {
    // Save the last time the pattern was changed
    //previousMillis = currentMillis;

    // Change to the next pattern
    //patternCounter = (patternCounter + 1) % 9; // Change the number after the % to the number of patterns you have
  //}  
  switch (patternCounter) {

    case 0:
      colorWaveSweep();
      break;
    case 1:
      colorWaveSweep_fast();
      //rainbowSensorSensitive();
      break;
    case 2:
      confetti();
      break;
    case 3:
      fireworks();
      break;
    case 4:
      solidWhiteLight();
      break;
    case 5:
      pulseEffect();
      break;
    case 6:
      sinWaveEffect();
      break;
    case 7:
      rainbowCascade();
      break;
    }
  
  FastLED.show();
  btn.tick();
}


void nextPattern() {
  patternCounter = (patternCounter + 1) % 8;           // Change the number after the % to the number of patterns you have
}

//------- Put your patterns below -------//

void colorWaveSweep() {
  sensor_brightness();
  static uint8_t colorIndex = 0;
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CHSV((i * 1 / NUM_LEDS *2 + colorIndex) % 256,brightness, brightness);
  }
  colorIndex++;
  FastLED.show();
}

void colorWaveSweep_fast() {
  sensor_brightness();
  static uint8_t colorIndex = 0;
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CHSV((i * 256 / NUM_LEDS + colorIndex) % 256,brightness, brightness);
  }
  colorIndex++;
  FastLED.show();
}

void rainbowSensorSensitive() {
  sensor_brightness();
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 5), brightness, brightness);
  }
}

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

void solidRedLight() {
  fill_solid(leds, NUM_LEDS, CRGB::Red);
}

void chaseEffect() {
  static uint8_t chaseIndex = 0;

  // Clear the LEDs
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  // Set the color of the LEDs in the chase pattern
  leds[chaseIndex] = CRGB::White;
  leds[(chaseIndex + 1) % NUM_LEDS] = CRGB::White;
  leds[(chaseIndex + 2) % NUM_LEDS] = CRGB::White;

  chaseIndex++;
  if (chaseIndex >= NUM_LEDS) {
    chaseIndex = 0;
  }

  FastLED.show();
}

void twinkleStars() {
  static uint8_t twinkleIndex = 0;
  twinkleIndex++;

  // Clear the LEDs
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  // Randomly light up a few LEDs
  for (int i = 0; i < NUM_LEDS; i++) {
    if (random8() < 10) { // Adjust probability to control twinkle frequency
      leds[i] = CHSV(random8(), 255, random8(128, 255));
    }
  }

  FastLED.show();
}

void solidWhiteLight() {
  fill_solid(leds, NUM_LEDS, CRGB::White);
}

void bouncingBall() {
  static int ballPosition = 0;
  static int ballDirection = 1;

  // Clear the LEDs
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  // Set the ball color
  leds[ballPosition] = CRGB::Red;

  // Move the ball
  ballPosition += ballDirection;

  // Reverse direction if at the edge
  if (ballPosition <= 0 || ballPosition >= NUM_LEDS - 1) {
    ballDirection = -ballDirection;
  }

  FastLED.show();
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
void rainbowMiddle() {
 
  for (int i = 0; i < NUM_LEDS; i++) {
    //leds[i] = CHSV(hue, brightness, brightness);
    leds[i] = CHSV(hue + (i * 1), 255, 255);
  }

  EVERY_N_MILLISECONDS(100){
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

void colorWaves() {
  static uint8_t startIndex = 0;
  startIndex = startIndex + 1; // Move the start index to create a wave effect

  for (int i = 0; i < NUM_LEDS; i++) {
    // Change the color based on the position and the start index
    leds[i] = CHSV((startIndex + i * 10) % 255, brightness, brightness);
  }

  FastLED.show();
}

void cometTail() {
  static uint8_t cometPosition = 0;
  static uint8_t cometColor = 0;
  static uint8_t cometSize = 10;

  // Clear the LEDs
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  // Draw the comet
  for (int i = 0; i < cometSize; i++) {
    int pos = (cometPosition - i + NUM_LEDS) % NUM_LEDS;
    uint8_t brightness = (cometSize - i) * 255 / cometSize;
    leds[pos] = CHSV(cometColor, 255, brightness);
  }

  cometPosition++;
  cometColor += 3;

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

void fireEffect() {
  // Array for heat levels
  static byte heat[NUM_LEDS];

  // Step 1: Cool down the heat array
  for (int i = 0; i < NUM_LEDS; i++) {
    heat[i] = qsub8(heat[i], random8(0, ((20 * 256 / NUM_LEDS) + 2)));
  }

  // Step 2: Heat from random LED spots
  for (int k = NUM_LEDS - 1; k >= 2; k--) {
    heat[k] = (heat[k - 1] + heat[k - 2] + heat[k - 2] + heat[k - 2]) / 4;
  }

  // Step 3: Add random heat spots
  if (random8() < 128) {
    int y = random8(7);
    heat[y] = qadd8(heat[y], random8(160, 255));
  }

  // Step 4: Map heat array to colors
  for (int i = 0; i < NUM_LEDS; i++) {
    CRGB color = HeatColor(heat[i]);
    leds[i] = color;
  }

  FastLED.show();
}

void pulseEffect() {
  static uint8_t pulseIndex = 0;
  static uint8_t pulseDirection = 1;

  // Calculate brightness
  uint8_t brightness = abs(127 - pulseIndex) * 2; // Scale to 0-255

  // Apply brightness to all LEDs
  fill_solid(leds, NUM_LEDS, CHSV(random8(), 255, brightness));

  // Update pulse index
  pulseIndex += pulseDirection;
  if (pulseIndex >= 255 || pulseIndex <= 0) {
    pulseDirection = -pulseDirection;
  }

  FastLED.show();
}

void sinWaveEffect() {
  static uint16_t offset = 0;

  for (int i = 0; i < NUM_LEDS; i++) {
    // Calculate the brightness based on the sine function
    uint8_t brightness = sin8(i * 255 / NUM_LEDS + offset);
    leds[i] = CHSV(0, 0, brightness); // White sine wave
  }

  offset += 2;
  FastLED.show();
}

void confetti() {
  static uint32_t lastConfetti = 0;

  if (millis() - lastConfetti > 50) { // Adjust confetti frequency here
    lastConfetti = millis();

    // Randomly light up some LEDs
    for (int i = 0; i < NUM_LEDS; i++) {
      if (random8() < 30) { // Adjust confetti density
        leds[i] = CHSV(random8(), 255, 255);
      }
    }

    FastLED.show();
  }
}

void fireworks() {
  static uint32_t lastFirework = 0;
  static bool fireworkOn = false;

  if (millis() - lastFirework > 200) { // Interval for firework bursts
    lastFirework = millis();
    fireworkOn = !fireworkOn;

    if (fireworkOn) {
      for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = CHSV(random8(), 255, 255); // Random color burst
      }
    } else {
      fill_solid(leds, NUM_LEDS, CRGB::Black);
    }

    FastLED.show();
  }
}

void runningLights() {
  static uint8_t pos = 0;

  // Clear LEDs
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  // Set the running light LEDs
  for (int i = 0; i < 10; i++) {
    leds[(pos + i) % NUM_LEDS] = CRGB::Green;
  }

  pos++;
  if (pos >= NUM_LEDS) {
    pos = 0;
  }

  FastLED.show();
}

void knightRider() {
  static uint8_t pos = 0;
  static bool forward = true;

  // Clear LEDs
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  // Set the "Knight Rider" LED
  leds[pos] = CRGB::Red;

  // Update position
  if (forward) {
    pos++;
    if (pos >= NUM_LEDS - 1) {
      forward = false;
    }
  } else {
    pos--;
    if (pos <= 0) {
      forward = true;
    }
  }

  FastLED.show();
}

void colorWipe() {
  static uint8_t wipeIndex = 0;
  
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  leds[wipeIndex] = CHSV(random8(), 255, 255); // Random color wipe
  
  wipeIndex++;
  if (wipeIndex >= NUM_LEDS) {
    wipeIndex = 0; // Reset index after completing the wipe
  }

  FastLED.show();
}

void strobeLight() {
  static uint32_t lastStrobe = 0;
  static bool strobeOn = false;

  if (millis() - lastStrobe > 50) { // Adjust strobe speed here
    lastStrobe = millis();
    strobeOn = !strobeOn;

    if (strobeOn) {
      fill_solid(leds, NUM_LEDS, CRGB::White);
    } else {
      fill_solid(leds, NUM_LEDS, CRGB::Black);
    }

    FastLED.show();
  }
}

void fastStrobeLight() {
  static uint32_t lastStrobe = 0;
  static bool strobeOn = false;

  if (millis() - lastStrobe > 5) { // Adjust strobe speed here
    lastStrobe = millis();
    strobeOn = !strobeOn;

    if (strobeOn) {
      fill_solid(leds, NUM_LEDS, CRGB::White);
    } else {
      fill_solid(leds, NUM_LEDS, CRGB::Black);
    }

    FastLED.show();
  }
}

void rainbowCascade() {
  static uint8_t hue = 0;

  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CHSV(hue + (i * 30), 255, 255);
  }

  hue += 1; // Change hue for animation effect
  FastLED.show();
}

void waveSweep() {
  static uint8_t wavePosition = 0;

  for (int i = 0; i < NUM_LEDS; i++) {
    uint8_t brightness = sin8(i * 255 / NUM_LEDS + wavePosition);
    leds[i] = CHSV(160, 255, brightness); // Blue wave
  }

  wavePosition += 5; // Adjust for speed of wave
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

void solidWhiteRange_Low() {
  for (int i = 50; i <= 71; i++) {
    leds[i] = CRGB::White;
  }
  FastLED.show();  // Update the LEDs with the new colors
}

void solidWhiteRange_High() {
  // Turn off all LEDs first
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  // Set LEDs 50 to 70 to solid white
  for (int i = 18; i <= 71; i++) {
    leds[i] = CRGB::White;
  }

  FastLED.show();  // Update the LEDs with the new colors
}


void sensor_brightness() {
  mpu6050.update();
  accX = mpu6050.getAccX();
  accY = mpu6050.getAccY();
  accZ = mpu6050.getAccZ();

  // Update the circular buffer
  float oldValue = accZBuffer[bufferIndex];
  accZBuffer[bufferIndex] = accZ;
  bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;

  // Update the running sum for average
  accZSum += accZ - oldValue; // Subtract old value and add new value
  accZAverage = accZSum / BUFFER_SIZE;
  netaccZ = abs(accZ-accZAverage)*100;

  // Directly calculate total acceleration

  //Serial.print("     accZ Average: "); 
  //Serial.println(accZAverage);
  //Serial.println(netaccZ);

  // You can now use accZAverage and accZMax for further calculations if needed
  brightness = map( , 0, 150, 50, 255);

  if (brightness < prevBrightness * 0.9) {
    brightness = prevBrightness*0.95;
  }

  prevBrightness = brightness;
  //Serial.print("  brightness: "); 
  //Serial.println(brightness);
  //Serial.print(",");
  //Serial.print("  prev brightness: "); 
  //Serial.println(prevBrightness);
  //Serial.println(oldValue);
  //delay(5) ;
  updateBuffer( );
  for (int i = 0; i < BUFFER_SIZE; i++) {
    Serial.print(accZBuffer[i]);
    Serial.print(",");
  }
  Serial.println("");
  //delay(250);
}


void updateBuffer( ) {
    // Shift all elements to the left
    for (int i = 0; i < BUFFER_SIZE - 1; i++) {
        accZBuffer[i] = accZBuffer[i + 1];
    }
    // Append the new value at the end
    accZBuffer[BUFFER_SIZE - 1] = accZ;
}
