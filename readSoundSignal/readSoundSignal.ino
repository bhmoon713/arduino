const int potPin = 19;

int potValue = 0;
uint8_t brightness = 0;

void setup() {
  // Initialize the serial port
  Serial.begin(115200);
}

void loop() {

   if(analogRead(potPin)< potValue*0.5)
      potValue = potValue - 0.1 ;
   else 
      potValue = analogRead(potPin);
   Serial.println(potValue);
   uint8_t brightness = map (potValue, 0, 50, 0,255);  
   //Serial.println(brightness);

  delay(1);
}
