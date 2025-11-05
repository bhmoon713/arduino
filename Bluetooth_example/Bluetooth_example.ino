#include <SoftwareSerial.h>

SoftwareSerial btSerial(A8, 38);  //RX, TX

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  btSerial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(Serial.available())
     btSerial.write(Serial.read());

  if(btSerial.available())
     Serial.write(btSerial.read());

  if (Bluetooth.available() > 0) {
    dataIn = Bluetooth.read();  // Read the data

Serial.println(dataIn)
}
