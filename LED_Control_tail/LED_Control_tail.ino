/********************************************************************************************************
  neopixel_3color:
  Written by Scott Kildall
  
  This sketch will show three bands of solid colors on the NeoPixel strip
  the 1st 1/3 will be 1 color, the 2nd 1/3 another, and the last 1/3 a different color
  A switch at pin 4 will turn the whole strip off
  
---------------------------------------------------------------------------------------------------------
NeoPixel Information for initializing the strip, below
  60ma/pixel for current load
  Parameter 1 = number of pixels in strip
  Parameter 2 = pin number (most are valid)
  Parameter 3 = pixel type flags, add together as needed:
    NEO_KHZ800  800 KHz bitstream (most NeoPixel products w/WS2812 LEDs)
    NEO_KHZ400  400 KHz (classic 'v1' (not v2) FLORA pixels, WS2811 drivers)
    NEO_GRB     Pixels are wired for GRB bitstream (most NeoPixel products)
    NEO_RGB     Pixels are wired for RGB bitstream (v1 FLORA pixels, not v2)

**********************************************************************************************************/

#include <Adafruit_NeoPixel.h>
 
// the data pin for the NeoPixels
int neoPixelPin = 21;

// How many NeoPixels we will be using, charge accordingly
int numPixels = 120;

// Potentiometer is connected to GPIO 34 (Analog ADC1_CH6) 
const int potPin = 36;

// variable for storing the potentiometer value
int potValue = 0;
uint8_t brightness = 0;

// Instatiate the NeoPixel from the ibrary
Adafruit_NeoPixel strip = Adafruit_NeoPixel(numPixels, neoPixelPin, NEO_GRB + NEO_KHZ800);

// Color set #1
int r1 = 255;
int g1 = 255;
int b1 = 255;

// Color set #2
int r2 = 255;
int g2 = 255;
int b2 = 255;

// Color set #3
int r3 = 255;
int g3 = 255;
int b3 = 255;

// our button
int switchPin = 4;

// a pre-processor macro
#define DELAY_TIME (10)

void setup() {
  Serial.begin(115200);
  delay(1000);
  strip.begin();  // initialize the strip
  strip.show();   // make sure it is visible
  strip.clear();  // Initialize all pixels to 'off'
}

void loop() {
  // Check to see if switch is on/off and call the proper function
  if( digitalRead(switchPin) == true )
     allOff();
  else
     activate();
     
  // delay for the purposes of debouncing the switch
  

  delay(DELAY_TIME);
}

// Turns all the NeoPixels off
void allOff() {
  strip.clear();
  strip.show();
}

// turn 1/3 of strip different colors. this is a crude, but effective way to do this.
void activate() {
   if(analogRead(potPin)< potValue*0.5)
      potValue = potValue -50 ;
   else 
      potValue = analogRead(potPin);
   //Serial.println(potValue);
   uint8_t brightness = map (potValue, 0, 4095, 0,255);  
   //Serial.println(brightness);
   
   
   // first 7 pixels = color set #1
    for( int i = 0; i < 40; i++ ) {
       strip.setPixelColor(i, 0, brightness, brightness );
    }
    
    // next 5 pixels = color set #2
    for( int i = 40; i < 80 ; i++ ) {
       strip.setPixelColor(i, brightness, 0, brightness );
    }
    
     // last 4 pixels = color set #3
    for( int i = 80; i < 200; i++ ) {
       strip.setPixelColor(i, brightness, brightness, 0 );
    }
      
  strip.show();
}
