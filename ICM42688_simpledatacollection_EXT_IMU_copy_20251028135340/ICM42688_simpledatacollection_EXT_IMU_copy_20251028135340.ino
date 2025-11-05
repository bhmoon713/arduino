#include <SPI.h>
#include <ICM42688.h>

// IMU chip select pins
#define INT_CS_PIN 7  // Internal sensor (not used)
#define EXT_CS_PIN 8  // External sensor (used)

// ICM42688 imu(SPI, INT_CS_PIN);
ICM42688 imu(SPI, EXT_CS_PIN);

// Optional: set IMU sample rate to 1000 Hz
#define REG_GYRO_CONFIG0  0x4F
#define REG_ACCEL_CONFIG0 0x50
void setIMU1000Hz() {
  bool gyroSet = imu.writeUserRegister(REG_GYRO_CONFIG0, 0x05);   // Gyro to 1000 Hz
  bool accelSet = imu.writeUserRegister(REG_ACCEL_CONFIG0, 0x05); // Accel to 1000 Hz

  if (!gyroSet || !accelSet) {
    Serial.println("Failed to configure IMU sample rate.");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);  // Wait for Serial to stabilize

  // Ensure both CS pins are properly configured
  pinMode(EXT_CS_PIN, OUTPUT);
  digitalWrite(EXT_CS_PIN, HIGH);  // Deselect external by default

  pinMode(INT_CS_PIN, OUTPUT);
  digitalWrite(INT_CS_PIN, HIGH);  // Deselect internal (disable it)

  SPI.begin();
  delay(10);  // Optional short delay after SPI begin

  if (imu.begin()) {
    Serial.println("ICM42688 initialized.");
    setIMU1000Hz();
  } else {
    Serial.println("ICM42688 initialization failed!");
    while (true);  // Halt if IMU fails
  }
}

void loop() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 1) {  // Print every 1000ms = 1 Hz
    lastPrint = millis();

    if (imu.getAGT()) {
      // Serial.print("Acc (g): ");
      Serial.print(imu.accX(), 6); Serial.print(", ");
      Serial.print(imu.accY(), 6); Serial.print(", ");
      Serial.println(imu.accZ(), 6);

      // Serial.print(" | Gyr (dps): ");
      // Serial.print(imu.gyrX(), 3); Serial.print(", ");
      // Serial.print(imu.gyrY(), 3); Serial.print(", ");
      // Serial.print(imu.gyrZ(), 3);

      // Serial.print(" | Temp (C): ");
      // Serial.println(imu.temp(), 2);
    } else {
      Serial.println("IMU read failed.");
    }
  }
}
