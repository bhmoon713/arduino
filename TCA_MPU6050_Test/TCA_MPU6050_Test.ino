 #include "I2Cdev.h"
#include "MPU6050.h"//mpu library
#include "Wire.h"//i2c library
#define TCAADDR 0x70 //mux address

MPU6050 sensor_1;

int ax1, ay1, az1;
//MPU address
#define MPU 0x68

void tcaselect(uint8_t i)//read mux buses
{
  if (i > 7) return;
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();
}

void setup() {

  Wire.begin();           //Ininit I2C  and serial port
  tcaselect(1);
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  Serial.begin(57600);
  
  if (sensor_1.testConnection()) Serial.println("Sensor iniciado correctamente");
  else Serial.println("Error al iniciar el sensor");

}

void loop() {
  tcaselect(1);
  Wire.beginTransmission(MPU); 
  sensor_1.getAcceleration(&ax1, &ay1, &az1);
  Wire.write(0x3B);  // register MPU6050  starting with register 0x3B (ACCEL_XOUT_H)
  Wire.endTransmission(false);
  Wire.requestFrom(MPU,6,true);// From 0x3B, it gets 6 registers 
  ax1=Wire.read()<<8|Wire.read();//Each value uses 2 registers
  ay1=Wire.read()<<8|Wire.read();
  az1=Wire.read()<<8|Wire.read();
  float accel_ang_x1=atan(ax1/sqrt(pow(ay1,2) + pow(az1,2)))*(180.0/3.14);//x angle
  float accel_ang_y1=atan(ay1/sqrt(pow(ax1,2) + pow(az1,2)))*(180.0/3.14);//y angle
  Serial.print("Inclinacion en X1:");
  Serial.println(accel_ang_x1); 
  
  Serial.print("Inclinacion en Y1:");
  Serial.println(accel_ang_y1);


  delay(500);
}
