#include <SPI.h>
#include <ICM42688.h>  // Make sure you're using a compatible library!

#define ICM_CS 7        // Chip Select pin for ICM42688

ICM42688 imu;

void setup() {
  Serial.begin(115200);
  while (!Serial); // Wait for Serial monitor

  Serial.println("🔍 ICM42688 Test - SPI Mode");

  if (!imu.begin(ICM_CS, SPI)) {
    Serial.println("❌ ICM42688 initialization failed! Check wiring.");
    while (1);  // Stop here
  }

  Serial.println("✅ ICM42688 detected and initialized!");
}

void loop() {
  if (imu.dataReady()) {
    imu.getAGT();  // Get Accel, Gyro, Temp

    Serial.print("Accel X: "); Serial.print(imu.accX());
    Serial.print(" Y: "); Serial.print(imu.accY());
    Serial.print(" Z: "); Serial.print(imu.accZ());

    Serial.print(" | Gyro X: "); Serial.print(imu.gyrX());
    Serial.print(" Y: "); Serial.print(imu.gyrY());
    Serial.print(" Z: "); Serial.print(imu.gyrZ());

    Serial.print(" | Temp: "); Serial.println(imu.temp());
  }

  delay(100);
}
