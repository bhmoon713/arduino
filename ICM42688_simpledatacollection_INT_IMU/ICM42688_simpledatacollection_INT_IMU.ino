#include <SPI.h>
#include <ICM42688.h>

// IMU chip select pin
#define IMU_CS_PIN 8

ICM42688 imu(SPI, IMU_CS_PIN);

void setup() {
  Serial.begin(115200);
  delay(1000);  // Wait for Serial to stabilize

  pinMode(IMU_CS_PIN, OUTPUT);
  digitalWrite(IMU_CS_PIN, HIGH);  // Deselect by default

  SPI.begin();

  if (imu.begin()) {
    Serial.println("ICM42688 initialized.");
    setIMU1000Hz();
  } else {
    Serial.println("ICM42688 initialization failed!");
    while (true);  // Stop if IMU fails
  }
}

// Optional: set IMU sample rate to 1000 Hz
#define REG_GYRO_CONFIG0  0x4F
#define REG_ACCEL_CONFIG0 0x50
void setIMU1000Hz() {
  imu.writeUserRegister(REG_GYRO_CONFIG0, 0x05);   // Gyro to 1000 Hz
  imu.writeUserRegister(REG_ACCEL_CONFIG0, 0x05);  // Accel to 1000 Hz
}

void loop() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 10) {  // 1 Hz
    lastPrint = millis();

    if (imu.getAGT()) {
      Serial.print("Acc (g): ");
      Serial.print(imu.accX(), 3); Serial.print(", ");
      Serial.print(imu.accY(), 3); Serial.print(", ");
      Serial.print(imu.accZ(), 3);

      Serial.print(" | Gyr (dps): ");
      Serial.print(imu.gyrX(), 3); Serial.print(", ");
      Serial.print(imu.gyrY(), 3); Serial.print(", ");
      Serial.print(imu.gyrZ(), 3);

      Serial.print(" | Temp (C): ");
      Serial.println(imu.temp(), 2);
    } else {
      Serial.println("IMU read failed.");
    }
  }
}
