const int pin = 7; // Define the pin number
unsigned long previousMillis = 0; // Store last time pin state was changed
int interval = 50; // Initial interval in milliseconds (will be updated)
int pinState = LOW; // Store the current state of the pin

void setup() {
  pinMode(pin, OUTPUT); // Set pin 7 as an output
  pinMode(A0, INPUT);   // Set A0 as an input for analog signal
  Serial.begin(9600);   // Start Serial communication at 9600 baud
}

void loop() {
  // Read the analog input from A0 (0 to 1023)
  int sensorValue = analogRead(A0);
  
  // Map the sensor value to a more gradual range for the interval (e.g., 50ms to 500ms)
  interval = map(sensorValue, 0, 1023, 50, 500); 

  unsigned long currentMillis = millis(); // Get the current time

  // Toggle pin 7 based on the variable interval
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis; // Save the last time the pin state was changed
    pinState = !digitalRead(pin);   // Invert the current pin state
    digitalWrite(pin, pinState);    // Apply the new state to the pin

    // Print the pin state to the Serial Monitor (1 for HIGH, 0 for LOW)
    Serial.println(pinState);
  }
}
