#include "FastIMU.h"
#include <Wire.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define IMU_ADDRESS 0x68
MPU6050 IMU;
RF24 radio(9, 10);
const byte address[6] = "00001";
float n = 0.0;
AccelData accelData;
calData calib = {0};
unsigned long prevMillis = 0;

void setup() {
  Wire.begin();
  Wire.setClock(1000000);  // 🔥 Increase I2C speed to 1MHz (Teensy supports it!)
  
  Serial.begin(115200);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_2MBPS);  // 🔥 Fastest nRF24 speed
  radio.stopListening();

  int err = IMU.init(calib, IMU_ADDRESS);
  if (err) {
    Serial.println("IMU Init Error");
    while (true);
  }

  IMU.setAccelRange(2);  // 🔥 Set lowest accel range for fast reads
}

void loop() {
  unsigned long currentMillis = micros();

  IMU.update();
  IMU.getAccel(&accelData);

  n = accelData.accelX;
  int testData = (int)(n * 1000);  // Convert float to int for faster sending

  // 🔥 Send data without waiting for ACK (non-blocking)
  if (radio.write(&testData, sizeof(testData))) {
    Serial.print("Sent: ");
    Serial.println(testData);
  } else {
    Serial.println("Failed to send data!");
  }

  // 🔥 Limit Serial output (print every 10ms instead of every loop)
  if (currentMillis - prevMillis >= 10000) {
    Serial.print("AccelX: ");
    Serial.print(n);
    Serial.print("\tSent: ");
    Serial.print(testData);
    Serial.print("\tTime gap: ");
    Serial.println(currentMillis - prevMillis);
    prevMillis = currentMillis;
  }

  // 🔥 No delay, let nRF24 handle timing
}
