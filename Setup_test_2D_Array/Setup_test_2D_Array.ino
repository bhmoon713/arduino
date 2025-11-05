#include <Wire.h>

//Declaring some global variables
//int gyro_x[2][8];
//int gyro_y[2][8];
//int gyro_z[2][8];
int gyro_x,gyro_y,gyro_z;

int addr ;
//long acc_x[2][8];
//long acc_y[2][8];
//long acc_z[2][8];
long acc_x,acc_y,acc_z;

long acc_total_vector[2][8];
int i = 0;
int j = 0;
int temperature;
long gyro_x_cal[2][8];
long gyro_y_cal[2][8];
long gyro_z_cal[2][8];

long loop_timer;
int lcd_loop_counter;
float angle_pitch, angle_roll;
int angle_pitch_buffer, angle_roll_buffer;
boolean set_gyro_angles;
float angle_roll_acc, angle_pitch_acc;
float angle_pitch_output, angle_roll_output;

#define TCAADDR 0x70

void tcaselect(uint8_t i) {
  if (i > 7) return;
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();  
}

void setup() {
  Wire.begin();                                                          //Start I2C as master
  Serial.begin(57600);                                                   //Use only for debugging
  pinMode(13, OUTPUT);                                                   //Set output 13 (LED) as output
  for (uint8_t t=0; t<8; t++) {
      tcaselect(t);
      Serial.print("TCA Port #"); Serial.println(t);
  //setup_mpu_6050_registers();                                          //Setup the registers of the MPU-6050 (500dfs / +/-8g) and start the gyro
  //Activate the MPU-6050
  for (addr = 0x68; addr<=0x69; addr++) {
    Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
    //if (addr == TCAADDR) continue;
    if (!Wire.endTransmission()) {
    Wire.write(0x6B);                                                    //Send the requested starting register
    Wire.write(0x00);                                                    //Set the requested starting register
    Wire.endTransmission();                                              //End the transmission
    //Configure the accelerometer (+/-8g)
    Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
    Wire.write(0x1C);                                                    //Send the requested starting register
    Wire.write(0x10);                                                    //Set the requested starting register
    Wire.endTransmission();                                              //End the transmission
    //Configure the gyro (500dps full scale)
    Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
    Wire.write(0x1B);                                                    //Send the requested starting register
    Wire.write(0x08);                                                    //Set the requested starting register
    Wire.endTransmission();                                              //End the transmission
    digitalWrite(13, HIGH);                                              //Set digital output 13 high to indicate startup
    Serial.print("Resister set up done for 0x"); Serial.print(addr,HEX); 
    Serial.print(" on CH");   Serial.println(t);                                       //Print text to screen
    }
  }
}

  Serial.print("  MPU-6050 IMU");                                        //Print text to screen
  Serial.println("     V1.0");                                           //Print text to screen

  delay(1500);                                                           //Delay 1.5 second to display the text

   j = 0;
  for (uint8_t t=0; t<8; t++) {
      tcaselect(t);
      i = 0;
  for (addr = 0x68; addr<=0x69; addr++) {  
    Serial.print("\nCalibrating gyro for 0x"); Serial.print(addr,HEX);   //Print text to screen
    Serial.print(" on CH");   Serial.println(t);                         //Print text to screen
    Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
    if (!Wire.endTransmission()) {
      for (int cal_int = 0; cal_int < 2000 ; cal_int ++){                    //Run this code 2000 times
      if(cal_int % 25 == 0)Serial.print(".");                                //Print a dot on the LCD every 125 readings
      //read_mpu_6050_data();                                                //Read the raw acc and gyro data from the MPU-6050
        Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
        Wire.write(0x3B);                                                    //Send the requested starting register
        Wire.endTransmission();                                              //End the transmission
        Wire.requestFrom(addr,14);                                           //Request 14 bytes from the MPU-6050
        while(Wire.available() < 14);                                        //Wait until all the bytes are received
        acc_x= Wire.read()<<8|Wire.read();                                  //Add the low and high byte to the acc_x variable
        acc_y= Wire.read()<<8|Wire.read();                                  //Add the low and high byte to the acc_y variable
        acc_z= Wire.read()<<8|Wire.read();                                  //Add the low and high byte to the acc_z variable
        temperature = Wire.read()<<8|Wire.read();                            //Add the low and high byte to the temperature variable
        gyro_x= Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_x variable
        gyro_y= Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_y variable
        gyro_z= Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_z variable
        gyro_x_cal[i][j] += gyro_x;                                                //Add the gyro x-axis offset to the gyro_x_cal variable
        gyro_y_cal[i][j] += gyro_y;                                                //Add the gyro y-axis offset to the gyro_y_cal variable
        gyro_z_cal[i][j] += gyro_z;                                                //Add the gyro z-axis offset to the gyro_z_cal variable
        delay(3);                                                            //Delay 3us to simulate the 250Hz program loop
    }
  }  
    gyro_x_cal[i][j] /= 2000;                                                  //Divide the gyro_x_cal variable by 2000 to get the avarage offset
    Serial.print("\ngyro_x_cal:"); Serial.println(gyro_x_cal[i][j]);
    //Serial.print('\t');    // prints a tab character
    gyro_y_cal[i][j] /= 2000;                                                  //Divide the gyro_y_cal variable by 2000 to get the avarage offset
    Serial.print("gyro_y_cal:"); Serial.println(gyro_y_cal[i][j]);
    //Serial.print('\t');    // prints a tab character
    gyro_z_cal[i][j] /= 2000;                                                  //Divide the gyro_z_cal variable by 2000 to get the avarage offset
    Serial.print("gyro_z_cal:"); Serial.println(gyro_z_cal[i][j]); Serial.println(" ");
    digitalWrite(13, LOW);                                               //All done, turn the LED off
    
    loop_timer = micros();                                               //Reset the loop timer
    
    Serial.print("i = "); Serial.println(i);
    Serial.print("j = "); Serial.println(j); 
    i = i + 1;
  }
    j = j + 1;
  }
  Serial.println("Gyro Calibration Summary");
  Serial.println("          x_cal y_cal   z_cal");
  for(int j=0; j<8 ; j++) {
    for(int i=0; i<2 ; i++) {
    Serial.print("CH");Serial.print(j);Serial.print(" ");Serial.print(j); Serial.print(i); Serial.print(": ");
    Serial.print(gyro_x_cal[i][j]); Serial.print('\t');  
    Serial.print(gyro_y_cal[i][j]); Serial.print('\t'); Serial.println(gyro_z_cal[i][j]);
    }  
  }
}



void loop() {
  // put your main code here, to run repeatedly:

}
