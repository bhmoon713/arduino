#include <MPU6050_tockn.h>
#include <Wire.h>

#define LED_PIN 7          // WS2812B data pin connected to D7
#define NUM_LEDS 1         // Number of LEDs in the strip (change if more than one LED)

MPU6050 mpu6050(Wire);

long timer = 0;

// Declare variables for acceleration values and their squares and cubics
float accX, accY, accZ;
float accXSquared, accYSquared, accZSquared;
float accTotalSquard ;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);
}

void loop() {
  mpu6050.update();

  if (millis() - timer > 10) {
    // Get acceleration values
    accX = mpu6050.getAccX();
    accY = mpu6050.getAccY();
    accZ = mpu6050.getAccZ();

    // Calculate squares and cubics
    accXSquared = accX * accX;
    accYSquared = accY * accY;
    accZSquared = accZ * accZ;

    accTotalSquard= accXSquared + accYSquared + accZSquared ;

    /* Print values for debugging
    Serial.print("accX: "); Serial.print(accX);
    Serial.print("\taccY: "); Serial.print(accY);
    Serial.print("\taccZ: "); Serial.print(accZ);

    Serial.print("\taccX^2: "); Serial.print(accXSquared);
    Serial.print("\taccY^2: "); Serial.print(accYSquared);
    Serial.print("\taccZ^2: "); Serial.print(accZSquared);
*/
    //Serial.print("\taccTotalSquard: "); 
    Serial.println(accZ);

    timer = millis();
  }
}
