#include <Wire.h>

//Declaring some global variables
int gyro_x, gyro_y, gyro_z;
long acc_x, acc_y, acc_z, acc_total_vector;
int temperature;
long gyro_x_cal[2], gyro_y_cal[2], gyro_z_cal[2];
long loop_timer;
//int lcd_loop_counter;
//float angle_pitch, angle_roll;
//int angle_pitch_buffer, angle_roll_buffer;
//boolean set_gyro_angles;
//float angle_roll_acc, angle_pitch_acc;
//float angle_pitch_output, angle_roll_output;
void read_mpu_6050_data(int addr);
void setup_mpu_6050_registers(int addr);
int addr0 = 0x68;

void setup() {
  Wire.begin();                                                        //Start I2C as master
  Serial.begin(57600);                                                 //Use only for debugging
  setup_mpu_6050_registers(0x68);                                      //Setup the registers of the MPU-6050 (500dfs / +/-8g) and start the gyro
  delay(1500);
  
  Serial.print("Calibrating gyro 0x68 at CH");                                    //Print text to screen
  for (int cal_int = 0; cal_int < 2000 ; cal_int ++){                  //Run this code 2000 times
    if(cal_int % 25 == 0)Serial.print(".");                           //Print a dot on the LCD every 125 readings
    read_mpu_6050_data(0x68);                                          //Read the raw acc and gyro data from the MPU-6050
    gyro_x_cal[0] += gyro_x;                                              //Add the gyro x-axis offset to the gyro_x_cal variable
    gyro_y_cal[0] += gyro_y;                                              //Add the gyro y-axis offset to the gyro_y_cal variable
    gyro_z_cal[0] += gyro_z;                                              //Add the gyro z-axis offset to the gyro_z_cal variable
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
}

void loop(){
  read_mpu_6050_data(0x68);                                            //Read the raw acc and gyro data from the MPU-6050
  gyro_x -= gyro_x_cal[0];                                                //Subtract the offset calibration value from the raw gyro_x value
  gyro_y -= gyro_y_cal[0];                                                //Subtract the offset calibration value from the raw gyro_y value
  gyro_z -= gyro_z_cal[0];                                                //Subtract the offset calibration value from the raw gyro_z value
  
  //Serial.print("Gyro at 0x68: ");
  Serial.print(gyro_x);
  Serial.print(",  ");    // prints a tab character 
  Serial.print(gyro_y);
  Serial.print(", ");    // prints a tab character //Write the roll and pitch values to the LCD display
  Serial.println(gyro_z);

  while(micros() - loop_timer < 4000);                                 //Wait until the loop_timer reaches 4000us (250Hz) before starting the next loop
  loop_timer = micros();                                               //Reset the loop timer
  //Reset the loop timer
}


//Fuctions Setup gyro and read data from gyro..
void setup_mpu_6050_registers(int addr){
  //Activate the MPU-6050
  Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
  Wire.write(0x6B);                                                    //Send the requested starting register
  Wire.write(0x00);                                                    //Set the requested starting register
  Wire.endTransmission();                                              //End the transmission
  //Configure the accelerometer (+/-8g)
  Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
  Wire.write(0x1C);                                                    //Send the requested starting register
  Wire.write(0x10);                                                    //Set the requested starting register
  /*
  Accelerometer Sensitivity (Register 0x1C):
  0x00 → ±2g
  0x08 → ±4g
  0x10 → ±8g (currently set in your code)
  0x18 → ±16g
  */
  Wire.endTransmission();                                              //End the transmission
  //Configure the gyro (500dps full scale)
  Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
  Wire.write(0x1B);                                                    //Send the requested starting register
  Wire.write(0x00);                                                    //Set the requested starting register
  /*
  Gyroscope Sensitivity (Register 0x1B):
  0x00 → ±250°/s
  0x08 → ±500°/s (currently set in your code)
  0x10 → ±1000°/s
  0x18 → ±2000°/s
  */
  Wire.endTransmission();                                              //End the transmission
}

void read_mpu_6050_data(int addr){                                     //Subroutine for reading the raw gyro and accelerometer data
  Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
  Wire.write(0x3B);                                                    //Send the requested starting register
  Wire.endTransmission();                                              //End the transmission
  Wire.requestFrom(addr,14);                                           //Request 14 bytes from the MPU-6050
  while(Wire.available() < 14);                                        //Wait until all the bytes are received
  acc_x = Wire.read()<<8|Wire.read();                                  //Add the low and high byte to the acc_x variable
  acc_y = Wire.read()<<8|Wire.read();                                  //Add the low and high byte to the acc_y variable
  acc_z = Wire.read()<<8|Wire.read();                                  //Add the low and high byte to the acc_z variable
  temperature = Wire.read()<<8|Wire.read();                            //Add the low and high byte to the temperature variable
  gyro_x = Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_x variable
  gyro_y = Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_y variable
  gyro_z = Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_z variable
}
