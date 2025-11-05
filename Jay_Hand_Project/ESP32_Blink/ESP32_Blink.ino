/*
 * This ESP32 code is created by esp32io.com
 *
 * This ESP32 code is released in the public domain
 *
 * For more detail (instruction and wiring diagram), visit https://esp32io.com/tutorials/esp32-led-blink
 */

const int ledPin = 13; // GPIO pin for the LED
 

// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin GIOP18 as an output.
  pinMode(ledPin, OUTPUT);
}

// the loop function runs over and over again forever
void loop() {
  digitalWrite(ledPin, HIGH); // turn the LED on
  delay(100);             // wait for 500 milliseconds
  digitalWrite(ledPin, LOW);  // turn the LED off
  delay(100);             // wait for 500 milliseconds
}
