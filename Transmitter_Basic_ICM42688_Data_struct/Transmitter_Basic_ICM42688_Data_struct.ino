#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <ICM42688.h>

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

// CE and CSN pins
#define INT_IMU_CS_PIN 7
#define EXT_IMU_CS_PIN 8
#define NRF_CE_PIN 9
#define CSN_PIN 10

RF24 radio(NRF_CE_PIN, CSN_PIN);
ICM42688 imu(SPI, INT_IMU_CS_PIN);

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

  SPI.begin();
  Serial.println("Starting IMU...");

  int result = imu.begin();
  if (result == 0) {
    Serial.println("ICM42688 initialization failed!");
  } else {
    Serial.println("ICM42688 initialized successfully.");
  }

}

void loop() {
  if (imu.getAGT()) {
    IMUData data;
    data.accX = imu.accX();
    data.accY = imu.accY();
    data.accZ = imu.accZ();
    data.gyrX = imu.gyrX();
    data.gyrY = imu.gyrY();
    data.gyrZ = imu.gyrZ();
    data.temp = imu.temp();
    data.count = counter++;


    Serial.print("Sending IMU data: ");
    Serial.print(data.accX); Serial.print(", ");
    Serial.print(data.accY); Serial.print(", ");
    Serial.print(data.accZ); Serial.print(", ");
    Serial.print(data.gyrX); Serial.print(", ");
    Serial.print(data.gyrY); Serial.print(", ");
    Serial.print(data.gyrZ); Serial.print(", ");
    Serial.print("Temp: "); Serial.print(data.temp);
    Serial.print(", Count: "); Serial.println(data.count);

    bool success = radio.write(&data, sizeof(data));
    // bool success = radio.write(&counter, sizeof(counter));
    if (success) {
      // Serial.println("✅ Data sent successfully");
    } else {
      Serial.println("❌ Data send failed");
    }
  }

  delay(1);
}
