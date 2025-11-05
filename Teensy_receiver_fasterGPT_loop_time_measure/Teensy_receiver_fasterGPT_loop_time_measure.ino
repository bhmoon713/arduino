#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE and CSN pins
#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);

// Address (must match transmitter)
const byte address[6] = "00001";

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);  // Low power for stability
  radio.startListening();         // Set as receiver
}

void loop() {
  if (radio.available()) {
    unsigned long receivedCounter;
    radio.read(&receivedCounter, sizeof(receivedCounter));
    
    Serial.print("Received: ");
    Serial.println(receivedCounter);
  }
}
