#include <BluetoothSerial.h>

BluetoothSerial SerialBT;

void setup() {
  Serial.begin(115200);

  // Replace with the MAC address of the transmitter
  uint8_t transmitterMAC[] = {0x80, 0x64, 0x6F, 0x23, 0x24, 0xE4};// 80:64:6f:23:24:e4

  // Initialize Bluetooth in slave mode for direct connection
  if (!SerialBT.begin("ESP32_MPU6050_Receiver", true)) {
    Serial.println("Bluetooth initialization failed!");
    while (1);
  }

  // Try to connect to the transmitter
  if (SerialBT.connect(transmitterMAC)) {
    Serial.println("Connected to transmitter.");
  } else {
    Serial.println("Failed to connect to transmitter.");
    while (1);
  }
}

void loop() {
  if (SerialBT.available()) {
    String receivedData = SerialBT.readStringUntil('\n');
    Serial.println(receivedData);
  }
}
