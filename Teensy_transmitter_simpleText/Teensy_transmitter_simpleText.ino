#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE and CSN pins
#define INT_IMU_CS_PIN 7
#define EXT_IMU_CS_PIN 8
#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);

// Address (must be same on both sides)
const byte address[6] = "00001";

unsigned long counter = 0;

void setup() {
  Serial.begin(115200);
  pinMode(INT_IMU_CS_PIN, OUTPUT);
  digitalWrite(INT_IMU_CS_PIN, HIGH); // Deselect
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);  // Low power for stability
  radio.stopListening();          // Set as transmitter
}

void loop() {
  counter++;
  bool success = radio.write(&counter, sizeof(counter));
  
  if (success) {
    Serial.print("Sent: ");
    Serial.println(counter);
  } else {
    Serial.println("Failed to send.");
  }

  delay(1); // Send every 0.5 seconds
}
