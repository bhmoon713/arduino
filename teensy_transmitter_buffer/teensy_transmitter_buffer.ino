#include "FastIMU.h"
#include <Wire.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define IMU_ADDRESS 0x68
MPU6050 IMU;
RF24 radio(9, 10);
const byte address[6] = "00001";

// ✅ Declare `calib` properly
calData calib;

// ✅ Buffer Configuration
const int BUFFER_SIZE = 100;
const int PACKET_SIZE = 10; // ✅ Send 16 values per packet
int16_t accelX_buffer[BUFFER_SIZE];
volatile int bufferIndex = 0;

IntervalTimer sensorTimer;  // Timer for sensor readings

// ✅ Reads Sensor Every 500µs
void readSensor() {
  if (bufferIndex < BUFFER_SIZE) {
    IMU.update();
    AccelData accelData;
    IMU.getAccel(&accelData);
    accelX_buffer[bufferIndex] = accelData.accelX * 1000;  // Convert to int16_t
    bufferIndex++;
  }
}

void setup() {
  Wire.begin();
  Wire.setClock(1000000);  // ✅ Fast I2C
  Serial.begin(115200);

  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_2MBPS);
  radio.setRetries(5, 15);  // ✅ More retries to prevent packet loss
  radio.stopListening();

  int err = IMU.init(calib, IMU_ADDRESS);
  if (err) {
    Serial.println("IMU Init Error");
    while (true);
  }

  IMU.setAccelRange(2);
  sensorTimer.begin(readSensor, 500);  // ✅ Start reading sensor every 500µs
}

void loop() {
  static unsigned long lastSendTime = 0;
  unsigned long now = micros();

  if (now - lastSendTime >= 5000) {  // ✅ Send buffer every 50ms
    lastSendTime = now;

    if (bufferIndex >= BUFFER_SIZE) {  
      bufferIndex = 0;

      // ✅ Ensure buffer is fully written before sending
      // for (int i = 0; i < BUFFER_SIZE; i++) {
      //   if (accelX_buffer[i] == 0) accelX_buffer[i] = accelX_buffer[i - 1];  // Replace zeros
      // }

      // ✅ Send buffer in 16-value chunks
      for (int i = 0; i < BUFFER_SIZE; i += PACKET_SIZE) {
        radio.write(&accelX_buffer[i], PACKET_SIZE * sizeof(int16_t));
        Serial.print(accelX_buffer[i]);Serial.print(" ");
      }
      Serial.println("");

      Serial.println("✅ Sent full buffer");
    }
  }
}

