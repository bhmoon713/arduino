/*
  Blink

  Turns an LED on for one second, then off for one second, repeatedly.

  Most Arduinos have an on-board LED you can control. On the UNO, MEGA and ZERO
  it is attached to digital pin 13, on MKR1000 on pin 6. LED_BUILTIN is set to
  the correct LED pin independent of which board is used.
  If you want to know what pin the on-board LED is connected to on your Arduino
  model, check the Technical Specs of your board at:
  https://www.arduino.cc/en/Main/Products

  modified 8 May 2014
  by Scott Fitzgerald
  modified 2 Sep 2016
  by Arturo Guadalupi
  modified 8 Sep 2016
  by Colby Newman

  This example code is in the public domain.

  https://www.arduino.cc/en/Tutorial/BuiltInExamples/Blink
*/

unsigned long previousMillis = 0; // Store the last time status message was sent
const unsigned long interval = 25; // Interval at which to send the status message (in microseconds)


// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600); // Start the serial communication
}

// the loop function runs over and over again forever
void loop() {
  unsigned long currentMillis = micros(); // Get the current time in microseconds  
  Serial.print("Time: ");
  Serial.print(currentMillis); // Print the elapsed time in microseconds
  digitalWrite(LED_BUILTIN, HIGH);  // turn the LED on (HIGH is the voltage level)
  Serial.println(" - Status: LED Turned on"); // Send status message
  delayMicroseconds(100000); // Keep it on for 50 microseconds

  currentMillis = micros();
  Serial.print("Time: ");
  Serial.print(currentMillis); // Print the elapsed time in microseconds
  digitalWrite(LED_BUILTIN, LOW);   // turn the LED off by making the voltage LOW
  Serial.println(" - Status: LED Turned off"); // Send status message
  delayMicroseconds(100000); // Keep it off for 50 microseconds  


  //delay(500);                      // wait for a second
  // Check if it's time to send the status message

}



