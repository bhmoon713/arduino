#include <Wire.h>
#define ENCODER_PIN 2          // Left motor encoder.

long rotations = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("\t Ready");
  pinMode(13, OUTPUT);
  pinMode(ENCODER_PIN, INPUT);
  attachInterrupt( digitalPinToInterrupt(ENCODER_PIN), updateEncoder, RISING);
}

void updateEncoder() {
  rotations += 1;
  Serial.println(rotations);
  if( rotations % 2 == 0) {
      digitalWrite(13, LOW);
  }else {
      digitalWrite(13, HIGH);
  }
}

void loop() {
  
}