

#include <Wire.h>
#include <EEPROM.h>
#include <OneButton.h>

#define TCAADDR 0x70
#define buttonPin  13  
#define LED_CAL 33
#define LED_OP 32

//Declaring some global variables
int16_t gyro_x, gyro_y, gyro_z;
long acc_x, acc_y, acc_z, acc_total_vector;
float gyro_x_cal, gyro_y_cal, gyro_z_cal;
int temperature;
void SaveCal68();
void GetCal68();
bool currentstate = 0;
int CALN = 2000 ;

// TCA Wake up---------------------------------------------------------------------------------------------------------
void tcaselect(uint8_t i) {
  if (i > 7) return;
 
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();  
}


void setup() {
  Wire.begin();                                                        //Start I2C as master
  Wire.setClock(400000);
  Serial.begin(115200);   
  EEPROM.begin(512);        //Use only for debugging
  delay(2000); 
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(LED_CAL, OUTPUT);
  pinMode(LED_OP, OUTPUT);
  tcaselect(0);  
  setup_mpu_6050_registers();                                          //Setup the registers of the MPU-6050 (500dfs / +/-8g) and start the gyro
  if (digitalRead(buttonPin) == LOW) {            // Switch was pressed
    digitalWrite(LED_CAL, 1);   // turn the LED on (HIGH is the voltage level)
    delay(3000);                                   // Slight delay to debounce
    Calibration();
    // Indicate state on LED
  }
  GetCal68();
  /*
  Serial.print("0x68 at CH:");Serial.print("0");Serial.print(" :");
  Serial.print(gyro_x_cal, 2); Serial.print(",");
  Serial.print(gyro_y_cal, 2); Serial.print(",");
  Serial.println(gyro_z_cal, 2); 
  */
  digitalWrite(LED_OP, 1);   // turn the LED on (HIGH is the voltage level)
}



void loop(){
  tcaselect(0);  
  read_mpu_6050_data();                                                //Read the raw acc and gyro data from the MPU-6050
  
  gyro_x -= gyro_x_cal;                                                //Subtract the offset calibration value from the raw gyro_x value
  gyro_y -= gyro_y_cal;                                                //Subtract the offset calibration value from the raw gyro_y value
  gyro_z -= gyro_z_cal;                                                //Subtract the offset calibration value from the raw gyro_z value
  Serial.print("Pitch:");
  Serial.print(gyro_x);
  Serial.print(",");
  Serial.print("Roll:");
  Serial.println(gyro_y);
  delay(3);                                                          //Delay 3us to simulate the 250Hz program loop
  
}



void setup_mpu_6050_registers(){
      //Activate the MPU-6050
      Wire.beginTransmission(0x68);                                        //Start communicating with the MPU-6050
      Wire.write(0x6B);                                                    //Send the requested starting register
      Wire.write(0x00);                                                    //Set the requested starting register
      Wire.endTransmission();                                              //End the transmission
      //Configure the accelerometer (+/-8g)
      Wire.beginTransmission(0x68);                                        //Start communicating with the MPU-6050
      Wire.write(0x1C);                                                    //Send the requested starting register
      Wire.write(0x10);                                                    //Set the requested starting register
      Wire.endTransmission();                                              //End the transmission
      //Configure the gyro (500dps full scale)
      Wire.beginTransmission(0x68);                                        //Start communicating with the MPU-6050
      Wire.write(0x1B);                                                    //Send the requested starting register
      Wire.write(0x08);                                                    //0x00 for ±250dps/ 0x08 for ±500dps/ 0x10 for ±1000dps 0x18 for ±2000dps
      Wire.endTransmission();                                              //End the transmission
}

void read_mpu_6050_data(){    
      Wire.beginTransmission(0x68); 
      Wire.write(0x3B); // starting with register 0x3B (ACCEL_XOUT_H) 
      Wire.endTransmission();                                              //End the transmission
      Wire.requestFrom(0x68,14);                                           //Request 14 bytes from the MPU-6050
      acc_x = Wire.read()<<8|Wire.read();// 0x3B (ACCEL_XOUT_H) & 0x3C (ACCEL_XOUT_L)
      acc_y = Wire.read()<<8|Wire.read();//0x3D (ACCEL_YOUT_H) & 0x3E (ACCEL_YOUT_L)
      acc_z = Wire.read()<<8|Wire.read();// 0x3F (ACCEL_ZOUT_H) & 0x40 (ACCEL_ZOUT_L)
      temperature = Wire.read()<<8|Wire.read();// 0x41 (TEMP_OUT_H) & 0x42 (TEMP_OUT_L)
      gyro_x = Wire.read()<<8|Wire.read();// 0x43 (GYRO_XOUT_H) & 0x44 (GYRO_XOUT_L)
      gyro_y = Wire.read()<<8|Wire.read();// 0x45 (GYRO_YOUT_H) & 0x46 (GYRO_YOUT_L)
      gyro_z = Wire.read()<<8|Wire.read();// 0x47 (GYRO_ZOUT_H) & 0x48 (GYRO_ZOUT_L)

}
     
void Calibration(){
      for (int cal_int = 0; cal_int < CALN ; cal_int ++){                  //Run this code 2000 times
          if(cal_int % 10 == 0){
            //Serial.print(".");                              //Print a dot on the LCD every 125 readings
            digitalWrite(LED_CAL, currentstate);   // turn the LED on (HIGH is the voltage level)
            currentstate = !currentstate;           // revere state
          }
          read_mpu_6050_data();                                              //Read the raw acc and gyro data from the MPU-6050
          
          gyro_x_cal += gyro_x;                                              //Add the gyro x-axis offset to the gyro_x_cal variable
          gyro_y_cal += gyro_y;                                              //Add the gyro y-axis offset to the gyro_y_cal variable
          gyro_z_cal += gyro_z;                                              //Add the gyro z-axis offset to the gyro_z_cal variable
          delay(10);                                                          //Delay 3us to simulate the 250Hz program loop
         }
        gyro_x_cal /= CALN;                                                  //Divide the gyro_x_cal variable by 2000 to get the avarage offset
        gyro_y_cal /= CALN;                                                  //Divide the gyro_y_cal variable by 2000 to get the avarage offset
        gyro_z_cal /= CALN;                                                  //Divide the gyro_z_cal variable by 2000 to get the avarage offset
        SaveCal68();
        digitalWrite(LED_CAL, 0);   // turn the LED on (HIGH is the voltage level)
}


void SaveCal68(){
  EEPROM.put(10, gyro_x_cal);
  EEPROM.commit();
  EEPROM.put(20, gyro_y_cal);
  EEPROM.commit();
  EEPROM.put(30, gyro_z_cal);
  EEPROM.commit();
 
}

void GetCal68(){
  EEPROM.get(10, gyro_x_cal);
  EEPROM.get(20, gyro_y_cal);
  EEPROM.get(30, gyro_z_cal);
  /*
  Serial.print("0x68 at CH:");Serial.print("0");Serial.print(" :");
  Serial.print(gyro_x_cal, 2); Serial.print(",");
  Serial.print(gyro_y_cal, 2); Serial.print(",");
  Serial.println(gyro_z_cal, 2); 
  */
}
