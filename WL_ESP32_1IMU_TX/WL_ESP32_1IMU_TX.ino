#include <Wire.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;

// MPU6050 I2C address
const int MPU6050_ADDR = 0x68;

// Accelerometer registers
const int ACCEL_XOUT_H = 0x3B;
const int ACCEL_YOUT_H = 0x3D;
const int ACCEL_ZOUT_H = 0x3F;

// Sampling rate in Hz
const int samplingRate = 20; // 2 kHz
unsigned long lastTransmission = 0;

// LED configuration
const int ledPin = 25; // LED connected to GPIO 25
unsigned long lastBlinkTime = 0; // To track time for LED blinking
const int blinkInterval = 50;    // LED blink interval in milliseconds
bool ledState = LOW;             // Current state of the LED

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

  // Initialize I2C and MPU6050
  setupMPU6050();

  // Initialize Bluetooth
  if (!SerialBT.begin("ESP32_MPU6050_Transmitter")) {
    Serial.println("Bluetooth initialization failed!");
    while (1);
  }

  // // Print the ESP32's MAC address
  // String macAddress = SerialBT.getMacAddress();
  // Serial.println("ESP32 Bluetooth MAC Address: " + macAddress);

  // Initialize LED pin
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState);

  Serial.println("Transmitter ready.");
}

void loop() {
  unsigned long currentTime = micros();

  // Accelerometer data transmission logic
  if (currentTime - lastTransmission >= 1000000 / samplingRate) {
    lastTransmission = currentTime;

    // Read raw accelerometer data
    int16_t accelX = readRawData(ACCEL_XOUT_H);
    int16_t accelY = readRawData(ACCEL_YOUT_H);
    int16_t accelZ = readRawData(ACCEL_ZOUT_H);

    // Format data as a comma-separated string
    String data = String(accelX) + "," + String(accelY) + "," + String(accelZ) + "\n";

    // Transmit over Bluetooth
    SerialBT.print(data);
  }

  // LED blinking logic (independent of the accelerometer sampling)
  if (millis() - lastBlinkTime >= blinkInterval) {
    lastBlinkTime = millis();
    ledState = !ledState; // Toggle LED state
    digitalWrite(ledPin, ledState);
  }
}
