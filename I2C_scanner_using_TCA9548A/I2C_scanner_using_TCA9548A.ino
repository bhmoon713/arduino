#include <Wire.h>
#define TCAADDR 0x70

void tcaselect(uint8_t i) {
  if (i > 7) return;
 
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();  
}

void setup() {
  Wire.begin();  // Initialize I2C communication (using default SDA and SCL pins: 21, 22)
  delay(1000);
  
  Serial.begin(115200);
  while (!Serial);
  Serial.println("\nTCAScanner ready!");
}

void loop() {
  for (uint8_t t = 0; t < 6; t++) {
    tcaselect(t);
    Serial.print("TCA Port #"); Serial.println(t);

    for (uint8_t addr = 0; addr <= 127; addr++) {
      Wire.beginTransmission(addr);
      if (addr == TCAADDR) {
        Serial.println("This is TCA9458A");
      }
      if (Wire.endTransmission() == 0) {
        Serial.print("Found I2C 0x"); Serial.println(addr, HEX);
      }
    }
    Wire.flush();  // Enable interrupts after each I2C transaction
  }

  Serial.println("\ndone");
  delay(2500);
}
