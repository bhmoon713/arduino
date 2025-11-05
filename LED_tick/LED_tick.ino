#include <OneButton.h>

// Define pin numbers
const int ledPin = D7;
const int buttonPin = D10;

// Create a OneButton instance
OneButton button(buttonPin, true);

// Variable to store LED state
bool ledState = false;

// Function to toggle the LED
void toggleLED() {
  ledState = !ledState;               // Toggle LED state
  digitalWrite(ledPin, ledState);      // Set the LED
}

void setup() {
  // Initialize LED pin as output
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);           // Ensure LED is off initially

  // Attach the toggle function to the button's click event
  button.attachClick(toggleLED);
}

void loop() {
  // Call the button tick function to check for button events
  button.tick();
}
