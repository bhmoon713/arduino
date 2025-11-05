#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

// Complementary filter constants
const float alpha = 0.98;

// Variables to store sensor data
float angleX = 0.0;
float angleY = 0.0;

void setup() {
  Wire.begin();
  Serial.begin(9600);

  // Initialize MPU6050
  mpu.initialize();
  mpu.setFullScaleAccelRange(MPU6050_ACCEL_FS_8);

  // Calibrate MPU6050
  mpu.CalibrateGyro();
  mpu.setDMPEnabled(true);

  // Wait for sensor stabilization
  delay(1000);
}

void loop() {
  // Read raw accelerometer and gyroscope data
  int16_t rawAccX, rawAccY, rawAccZ;
  int16_t rawGyroX, rawGyroY, rawGyroZ;
  mpu.getMotion6(&rawAccX, &rawAccY, &rawAccZ, &rawGyroX, &rawGyroY, &rawGyroZ);

  // Convert raw values to angles
  float accelAngleX = atan(-rawAccY / sqrt(pow(rawAccX, 2) + pow(rawAccZ, 2))) * RAD_TO_DEG;
  float accelAngleY = atan(rawAccX / sqrt(pow(rawAccY, 2) + pow(rawAccZ, 2))) * RAD_TO_DEG;

  // Calculate gyro angles
  float dt = 0.01; // Sample time in seconds
  float gyroRateX = rawGyroX / 131.0; // Convert raw value to degrees per second
  float gyroRateY = rawGyroY / 131.0;
  angleX = alpha * (angleX + gyroRateX * dt) + (1 - alpha) * accelAngleX;
  angleY = alpha * (angleY + gyroRateY * dt) + (1 - alpha) * accelAngleY;

  // Print angle values
  Serial.print("AngleX: ");
  Serial.print(angleX);
  Serial.print("  AngleY: ");
  Serial.println(angleY);

  delay(10);
}
