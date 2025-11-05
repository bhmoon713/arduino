#include <SPI.h>

#define CS_PIN 7  // Your external IMU's chip select
#define WHO_AM_I 0x75

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  // Configure CS pin
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);  // Deselect

  SPI.begin();

  delay(10);

  byte who_am_i = readRegister(WHO_AM_I);

  Serial.print("WHO_AM_I register: 0x");
  Serial.println(who_am_i, HEX);

  if (who_am_i == 0x47) {
    Serial.println("ICM-42688 detected and working.");
  } else {
    Serial.println("Sensor not responding properly (check wiring, power, CS pin).");
  }
}

void loop() {
  // Do nothing
}

byte readRegister(byte reg) {
  digitalWrite(CS_PIN, LOW);  // Select sensor
  SPI.transfer(reg | 0x80);   // Read operation
  byte value = SPI.transfer(0x00);  // Dummy byte to receive
  digitalWrite(CS_PIN, HIGH); // Deselect
  return value;
}
