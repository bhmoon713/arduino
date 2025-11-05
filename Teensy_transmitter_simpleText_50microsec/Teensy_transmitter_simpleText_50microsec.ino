#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define INT_IMU_CS_PIN 7
#define EXT_IMU_CS_PIN 8
#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001";
int n = 0;

void setup() {
  Serial.begin(115200);
  pinMode(INT_IMU_CS_PIN, OUTPUT);
  digitalWrite(INT_IMU_CS_PIN, HIGH); // Deselect
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_HIGH);  // Increase power for reliability
  radio.setDataRate(RF24_2MBPS);   // Fastest speed (default is 1MBPS)
  radio.stopListening();
}

void loop() {
  int test = n;  

  // **Send data without waiting for ACK**
  //bool success = radio.write(&test, sizeof(test), false);  
  radio.write(&test, sizeof(test)); 
  // **Remove Serial.print() to avoid delay**
  Serial.print("Sent: "); Serial.println(test);

  n++;

  // **Remove unnecessary delay**
}
