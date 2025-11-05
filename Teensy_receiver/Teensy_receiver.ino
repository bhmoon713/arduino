#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// nRF24L01 setup
RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";

// Variable to store received value
//float n = 0;  // Changed from float to int16_t for speed
int testData = 0;  // Changed from float to int16_t for speed
int prevMillis =0;

void setup() {
  // Initialize Serial for debugging
  Serial.begin(115200);

  // Initialize nRF24L01
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW); // Adjust power level if needed
  radio.startListening();
}

void loop() {
  if (radio.available()) {
  // Read incoming data
  radio.read(&testData, sizeof(testData));

  // Print received value
  Serial.print("Received: ");
  Serial.print(testData);
  unsigned long currentMillis = micros(); // Get the current time in microseconds  
  Serial.print(",   Time gap: ");
  Serial.print(currentMillis - prevMillis); // Print the elapsed time in microseconds
  Serial.println(" micros");
  prevMillis = currentMillis;
  }
}
