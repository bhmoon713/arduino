#define CS_PIN 7
#include <SPI.h>

void setup() {
  Serial.begin(115200);
  SPI.begin();
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  delay(100);

  // Read WHO_AM_I (0x75)
  uint8_t whoami = readRegister(0x75);
  Serial.print("WHO_AM_I: 0x"); Serial.println(whoami, HEX);

  // Wake up (write 0x00 to PWR_MGMT0 [0x1F])
  writeRegister(0x1F, 0x0F);  // Enable accel & gyro (default ODRs)

  // Wait for sensor to stabilize
  delay(100);
}

void loop() {
  int16_t ax = (readRegister(0x1F) << 8) | readRegister(0x20);  // X1 | X0
  Serial.print("Raw Accel X: "); Serial.println(ax);
  delay(200);
}

uint8_t readRegister(uint8_t reg) {
  digitalWrite(CS_PIN, LOW);
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  SPI.transfer(reg | 0x80); // Read
  uint8_t value = SPI.transfer(0x00);
  SPI.endTransaction();
  digitalWrite(CS_PIN, HIGH);
  return value;
}

void writeRegister(uint8_t reg, uint8_t value) {
  digitalWrite(CS_PIN, LOW);
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  SPI.transfer(reg & 0x7F); // Write
  SPI.transfer(value);
  SPI.endTransaction();
  digitalWrite(CS_PIN, HIGH);
}
