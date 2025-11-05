#include <Wire.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;

// MPU6050 I2C address
const int MPU6050_ADDR = 0x68;

// Accelerometer registers
const int ACCEL_XOUT_H = 0x3B;
const int ACCEL_YOUT_H = 0x3D;
const int ACCEL_ZOUT_H = 0x3F;

// Circular buffer configuration
const int BUFFER_SIZE = 128; // Buffer for 128 data points (fits within typical Bluetooth throughput)
int16_t dataBuffer[BUFFER_SIZE][3]; // Each data point includes accelX, accelY, accelZ
int bufferWriteIndex = 0;
int bufferReadIndex = 0;

// Sampling rate in Hz
const int samplingRate = 2000; // 2 kHz
unsigned long lastSampleTime = 0;

// LED configuration
const int ledPin = 25; // LED connected to GPIO 25
unsigned long lastBlinkTime = 0; // LED blinking interval
const int blinkInterval = 50;
bool ledState = LOW;

void setupMPU6050() {
  Wire.begin();
  // Wake up the MPU6050 (clear sleep mode bit, register 0x6B)
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00); // Set to 0 to wake up the sensor
  Wire.endTransmission();
}

int16_t readRawData(int registerAddress) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(registerAddress);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, 2, true);

  int16_t value = Wire.read() << 8 | Wire.read();
  return value;
}

void setup() {
  Serial.begin(115200);

  // Initialize MPU6050
  setupMPU6050();

  // Initialize Bluetooth
  if (!SerialBT.begin("ESP32_MPU6050_Transmitter")) {
    Serial.println("Bluetooth initialization failed!");
    while (1);
  }

  // Initialize LED pin
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState);

  Serial.println("Transmitter ready.");
}

void loop() {
  unsigned long currentTime = micros();

  // Sample accelerometer data
  if (currentTime - lastSampleTime >= 1000000 / samplingRate) {
    lastSampleTime = currentTime;

    // Read raw accelerometer data
    int16_t accelX = readRawData(ACCEL_XOUT_H);
    int16_t accelY = readRawData(ACCEL_YOUT_H);
    int16_t accelZ = readRawData(ACCEL_ZOUT_H);

    // Store data in the circular buffer
    dataBuffer[bufferWriteIndex][0] = accelX;
    dataBuffer[bufferWriteIndex][1] = accelY;
    dataBuffer[bufferWriteIndex][2] = accelZ;
    bufferWriteIndex = (bufferWriteIndex + 1) % BUFFER_SIZE;
  }

  // Transmit data if available
  while (bufferReadIndex != bufferWriteIndex) {
    // Send a data packet (6 bytes: accelX, accelY, accelZ as int16_t)
    SerialBT.write((uint8_t*)&dataBuffer[bufferReadIndex], sizeof(dataBuffer[bufferReadIndex]));
    bufferReadIndex = (bufferReadIndex + 1) % BUFFER_SIZE;
  }

  // Blink LED every 50ms
  if (millis() - lastBlinkTime >= blinkInterval) {
    lastBlinkTime = millis();
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
  }
}
