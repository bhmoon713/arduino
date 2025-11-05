#include<Wire.h>
const int MPU2=0x69,MPU1=0x68;
int16_t AcX[2],AcY[2],AcZ[2],Tmp[2],GyX[2],GyY[2],GyZ[2];
int gyro_x[2], gyro_y[2], gyro_z[2];
long acc_x[2], acc_y[2], acc_z[2], acc_total_vector[2];
int temperature[2];
long gyro_x_cal[2], gyro_y_cal[2], gyro_z_cal[2];
long loop_timer;
int lcd_loop_counter;
float angle_pitch, angle_roll;
int angle_pitch_buffer, angle_roll_buffer;
boolean set_gyro_angles;
float angle_roll_acc, angle_pitch_acc;
float angle_pitch_output, angle_roll_output;
void read_mpu_6050_data(int addr);
void setup_mpu_6050_registers(int addr);
void setup_mpu_6050_registers(int addr);
void read_mpu_6050_data(int addr);
int addr0 = 0x68;
int addr1 = 0x69;



 
//-------------------------------------------------\setup loop\------------------------------------------------------------ 
 void setup(){ 
      Wire.begin(); 
      Serial.begin(115200); 
      setup_mpu_6050_registers(MPU1);     
      setup_mpu_6050_registers(MPU2);
      Serial.print("Calibrating gyro 0x68 at CH");                                    //Print text to screen
  for (int cal_int = 0; cal_int < 2000 ; cal_int ++){                  //Run this code 2000 times
    if(cal_int % 25 == 0)Serial.print(".");                           //Print a dot on the LCD every 125 readings
    GetMpuValue1(MPU1);                                          //Read the raw acc and gyro data from the MPU-6050
    gyro_x_cal[0] += gyro_x[0];                                              //Add the gyro x-axis offset to the gyro_x_cal variable
    gyro_y_cal[0] += gyro_y[0];                                              //Add the gyro y-axis offset to the gyro_y_cal variable
    gyro_z_cal[0] += gyro_z[0];                                              //Add the gyro z-axis offset to the gyro_z_cal variable
    delay(4);                                                          //Delay 3us to simulate the 250Hz program loop
   }

    Serial.println(" ");
    Serial.print("0x68:");
    gyro_x_cal[0] /= 2000;                                                //Divide the gyro_x_cal variable by 2000 to get the avarage offset
    Serial.print(gyro_x_cal[0]);
    Serial.print(" , ");
    gyro_y_cal[0] /= 2000;                                                //Divide the gyro_y_cal variable by 2000 to get the avarage offset
    Serial.print(gyro_y_cal[0]);
    Serial.print(" , ");
    gyro_z_cal[0] /= 2000;                                                //Divide the gyro_z_cal variable by 2000 to get the avarage offset
    Serial.println(gyro_z_cal[0]);
  loop_timer = micros();                                               //Reset the loop timer


  Serial.print("Calibrating gyro 0x69 at CH");                                    //Print text to screen
  for (int cal_int = 0; cal_int < 2000 ; cal_int ++){                  //Run this code 2000 times
    if(cal_int % 25 == 0)Serial.print(".");                           //Print a dot on the LCD every 125 readings
    GetMpuValue2(MPU2);                                          //Read the raw acc and gyro data from the MPU-6050
    gyro_x_cal[1] += gyro_x[1];                                              //Add the gyro x-axis offset to the gyro_x_cal variable
    gyro_y_cal[1] += gyro_y[1];                                              //Add the gyro y-axis offset to the gyro_y_cal variable
    gyro_z_cal[1] += gyro_z[1];                                              //Add the gyro z-axis offset to the gyro_z_cal variable
    delay(4);                                                          //Delay 3us to simulate the 250Hz program loop
  }
    Serial.println(" ");
    Serial.print("0x69:");
    gyro_x_cal[1] /= 2000;                                                //Divide the gyro_x_cal variable by 2000 to get the avarage offset
    Serial.print(gyro_x_cal[1]);
    Serial.print(" , ");
    gyro_y_cal[1] /= 2000;                                                //Divide the gyro_y_cal variable by 2000 to get the avarage offset
    Serial.print(gyro_y_cal[1]);
    Serial.print(" , ");
    gyro_z_cal[1] /= 2000;                                                //Divide the gyro_z_cal variable by 2000 to get the avarage offset
    Serial.println(gyro_z_cal[1]);
  loop_timer = micros();                                               //Reset the loop timer
      
    } 
     
//---------------------------------------------------\void loop\------------------------------------------------------------
 void loop(){
   
      //get values for first mpu having address of 0x68   
      GetMpuValue1(MPU1);
      gyro_x[0]=gyro_x[0]- gyro_x_cal[0];      
      gyro_y[0]=gyro_y[0]- gyro_y_cal[0];
      gyro_z[0]=gyro_z[0]- gyro_z_cal[0];

      /*Serial.print("AcX0 = ");
      Serial.print(acc_x[0]);
      Serial.print(" , AcY0 = "); 
      Serial.print(acc_y[0]);
      Serial.print(" , AcZ0 = ");
      Serial.print(acc_z[0]);  
      */
      Serial.print("GyX0 = ");
      Serial.print(gyro_x[0]); 
      Serial.print(" , GyY0 = "); 
      Serial.print(gyro_y[0]);
      Serial.print(" , GyZ0 = ");
      Serial.print(gyro_z[0]); 
      
      //get values for second mpu having address of 0x69
      GetMpuValue2(MPU2);
      gyro_x[1]=gyro_x[1]- gyro_x_cal[1];
      gyro_y[1]=gyro_y[1]- gyro_y_cal[1];
      gyro_z[1]=gyro_z[1]- gyro_z_cal[1];
      
      /*Serial.print("  , AcX1 = ");
      Serial.print(acc_x[1]);
      Serial.print(" , AcY1 = "); 
      Serial.print(acc_y[1]);
      Serial.print(" , AcZ1 = ");
      Serial.print(acc_z[1]);  
      */
      Serial.print(" , GyX1 = ");
      Serial.print(gyro_x[1]); 
      Serial.print(" , GyY1 = "); 
      Serial.print(gyro_y[1]);
      Serial.print(" , GyZ1 = ");
      Serial.println(gyro_z[1]);  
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
      Wire.write(0x08);                                                    //Set the requested starting register
      Wire.endTransmission();                                              //End the transmission
  }
