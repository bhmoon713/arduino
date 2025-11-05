#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";
int count = 1;

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();
}

void loop() {
  int testData = 1234; // Test data to send
  //bool success = radio.write(&testData, sizeof(testData));
  bool success = radio.write(&count, sizeof(count));

  if (success) {
    Serial.print("Sent: ");
    Serial.print("\tCount:");Serial.println(count);
    count++;
  } else {
    Serial.println("Failed to send ❌");
  }
  
  //delay(10);
}
