#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10);  // CE, CSN pins
const byte address[6] = "00001";
int receivedData = 0;  // Store received accelerometer data

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_2MBPS);  // 🔥 Fastest nRF24 speed
  radio.startListening();
}

void loop() {
  if (radio.available()) {  // Check if data is available
    radio.read(&receivedData, sizeof(receivedData));  // Read the incoming data

    // 🔥 Print data only every 10ms for performance
    static unsigned long lastPrintTime = 0;
    if (millis() - lastPrintTime >= 10) {
      Serial.print("Received AccelX: ");
      Serial.println(receivedData);
      lastPrintTime = millis();
    }
  }
}
