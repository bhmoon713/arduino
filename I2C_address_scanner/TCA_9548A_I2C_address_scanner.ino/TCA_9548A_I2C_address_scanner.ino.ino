#include <Wire.h>

#define TCA_ADDR 0x70 // TCA9548A default address

/*
void scanI2CDevices() {
  Wire.beginTransmission(TCA_ADDR);
  Wire.write(0xFF); // Enable all channels of TCA9548A
  Wire.endTransmission();
}
*/

void setup() {
  Serial.begin(115200);
  while (!Serial);
  Wire.begin();
  Wire.beginTransmission(TCA_ADDR);
  Wire.write(0xFF); // Enable all channels of TCA9548A
  Wire.endTransmission();
}

void loop() {
  for (uint8_t channel = 0; channel < 6; channel++) {
    Wire.beginTransmission(TCA_ADDR);
    Wire.write(1 << channel); // Select the channel
    Wire.endTransmission();

    delay(10); // Wait for the selected channel to settle

    Serial.print("Scanning devices on TCA9548A channel ");
    Serial.println(channel);

    for (uint8_t addr = 1; addr <= 127; addr++) {
      Wire.beginTransmission(addr);
      if (Wire.endTransmission() == 0) {
        Serial.print("Found I2C device at address 0x");
        if (addr < 16) {
          Serial.print("0");
        }
        Serial.println(addr, HEX);
      }
    }
    Serial.println("");
    
  }
  Serial.println("*******************************************************");
  delay(2500);
  
}
