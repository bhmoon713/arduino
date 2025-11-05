#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE and CSN pins (adjust if needed)
#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);

void setup() {
  Serial.begin(9600);
  while (!Serial);

  Serial.println("=== nRF24L01 Connection Test ===");

  if (!radio.begin()) {
    Serial.println("❌ nRF24L01 not responding. Check wiring or power (3.3V only).");
  } else {
    Serial.println("✅ nRF24L01 detected and initialized!");
    radio.printDetails();  // Prints all register values for verification
  }
}

void loop() {
  // Nothing here
}
