#include <SPI.h>
#include <ICM42688.h>

// IMU chip select pins
#define INT_CS_PIN 7  // Internal sensor (not used)
#define EXT_CS_PIN 8  // External sensor (used)

// ICM42688 imu(SPI, INT_CS_PIN);
ICM42688 imu(SPI, EXT_CS_PIN);

// Optional: your original IMU register writes (unchanged)
#define REG_GYRO_CONFIG0  0x4F
#define REG_ACCEL_CONFIG0 0x50
void setIMU1000Hz() {
  bool gyroSet  = imu.writeUserRegister(REG_GYRO_CONFIG0,  0x05);
  bool accelSet = imu.writeUserRegister(REG_ACCEL_CONFIG0, 0x05);
  if (!gyroSet || !accelSet) {
    Serial.println("Failed to configure IMU sample rate.");
  }
}

// ===== Rates =====
#define SAMPLE_PERIOD_US 500   // 1 kHz sampling -> 1000 us. Use 500 for 2 kHz.
#define PRINT_EVERY_N    10     // Print every 10 samples -> ~100 Hz at 1 kHz
// ==================

void setup() {
  Serial.begin(115200);         // 115200 is fine for ~100 Hz prints
  delay(1000);

  pinMode(EXT_CS_PIN, OUTPUT);
  digitalWrite(EXT_CS_PIN, HIGH);

  pinMode(INT_CS_PIN, OUTPUT);
  digitalWrite(INT_CS_PIN, HIGH);

  SPI.begin();
  delay(10);

  if (imu.begin()) {
    Serial.println("ICM42688 initialized.");
    setIMU1000Hz();
  } else {
    Serial.println("ICM42688 initialization failed!");
    while (true);
  }
}

void loop() {
  static uint32_t next_us = micros();
  static uint32_t sample_count = 0;

  uint32_t now = micros();
  if ((int32_t)(now - next_us) >= 0) {
    next_us += SAMPLE_PERIOD_US;    // keep fixed cadence

    if (imu.getAGT()) {
      sample_count++;

      if (sample_count % PRINT_EVERY_N == 0) {
        // ~100 Hz output at 1 kHz sampling
        Serial.print(imu.accX(), 3); Serial.print(", ");
        Serial.print(imu.accY(), 3); Serial.print(", ");
        Serial.println(imu.accZ(), 3);

        // If you want gyro/temp too, add them here.
      }
    } else {
      // Optional: count errors instead of printing each miss
      // Serial.println("IMU read failed.");
    }
  }
}
