/*new clock cycle to 125Hz, works very well!! 10% acc contibution much faster. TCA 2D matrix 
*/
#include<Wire.h>
// #define TCAADDR 0x70

const int MPU2=0x69,MPU1=0x68;
int gyro_x[2], gyro_y[2], gyro_z[2];
long acc_x[2], acc_y[2], acc_z[2], acc_total_vector[2];
int temperature[2];
long gyro_x_cal[2], gyro_y_cal[2], gyro_z_cal[2];
long loop_timer;
int lcd_loop_counter;
float angle_pitch[2], angle_roll[2];
int angle_pitch_buffer, angle_roll_buffer;
boolean set_gyro_angles;
float angle_roll_acc[2], angle_pitch_acc[2];
float angle_pitch_acc_cal[2], angle_roll_acc_cal[2];
float angle_pitch_output[2], angle_roll_output[2];
  
void GetMpuValue1(const int MPU);
void setup_mpu_6050_registers(const int MPU);
void GetMpuValue2(const int MPU);
int addr0 = 0x68;
int addr1 = 0x69;

float contrib = 0.05 ; // acc contibution 
int cal =4000 ; //number of data collection fo calibration
 


const int TCA_ADDRESS = 0x70;  // TCA9548A I2C address
const int MPU_ADDRESS = 0x68;  // MPU6050 I2C address

void setup() {
  // initialize serial communication at 9600 bits per second:
  Serial.begin(115200);
  // initialize the TCA9548A multiplexer
  Wire.begin();
  Wire.beginTransmission(TCA_ADDRESS);
  Wire.write(1);
  Wire.endTransmission();
  // initialize the MPU6050 sensors
  
  for (int i = 0; i < 8; i++) {
    // select the i-th sensor by configuring the TCA9548A multiplexer
    Wire.beginTransmission(TCA_ADDRESS);
    Wire.write(1 << i);
    Wire.endTransmission();
    // read the data from the i-th sensor
    setup_mpu_6050_registers(MPU1);
    GetMpuValue1(MPU1);
    // print the results to the serial monitor
      Serial.print("  , AcX1 = ");
      Serial.print(acc_x[1]);
      Serial.print(" , AcY1 = "); 
      Serial.print(acc_y[1]);
      Serial.print(" , AcZ1 = ");
      Serial.print(acc_z[1]);  
      
      Serial.print(" , GyX1 = ");
      Serial.print(gyro_x[1]); 
      Serial.print(" , GyY1 = "); 
      Serial.print(gyro_y[1]);
      Serial.print(" , GyZ1 = ");
      Serial.println(gyro_z[1]); 
    // wait a bit before reading the next sensor
    delay(100);
  }

  
}

void loop() {

  }



//----------------------------------------------\user defined functions\-------------------------------------------------- 
      
 
 void GetMpuValue1(const int MPU){ 
   
      Wire.beginTransmission(MPU); 
      Wire.write(0x3B); // starting with register 0x3B (ACCEL_XOUT_H) 
      Wire.endTransmission(false);
      Wire.requestFrom(MPU, 14, true); // request a total of 14 registers 
      acc_x[0] = Wire.read()<<8|Wire.read();// 0x3B (ACCEL_XOUT_H) & 0x3C (ACCEL_XOUT_L)
      acc_y[0] = Wire.read()<<8|Wire.read();//0x3D (ACCEL_YOUT_H) & 0x3E (ACCEL_YOUT_L)
      acc_z[0] = Wire.read()<<8|Wire.read();// 0x3F (ACCEL_ZOUT_H) & 0x40 (ACCEL_ZOUT_L)
      temperature[0] = Wire.read()<<8|Wire.read();// 0x41 (TEMP_OUT_H) & 0x42 (TEMP_OUT_L)
      gyro_x[0] = Wire.read()<<8|Wire.read();// 0x43 (GYRO_XOUT_H) & 0x44 (GYRO_XOUT_L)
      gyro_y[0] = Wire.read()<<8|Wire.read();// 0x45 (GYRO_YOUT_H) & 0x46 (GYRO_YOUT_L)
      gyro_z[0] = Wire.read()<<8|Wire.read();// 0x47 (GYRO_ZOUT_H) & 0x48 (GYRO_ZOUT_L)
      
     }
     
     
 void GetMpuValue2(const int MPU){ 
   
      Wire.beginTransmission(MPU); 
      Wire.write(0x3B); // starting with register 0x3B (ACCEL_XOUT_H) 
      Wire.endTransmission(false);
      Wire.requestFrom(MPU, 14, true); // request a total of 14 registers 

      acc_x[1] = Wire.read()<<8|Wire.read();// 0x3B (ACCEL_XOUT_H) & 0x3C (ACCEL_XOUT_L)
      acc_y[1] = Wire.read()<<8|Wire.read();//0x3D (ACCEL_YOUT_H) & 0x3E (ACCEL_YOUT_L)
      acc_z[1] = Wire.read()<<8|Wire.read();// 0x3F (ACCEL_ZOUT_H) & 0x40 (ACCEL_ZOUT_L)
      temperature[1] = Wire.read()<<8|Wire.read();// 0x41 (TEMP_OUT_H) & 0x42 (TEMP_OUT_L)
      gyro_x[1] = Wire.read()<<8|Wire.read();// 0x43 (GYRO_XOUT_H) & 0x44 (GYRO_XOUT_L)
      gyro_y[1] = Wire.read()<<8|Wire.read();// 0x45 (GYRO_YOUT_H) & 0x46 (GYRO_YOUT_L)
      gyro_z[1] = Wire.read()<<8|Wire.read();// 0x47 (GYRO_ZOUT_H) & 0x48 (GYRO_ZOUT_L)
      
     }
void setup_mpu_6050_registers(const int MPU){
      //Activate the MPU-6050
      Wire.beginTransmission(MPU);                                        //Start communicating with the MPU-6050
      Wire.write(0x6B);                                                    //Send the requested starting register
      Wire.write(0x00);                                                    //Set the requested starting register
      Wire.endTransmission();                                              //End the transmission
      //Configure the accelerometer (+/-8g)
      Wire.beginTransmission(MPU);                                        //Start communicating with the MPU-6050
      Wire.write(0x1C);                                                    //Send the requested starting register
      Wire.write(0x10);                                                    //Set the requested starting register
      Wire.endTransmission();                                              //End the transmission
      //Configure the gyro (500dps full scale)
      Wire.beginTransmission(MPU);                                        //Start communicating with the MPU-6050
      Wire.write(0x1B);                                                    //Send the requested starting register
      Wire.write(0x08);                                                    //Set the requested starting register (500dps full scale) 00001000, (0x03)-00000011 
      //Wire.write(0x02);                                                    //trying 1000dps
      //Wire.write(0x10);                                                    //Set the register bits as 00000000 (250dps full scale)
      //Wire.write(0x00);                                                    //Set the register bits as 00000000 (250dps full scale)
      Wire.endTransmission();                                              //End the transmission
  }
