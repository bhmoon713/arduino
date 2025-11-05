void setup() {
  // Initialize Serial communication
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < 10; i++) {
    if (i == 5) {
      // Skip the rest of the code inside the loop and continue to the next iteration
      continue;
    }
    
    // Print the value of i
    Serial.println(i);
    
    // Delay for 1 second
    delay(1000);
  }
}
