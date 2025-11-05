/*
https://learn.sparkfun.com/tutorials/openlog-hookup-guide/all
*/
//#include <SoftwareSerial.h>
//SoftwareSerial openlog = SoftwareSerial(3, 2); //RX, TX

void setup() {
  //openlog.begin(9600);
  Serial.begin(9600);
  pinMode(13, OUTPUT);
}

int c = 0;

void loop() {
  digitalWrite(13, HIGH);
  Serial.print("count: ");
  Serial.println(c);
  c++;
  delay(50);
  digitalWrite(13, LOW);
  delay(50);
}
