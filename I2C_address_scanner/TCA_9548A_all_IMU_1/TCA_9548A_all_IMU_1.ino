/**
 * TCA9548 I2CScanner.ino -- I2C bus scanner for Arduino
 *
 * Based on https://playground.arduino.cc/Main/I2cScanner/
 *
 */

int addr = 0x68;                                     //MPU-6050 I2C address (0x68 or 0x69)
int acc_calibration_value = 1000;                            //Enter the accelerometer calibration value

byte start, received_byte, low_bat;

int left_motor, throttle_left_motor, throttle_counter_left_motor, throttle_left_motor_memory;
int right_motor, throttle_right_motor, throttle_counter_right_motor, throttle_right_motor_memory;
int battery_voltage;
int receive_counter;
int gyro_pitch_data_raw, gyro_yaw_data_raw, accelerometer_data_raw;

long gyro_yaw_calibration_value, gyro_pitch_calibration_value;

unsigned long loop_timer;

float angle_gyro, angle_acc, angle, self_balance_pid_setpoint;
float pid_error_temp, pid_i_mem, pid_setpoint, gyro_input, pid_output, pid_last_d_error;
float pid_output_left, pid_output_right;


#include "Wire.h"
#include <basicMPU6050.h> 
basicMPU6050<> imu;
#define TCAADDR 0x70

void tcaselect(uint8_t i) {
  if (i > 7) return;
 
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();  
}


// standard Arduino setup()
void setup()
{
    while (!Serial);
    delay(1000);

    Wire.begin();
   
    Serial.begin(9600);
    Serial.println("\nTCAScanner ready!");
   
    for (uint8_t t=0; t<8; t++) {
      tcaselect(t);
      Serial.print("TCA Port #"); Serial.println(t);

      for (uint8_t addr = 0; addr<=127; addr++) {
        Wire.beginTransmission(addr);
        if (addr == TCAADDR) continue;
        if (!Wire.endTransmission()) {
          Serial.print("Found I2C 0x");  Serial.println(addr,HEX);
          
        }
      }
       for (addr = 0x68; addr<=0x69; addr++) {
        Serial.begin(9600);                                                       //Start the serial port at 9600 kbps
        Wire.begin();                                                             //Start the I2C bus as master
        
        //By default the MPU-6050 sleeps. So we have to wake it up.
        Wire.beginTransmission(addr);                                     //Start communication with the address found during search.
        Wire.write(0x6B);                                                         //We want to write to the PWR_MGMT_1 register (6B hex)
        Wire.write(0x00);                                                         //Set the register bits as 00000000 to activate the gyro
        Wire.endTransmission();                                                   //End the transmission with the gyro.
        //Set the full scale of the gyro to +/- 250 degrees per second
        Wire.beginTransmission(addr);                                     //Start communication with the address found during search.
        Wire.write(0x1B);                                                         //We want to write to the GYRO_CONFIG register (1B hex)
        Wire.write(0x00);                                                         //Set the register bits as 00000000 (250dps full scale)
        Wire.endTransmission();                                                   //End the transmission with the gyro
        //Set the full scale of the accelerometer to +/- 4g.
        Wire.beginTransmission(addr);                                     //Start communication with the address found during search.
        Wire.write(0x1C);                                                         //We want to write to the ACCEL_CONFIG register (1A hex)
        Wire.write(0x08);                                                         //Set the register bits as 00001000 (+/- 4g full scale range)
        Wire.endTransmission();                                                   //End the transmission with the gyro
        //Set some filtering to improve the raw data.
        Wire.beginTransmission(addr);                                     //Start communication with the address found during search
        Wire.write(0x1A);                                                         //We want to write to the CONFIG register (1A hex)
        Wire.write(0x03);                                                         //Set the register bits as 00000011 (Set Digital Low Pass Filter to ~43Hz)
        Wire.endTransmission();                                                   //End the transmission with the gyro 

  

     }
    }
    Serial.println("\ndone");
    delay(5000);
}

void loop() {
    for (uint8_t t=0; t<8; t++) {
      tcaselect(t);          
      for (addr = 0x68; addr<=0x69; addr++) {
          Wire.beginTransmission(addr);                                     //Start communication with the gyro
          if (!Wire.endTransmission()) {
          Wire.write(0x3F);                                                         //Start reading at register 3F
          Wire.endTransmission();                                                   //End the transmission
          Wire.requestFrom(addr, 2);                                        //Request 2 bytes from the gyro
          accelerometer_data_raw = Wire.read()<<8|Wire.read();                      //Combine the two bytes to make one integer
          accelerometer_data_raw += acc_calibration_value;                          //Add the accelerometer calibration value
          if(accelerometer_data_raw > 8200)accelerometer_data_raw = 8200;           //Prevent division by zero by limiting the acc data to +/-8200;
          if(accelerometer_data_raw < -8200)accelerometer_data_raw = -8200;         //Prevent division by zero by limiting the acc data to +/-8200;
        
          angle_acc = asin((float)accelerometer_data_raw/8200.0)* 57.296;           //Calculate the current angle according to the accelerometer
        
          if(start == 0 && angle_acc > -0.5&& angle_acc < 0.5){                     //If the accelerometer angle is almost 0
            angle_gyro = angle_acc;                                                 //Load the accelerometer angle in the angle_gyro variable
            start = 1;                                                              //Set the start variable to start the PID controller
          }
          
          Wire.beginTransmission(addr);                                     //Start communication with the gyro
          Wire.write(0x43);                                                         //Start reading at register 43
          Wire.endTransmission();                                                   //End the transmission
          Wire.requestFrom(addr, 4);                                        //Request 4 bytes from the gyro
          gyro_yaw_data_raw = Wire.read()<<8|Wire.read();                           //Combine the two bytes to make one integer
          gyro_pitch_data_raw = Wire.read()<<8|Wire.read();                         //Combine the two bytes to make one integer
          
          gyro_pitch_data_raw -= gyro_pitch_calibration_value;                      //Add the gyro calibration value
          angle_gyro += gyro_pitch_data_raw * 0.000031;                             //Calculate the traveled during this loop angle and add this to the angle_gyro variable
            gyro_yaw_data_raw -= gyro_yaw_calibration_value;                          //Add the gyro calibration value
        //Uncomment the following line to make the compensation active
        //angle_gyro -= gyro_yaw_data_raw * 0.0000003;                            //Compensate the gyro offset when the robot is rotating
      
        angle_gyro = angle_gyro * 0.9996 + angle_acc * 0.0004;                    //Correct the drift of the gyro angle with the accelerometer angle
      
        Serial.print("CH");
        Serial.print(t);
        Serial.print("-");
        Serial.print(addr, HEX);
        Serial.print('\t');    // prints a tab character
        Serial.print("gyro_yaw_data_raw:   ");
        Serial.println(gyro_yaw_data_raw);
        
        Serial.print("CH");
        Serial.print(t);
        Serial.print("-");
        Serial.print(addr, HEX);
        Serial.print('\t');    // prints a tab character
        Serial.print("gyro_pitch_data_raw:  ");
        Serial.print(gyro_pitch_data_raw);
        Serial.println(" ");    // prints a tab character
        }
      }
      }
      Serial.println( " " ); 
      Serial.write(13);       // ESC command

}
