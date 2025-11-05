/*trying new clock cycle to 125Hz, works very well!! 10% acc contibution much faster. TCA 2D matrix 
*/

#include<Wire.h>

#include <EEPROM.h>


#define TCAADDR 0x70



const int MPU2=0x69,MPU1=0x68;

float gyro_x[2], gyro_y[2], gyro_z[2];
float acc_x[2], acc_y[2], acc_z[2], acc_total_vector[2][8];
int temperature[2];


float gyro_x_cal[2][8], gyro_y_cal[2][8], gyro_z_cal[2][8];
long loop_timer;
int lcd_loop_counter;
float angle_pitch[2][8], angle_roll[2][8];
int angle_pitch_buffer, angle_roll_buffer;
boolean set_gyro_angles;
float angle_roll_acc[2][8], angle_pitch_acc[2][8];
float angle_pitch_acc_cal[2][8], angle_roll_acc_cal[2][8];
float angle_pitch_output[2][8], angle_roll_output[2][8];

//Indexing  
int i = 0;
int j = 0;

void GetMpuValue1(const int MPU);
void GetMpuValue2(const int MPU);

void setup_mpu_6050_registers(const int MPU);

void SaveCal68();
void SaveCal69();

void GetCal68();
void GetCal69();

int addr0 = 0x68;
int addr1 = 0x69;



 
//-------------------------------------------------\setup loop\------------------------------------------------------------ 
 
 void tcaselect(uint8_t i) {
  if (i > 7) return;
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();  
}
 
// -------------------------------- Wake and Calibration----------------------- 
 void setup(){ 
      Wire.begin(); 
      Serial.begin(115200); 
      for (uint8_t j=0; j<8; j++) {
          tcaselect(j);
          Serial.print("TCA Port #"); Serial.print(j); Serial.println(" selected:");
          setup_mpu_6050_registers(MPU1);     
          
          Serial.print("Calibrating gyro 0x68 at CH");  Serial.print(j);        //Print text to screen
          for (int cal_int = 0; cal_int < 2000 ; cal_int ++){                  //Run this code 2000 times
              if(cal_int % 25 == 0)Serial.print(".");                           //Print a dot on the LCD every 125 readings
              GetMpuValue1(MPU1);                                          //Read the raw acc and gyro data from the MPU-6050
              gyro_x_cal[0][j] += gyro_x[0];                                              //Add the gyro x-axis offset to the gyro_x_cal variable
              gyro_y_cal[0][j] += gyro_y[0];                                              //Add the gyro y-axis offset to the gyro_y_cal variable
              gyro_z_cal[0][j] += gyro_z[0];                                              //Add the gyro z-axis offset to the gyro_z_cal variable
              delay(4);                                                          //Delay 3us to simulate the 250Hz program loop
             }
          
              Serial.println(" ");
              Serial.print("0x68:");
              gyro_x_cal[0][j] /= 2000;                                                //Divide the gyro_x_cal variable by 2000 to get the avarage offset
              Serial.print(gyro_x_cal[0][j]);
              Serial.print(" , ");
              gyro_y_cal[0][j] /= 2000;                                                //Divide the gyro_y_cal variable by 2000 to get the avarage offset
              Serial.print(gyro_y_cal[0][j]);
              Serial.print(" , ");
              gyro_z_cal[0][j] /= 2000;                                                //Divide the gyro_z_cal variable by 2000 to get the avarage offset
              Serial.println(gyro_z_cal[0][j]);
            loop_timer = micros();                                               //Reset the loop timer
        
          //Serial.print("TCA Port #"); Serial.print(j); Serial.print("selected:");
          setup_mpu_6050_registers(MPU2);
          Serial.print("Calibrating gyro 0x69 at CH");  Serial.print(j);                                   //Print text to screen
          for (int cal_int = 0; cal_int < 2000 ; cal_int ++){                  //Run this code 2000 times
            if(cal_int % 25 == 0)Serial.print(".");                           //Print a dot on the LCD every 125 readings
            GetMpuValue2(MPU2);                                          //Read the raw acc and gyro data from the MPU-6050
            gyro_x_cal[1][j] += gyro_x[1];                                              //Add the gyro x-axis offset to the gyro_x_cal variable
            gyro_y_cal[1][j] += gyro_y[1];                                              //Add the gyro y-axis offset to the gyro_y_cal variable
            gyro_z_cal[1][j] += gyro_z[1];                                              //Add the gyro z-axis offset to the gyro_z_cal variable
            delay(4);                                                          //Delay 3us to simulate the 250Hz program loop
          }
            Serial.println(" ");
            Serial.print("0x69:");
            gyro_x_cal[1][j] /= 2000;                                                //Divide the gyro_x_cal variable by 2000 to get the avarage offset
            Serial.print(gyro_x_cal[1][j]);
            Serial.print(" , ");
            gyro_y_cal[1][j] /= 2000;                                                //Divide the gyro_y_cal variable by 2000 to get the avarage offset
            Serial.print(gyro_y_cal[1][j]);
            Serial.print(" , ");
            gyro_z_cal[1][j] /= 2000;                                                //Divide the gyro_z_cal variable by 2000 to get the avarage offset
            Serial.println(gyro_z_cal[1][j]);
            Serial.println(" ");
            
          loop_timer = micros();                                               //Reset the loop timer
      }            
          SaveCal68();
          SaveCal69();
 }
    
//---------------------------------------------------\void loop\------------------------------------------------------------
 void loop(){
   
      GetCal68();
      for (uint8_t j=0; j<8; j++) {
        Serial.print(gyro_x_cal[0][j], 2); Serial.print(",");
        Serial.print(gyro_y_cal[0][j], 2); Serial.print(",");
        Serial.println(gyro_z_cal[0][j], 2); 
      }
      
      GetCal69(); 
      for (uint8_t j=0; j<8; j++) {
        Serial.print(gyro_x_cal[1][j], 2); Serial.print(",");
        Serial.print(gyro_y_cal[1][j], 2); Serial.print(",");
        Serial.println(gyro_z_cal[1][j], 2); 
      }
      Serial.println(" ");
      delay(5000);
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

void SaveCal68(){
    for (uint8_t j=0; j<8; j++) {
      EEPROM.put(j*12, gyro_x_cal[0][j]);
      EEPROM.put(j*12+4, gyro_y_cal[0][j]);
      EEPROM.put(j*12+8, gyro_z_cal[0][j]);
  }
}

void SaveCal69(){
    for (uint8_t j=0; j<8; j++) {
      EEPROM.put(96+j*12, gyro_x_cal[1][j]);
      EEPROM.put(96+j*12+4, gyro_y_cal[1][j]);
      EEPROM.put(96+j*12+8, gyro_z_cal[1][j]);
  }
}

void GetCal68(){
    for (uint8_t j=0; j<8; j++) {
      EEPROM.get(j*12, gyro_x_cal[0][j]);
      EEPROM.get(j*12+4, gyro_y_cal[0][j]);
      EEPROM.get(j*12+8, gyro_z_cal[0][j]);
  }
}

void GetCal69(){
    for (uint8_t j=0; j<8; j++) {
      EEPROM.get(96+j*12, gyro_x_cal[1][j]);
      //Serial.print("EE Address: ");Serial.print(96+j*12);Serial.print(",");
      EEPROM.get(96+j*12+4, gyro_y_cal[1][j]);
      //Serial.print(96+j*12+4);Serial.print(",");
      EEPROM.get(96+j*12+8, gyro_z_cal[1][j]);
      //Serial.print(96+j*12+8);
  }
}
