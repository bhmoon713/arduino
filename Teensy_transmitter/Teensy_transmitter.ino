#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include "I2Cdev.h"
#include "MPU6050.h"

#if I2CDEV_IMPLEMENTATION == I2CDEV_ARDUINO_WIRE
    #include "Wire.h"
#endif

// nRF24L01 setup
RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";

MPU6050 accelgyro;
int16_t ax, ay, az;
int16_t gx, gy, gz;
int16_t n = 0;  // Changed from float to int16_t for speed
unsigned long prevMicros = 0;  // For precise timing

void setup() {
  #if I2CDEV_IMPLEMENTATION == I2CDEV_ARDUINO_WIRE
      Wire.begin();
  #elif I2CDEV_IMPLEMENTATION == I2CDEV_BUILTIN_FASTWIRE
      Fastwire::setup(400, true);
  #endif
    
  Serial.begin(115200);
  Wire.begin();
  delay(1000);  // Small delay to stabilize

  // initialize device
  Serial.println("Initializing I2C devices...");
  accelgyro.initialize();

  // verify connection
  Serial.println("Testing device connections...");
  Serial.println(accelgyro.testConnection() ? "MPU6050 connection successful" : "MPU6050 connection failed");

}


void loop() {
  unsigned long currentMicros = micros();  // Get current time

  // Read acceleration data
  accelgyro.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  n = ax;  // Assign ax to n (use integer instead of float for speed)

  // Send data via nRF24L01
  radio.write(&n, sizeof(n));

  // Print data with minimal Serial overhead
  Serial.print("Sent: "); Serial.print(n);
  Serial.print(" | Time gap: "); Serial.print(currentMicros - prevMicros);
  Serial.println(" μs");
  
  prevMicros = currentMicros; // Update last time
}
