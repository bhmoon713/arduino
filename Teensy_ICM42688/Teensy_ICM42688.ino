#include <ICM42688.h>
#include <SPI.h>

#define CS_PIN 7
#define CS_PIN_2 8

ICM42688 imu(SPI, CS_PIN);

void setup() {
  Serial.begin(115200);
  pinMode(CS_PIN_2, OUTPUT);
  digitalWrite(CS_PIN_2, HIGH); // Deselect
  while (!Serial);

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
    Serial.print(imu.accX());
    Serial.print(","); Serial.print(imu.accY());
    Serial.print(","); Serial.println(imu.accZ());
    Serial.print("Temp: "); Serial.print(imu.temp());
    Serial.print(",");Serial.print(imu.gyrX());
    Serial.print(","); Serial.print(imu.gyrY());
    Serial.print(","); Serial.println(imu.gyrZ());



    // Serial.println("-----------------------------");
  }

  delay(10);
}
