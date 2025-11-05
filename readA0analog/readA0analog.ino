//const int analogInPin = A0;  // Analog input pin that the sensor is attached to

// Potentiometer is connected to GPIO 34 (Analog ADC1_CH6) 
const int potPin = A5;

// variable for storing the potentiometer value
int potValue = 0;
int ampValue = 0;
int finalValue = 0;
uint8_t brightness = 0;
void setup() {
  // initialize serial communication at 9600 bits per second:
  Serial.begin(9600);
}

void loop() {
   if(ampValue < potValue*0.5) {
      potValue = potValue ;
      finalValue = ampValue *0.99;
   } else {
      potValue = analogRead(potPin);
      ampValue = ampValue;
      finalValue = finalValue ;
   //Serial.println(potValue);
   Serial.println(finalValue);
   uint8_t brightness = map (potValue, 0, 4095, 0,255);  
  delay(1);
   }
}
