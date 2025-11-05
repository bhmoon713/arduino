#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10); // CE, CSN

const byte address[6] = "00001";
float n = 0; // Use float instead of double

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();
}

void loop() {
  float test = n;  // Use float to match nRF24L01's transmission

  // Send data and check if transmission was successful
  if (radio.write(&test, sizeof(test))) {
    Serial.print("Sent: ");
    Serial.println(test);
  } else {
    Serial.println("Failed to send data!");
  }

  n++;

  //delayMicroseconds(100); // Small delay to prevent flooding
}
