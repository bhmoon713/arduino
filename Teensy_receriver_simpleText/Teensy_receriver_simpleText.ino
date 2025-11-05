#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE and CSN pins
#define INT_IMU_CS_PIN 7
#define EXT_IMU_CS_PIN 8
#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);

// Must match the transmitter
const byte address[6] = "00001";

void setup() {
  Serial.begin(115200);
  pinMode(INT_IMU_CS_PIN, OUTPUT);
  digitalWrite(INT_IMU_CS_PIN, HIGH); // Deselect
  
  if (!radio.begin()) {
    Serial.println("NRF24L01 initialization failed!");
    while (1); // Halt
  }

  Serial.println("NRF24L01 initialized. Waiting for data...");

  radio.openReadingPipe(1, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    unsigned long receivedCounter;
    radio.read(&receivedCounter, sizeof(receivedCounter));

    Serial.print("📡 Received Counter: ");
    Serial.println(receivedCounter);
  }
}
