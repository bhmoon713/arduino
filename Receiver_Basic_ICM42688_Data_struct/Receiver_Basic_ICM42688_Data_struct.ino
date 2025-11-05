#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE and CSN pins

#define INT_IMU_CS_PIN 7
#define EXT_IMU_CS_PIN 8
#define NRF_CE_PIN 9
#define CSN_PIN 10

RF24 radio(NRF_CE_PIN, CSN_PIN);

// Same address as transmitter
const byte address[6] = "00001";

// Define the same struct as the sender
struct IMUData {
  float accX;
  float accY;
  float accZ;
  float gyrX;
  float gyrY;
  float gyrZ;
  float temp;
  unsigned long count;
};

void setup() {
  Serial.begin(115200);
  pinMode(INT_IMU_CS_PIN, OUTPUT);
  digitalWrite(INT_IMU_CS_PIN, HIGH); // Deselect
  pinMode(EXT_IMU_CS_PIN, OUTPUT);
  digitalWrite(EXT_IMU_CS_PIN, HIGH); // Deselect
  radio.begin();
  radio.openReadingPipe(1, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();
  Serial.println("Receiver ready. Listening for data...");
}

void loop() {
  if (radio.available()) {
    IMUData receivedData;
    radio.read(&receivedData, sizeof(receivedData));

    // Serial.println("📡 Received IMU Data:");
    // Serial.print("  Accel (X,Y,Z): ");
    Serial.print(receivedData.accX); Serial.print(", ");
    Serial.print(receivedData.accY); Serial.print(", ");
    Serial.println(receivedData.accZ);

    // Serial.print("  Gyro  (X,Y,Z): ");
    // Serial.print(receivedData.gyrX); Serial.print(", ");
    // Serial.print(receivedData.gyrY); Serial.print(", ");
    // Serial.println(receivedData.gyrZ);

    // Serial.print("  Temp: ");
    // Serial.println(receivedData.temp);

    // Serial.print("  Count: ");
    // Serial.println(receivedData.count);

    // Serial.println("-----------------------------");
  }
}
