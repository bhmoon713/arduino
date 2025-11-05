/* Get tilt angles on X and Y, and rotation angle on Z
 * Angles are given in degrees
 * 
 * License: MIT
 */

#include "Wire.h"
#include <MPU6050_light.h>

float AngleX, AngleY, AngleZ;
String CommandFromPC;


MPU6050 mpu(Wire);
unsigned long timer = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  
  byte status = mpu.begin();
  //Serial.print(F("MPU6050 status: "));
  //Serial.println(status);
  while(status!=0){ } // stop everything if could not connect to MPU6050
  
  //Serial.println(F("Calculating offsets, do not move MPU6050"));
  delay(1000);
  // mpu.upsideDownMounting = true; // uncomment this line if the MPU6050 is mounted upside-down
  mpu.calcOffsets(); // gyro and accelero
  //Serial.println("Done!\n");
}

void loop() {
  mpu.update();
  AngleX = mpu.getAngleX(); 
  AngleY = mpu.getAngleY(); 
  AngleZ = mpu.getAngleZ();
  Serial.println(AngleY); 
  delay(500);
  /*
  if(Serial.available()>0)
  {
    CommandFromPC = Serial.readStringUntil('\n');
    if(CommandFromPC == "Hello Arduino"){
      Serial.println("What is hy Bidding My Master");
    } else if (CommandFromPC =="Get Angle") {
    Serial.print(" ");
      Serial.print(AngleX);
      Serial.print(",");
      Serial.print(AngleY);
      Serial.print(",");
      
      //Serial.println(AngleY);
    }
  }
  */
}
