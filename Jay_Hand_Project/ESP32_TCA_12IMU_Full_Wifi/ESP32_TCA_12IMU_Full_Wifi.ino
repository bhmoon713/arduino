

#include <Wire.h>
#include <EEPROM.h>
#include <OneButton.h>
#include <esp_now.h>
#include <WiFi.h>

#define TCAADDR 0x70
#define buttonPin  27   // 27 for new board
#define LED_CAL 33
#define LED_OP 32

//Declaring some global variables
const int MPU2=0x69,MPU1=0x68;
int16_t gyro_x[2], gyro_y[2], gyro_z[2];
int16_t acc_x[2], acc_y[2], acc_z[2], acc_total_vector[2][6];
int temperature[2];
float gyro_x_cal[2][6], gyro_y_cal[2][6], gyro_z_cal[2][6];
long loop_timer;
int lcd_loop_counter;
float angle_pitch[2][6], angle_roll[2][6];
int angle_pitch_buffer, angle_roll_buffer;
boolean set_gyro_angles;
float angle_roll_acc[2][6], angle_pitch_acc[2][6];
float angle_pitch_acc_cal[2][6], angle_roll_acc_cal[2][6];
float angle_pitch_output[2][6], angle_roll_output[2][6];
int8_t a = 10 ; //memory starting address

// For wifi data transmit
int int_value;
float float_value ;
float count=0 ;
bool bool_value = true;
// MAC Address of responder - edit as required
//uint8_t broadcastAddress[] = {0x24, 0xD7, 0xEB, 0x7E, 0x51, 0x60}; // Mac address of E1
uint8_t broadcastAddress[] = {0xAC, 0x67, 0xB2, 0x36, 0xD0, 0x00}; // Mac address of E2

// Define a data structure
typedef struct struct_message {
  float CH0_68P;
  float CH0_68R;
  float CH0_69P;
  float CH0_69R;
  float CH1_68P;
  float CH1_68R;
  float CH1_69P;
  float CH1_69R;
  float CH2_68P;
  float CH2_68R;
  float CH2_69P;
  float CH2_69R;
  float CH3_68P;
  float CH3_68R;
  float CH3_69P;
  float CH3_69R;
  float CH4_68P;
  float CH4_68R;
  float CH4_69P;
  float CH4_69R;
  float CH5_68P;
  float CH5_68R;
  float CH5_69P;
  float CH5_69R;
} struct_message;

// Create a structured object
struct_message myData;

// Peer info
esp_now_peer_info_t peerInfo;

// Callback function called when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}


void GetMpuValue1(const int MPU);
void GetMpuValue2(const int MPU);
void setup_mpu_6050_registers(const int MPU);
void SaveCal68();
void SaveCal69();
void GetCal68();
void GetCal69();
void Calibration();
int addr0 = 0x68;
int addr1 = 0x69;
bool currentstate = 0;
int cal = 2000 ;

float contrib = 0.5 ; // acc contibution 

// TCA Wake up---------------------------------------------------------------------------------------------------------
void tcaselect(uint8_t i) {
  if (i > 7) return;
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();  
}

// Set up ---------------------------------------------------------------------------------------------------------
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
  setup_mpu_6050_registers(MPU1);           //Setup the registers of the MPU-6050 (500dfs / +/-8g) and start the gyro
  setup_mpu_6050_registers(MPU2);           //Setup the registers of the MPU-6050 (500dfs / +/-8g) and start the gyro
                                       
  if (digitalRead(buttonPin) == LOW) {            // Switch was pressed
    digitalWrite(LED_CAL, 1);   // turn the LED on (HIGH is the voltage level)
    delay(3000);                                   // Slight delay to debounce
    Calibration();
    // Indicate state on LED
  } 

  // Recall calibration values and show
  GetCal68();
  GetCal69();
  for (uint8_t j=0; j<6; j++) {
      Serial.print("0x68 at CH:");Serial.print(j);Serial.print(" :");
      Serial.print(gyro_x_cal[0][j], 2); Serial.print(",");
      Serial.print(gyro_y_cal[0][j], 2); Serial.print(",");
      Serial.println(gyro_z_cal[0][j], 2); 
      }
      
  for (uint8_t j=0; j<6; j++) {
      Serial.print("0x69 at CH:");Serial.print(j);Serial.print(" :");
      Serial.print(gyro_x_cal[1][j], 2); Serial.print(",");
      Serial.print(gyro_y_cal[1][j], 2); Serial.print(",");
      Serial.println(gyro_z_cal[1][j], 2); 
      }
      Serial.println(""); 
      delay(2000);
  digitalWrite(LED_OP, 1);   // turn the LED showing Operation started


  // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register the send callback
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }


}



void loop(){
    for (uint8_t t=0; t<6; t++) {
      tcaselect(t);          
      //get values for first mpu having address of 0x68   
      GetMpuValue1(MPU1);
      gyro_x[0]=gyro_x[0]- gyro_x_cal[0][t];      
      gyro_y[0]=gyro_y[0]- gyro_y_cal[0][t];
      gyro_z[0]=gyro_z[0]- gyro_z_cal[0][t];


      //Gyro angle calculations
      //0.0000611 = 1 / (250Hz / 65.5)
      //0.0001221 = 1 / (125Hz/ 65.5)
      //angle_pitch[0][t] += gyro_x[0] * 0.0000611;                                   //Calculate the traveled pitch angle and add this to the angle_pitch variable
      //angle_roll[0][t] += gyro_y[0] * 0.0000611;                                    //Calculate the traveled roll angle and add this to the angle_roll variable

      angle_pitch[0][t] += gyro_x[0] * 0.0000611;                                   //Calculate the traveled pitch angle and add this to the angle_pitch variable
      angle_roll[0][t] += gyro_y[0] * 0.0000611;                                    //Calculate the traveled roll angle and add this to the angle_roll variable
      
      
      //0.000001066 = 0.0000611 * (3.142(PI) / 180degr) The Arduino sin function is in radians
      angle_pitch[0][t] += angle_roll[0][t] * sin(gyro_z[0] * 0.000001066);               //If the IMU has yawed transfer the roll angle to the pitch angel
      angle_roll[0][t] -= angle_pitch[0][t] * sin(gyro_z[0] * 0.000001066);               //If the IMU has yawed transfer the pitch angle to the roll angel

      //Accelerometer angle calculations
      acc_total_vector[0][t] = sqrt((acc_x[0]*acc_x[0])+(acc_y[0]*acc_y[0])+(acc_z[0]*acc_z[0]));  //Calculate the total accelerometer vector
      //57.296 = 1 / (3.142 / 180) The Arduino asin function is in radians
      angle_pitch_acc[0][t] = asin((float)acc_y[0]/acc_total_vector[0][t])* 57.296;       //Calculate the pitch angle
      angle_roll_acc[0][t] = asin((float)acc_x[0]/acc_total_vector[0][t])* -57.296;       //Calculate the roll angle

      //Place the MPU-6050 spirit level and note the values in the following two lines for calibration
      angle_pitch_acc[0][t] -= 0.0 ;                                              //angle_pitch_acc_cal[0] Accelerometer calibration value for pitch
      angle_roll_acc[0][t] -= 0.0 ;                                               //angle_roll_acc_cal[0] Accelerometer calibration value for roll
      
      if(set_gyro_angles){                                                 //If the IMU is already started
        angle_pitch[0][t] = angle_pitch[0][t]*(1-contrib) + angle_pitch_acc[0][t]*contrib;     //Correct the drift of the gyro pitch angle with the accelerometer pitch angle
        angle_roll[0][t] = angle_roll[0][t]*(1-contrib) + angle_roll_acc[0][t]*contrib;        //Correct the drift of the gyro roll angle with the accelerometer roll angle
      
      }
      else{                                                                //At first start
        angle_pitch[0][t] = angle_pitch_acc[0][t];                                     //Set the gyro pitch angle equal to the accelerometer pitch angle 
        angle_roll[0][t] = angle_roll_acc[0][t];                                       //Set the gyro roll angle equal to the accelerometer roll angle 
        set_gyro_angles = true;                                            //Set the IMU started flag
      }
      
      //To dampen the pitch and roll angles a complementary filter is used
      angle_pitch_output[0][t] = angle_pitch_output[0][t] * 0.9 + angle_pitch[0][t] * 0.1;   //Take 90% of the output pitch value and add 10% of the raw pitch value
      angle_roll_output[0][t] = angle_roll_output[0][t] * 0.9 + angle_roll[0][t] * 0.1;      //Take 90% of the output roll value and add 10% of the raw roll value

      /*Serial.print("CH");Serial.print(t);Serial.print(" : ");
      Serial.print("0x68 ");
      Serial.print("Pitch:");
      Serial.print(angle_pitch_output[0][t]);
      Serial.print(",  ");    // prints a tab character 
      Serial.print("Roll:") ; 
      Serial.print(angle_roll_output[0][t]);
      Serial.print(" , ");    // prints a tab character //Write the roll and pitch values to the LCD display
      */
      
      // ----------------------------------------------------for x069 ------------------------------------------------------
          
      //get values for second mpu having address of 0x69
      GetMpuValue2(MPU2);
      gyro_x[1]=gyro_x[1]- gyro_x_cal[1][t];
      gyro_y[1]=gyro_y[1]- gyro_y_cal[1][t];
      gyro_z[1]=gyro_z[1]- gyro_z_cal[1][t];
      
      //Gyro angle calculations
      //0.0001221 = 1 / (125Hz / 65.5(500dps) or 32.8(1000dps))
      //0.0002442 = 1 / (62.5Hz / 65.5(500dps) or 32.8(1000dps))
      //0.0000611 = 1 / (250Hz / 65.5)
      //0.0001221 = 1 / (125Hz/ 65.5)
      angle_pitch[1][t] +=gyro_x[1] * 0.0000611;                                   //Calculate the traveled pitch angle and add this to the angle_pitch variable
      angle_roll[1][t] += gyro_y[1] * 0.0000611;                                    //Calculate the traveled roll angle and add this to the angle_roll variable



    
      //0.000001066 = 0.0000611 * (3.142(PI) / 180degr) The Arduino sin function is in radians
      angle_pitch[1][t] += angle_roll[1][t] * sin(gyro_z[1] * 0.000001066);               //If the IMU has yawed transfer the roll angle to the pitch angel
      angle_roll[1][t] -= angle_pitch[1][t] * sin(gyro_z[1] * 0.000001066);               //If the IMU has yawed transfer the pitch angle to the roll angel

      //Accelerometer angle calculations
      acc_total_vector[1][t] = sqrt((acc_x[1]*acc_x[1])+(acc_y[1]*acc_y[1])+(acc_z[1]*acc_z[1]));  //Calculate the total accelerometer vector
      //57.296 = 1 / (3.142 / 180) The Arduino asin function is in radians
      angle_pitch_acc[1][t] = asin((float)acc_y[1]/acc_total_vector[1][t])* 57.296;       //Calculate the pitch angle
      angle_roll_acc[1][t] = asin((float)acc_x[1]/acc_total_vector[1][t])* -57.296;       //Calculate the roll angle

      //Place the MPU-6050 spirit level and note the values in the following two lines for calibration
      angle_pitch_acc[1][t] -= 0.0;                                              //Accelerometer calibration value for pitch
      angle_roll_acc[1][t] -= 0.0;                                               //Accelerometer calibration value for roll

        if(set_gyro_angles){                                                 //If the IMU is already started
        angle_pitch[1][t] = angle_pitch[1][t]*(1-contrib) + angle_pitch_acc[1][t]*contrib;     //Correct the drift of the gyro pitch angle with the accelerometer pitch angle
        angle_roll[1][t] = angle_roll[1][t]*(1-contrib) + angle_roll_acc[1][t]*contrib;        //Correct the drift of the gyro roll angle with the accelerometer roll angle
      }
      else{                                                                //At first start
        angle_pitch[1][t] = angle_pitch_acc[1][t];                                     //Set the gyro pitch angle equal to the accelerometer pitch angle 
        angle_roll[1][t] = angle_roll_acc[1][t];                                       //Set the gyro roll angle equal to the accelerometer roll angle 
        set_gyro_angles = true;                                            //Set the IMU started flag
      }
      
      //To dampen the pitch and roll angles a complementary filter is used
      angle_pitch_output[1][t] = angle_pitch_output[1][t] * 0.9 + angle_pitch[1][t] * 0.1;   //Take 90% of the output pitch value and add 10% of the raw pitch value
      angle_roll_output[1][t] = angle_roll_output[1][t] * 0.9 + angle_roll[1][t] * 0.1;      //Take 90% of the output roll value and add 10% of the raw roll value
      
      /*
      Serial.print("0x69 ");
      Serial.print("Pitch:");
      Serial.print(angle_pitch_output[1][t]);
      Serial.print(",  ");    // prints a tab character 
      Serial.print("Roll:") ; 
      Serial.print(angle_roll_output[1][t]);
      Serial.print(" | ");    // prints a tab character //Write the roll and pitch values to the LCD display
      */
  }
  Serial.println(" ") ; 
  // Format structured data
    //strcpy(myData.a, "Data!");
    myData.CH0_68P = angle_pitch_output[0][0];
    myData.CH0_68R = angle_roll_output[0][0];
    myData.CH0_69P = angle_pitch_output[1][0];
    myData.CH0_69R = angle_roll_output[1][0];
    
    myData.CH1_68P = angle_pitch_output[0][1];
    myData.CH1_68R = angle_roll_output[0][1];
    myData.CH1_69P = angle_pitch_output[1][1];
    myData.CH1_69R = angle_roll_output[1][1];
    
    myData.CH2_68P = angle_pitch_output[0][2];
    myData.CH2_68R = angle_roll_output[0][2];
    myData.CH2_69P = angle_pitch_output[1][2];
    myData.CH2_69R = angle_roll_output[1][2];
    
    myData.CH3_68P = angle_pitch_output[0][3];
    myData.CH3_68R = angle_roll_output[0][3];
    myData.CH3_69P = angle_pitch_output[1][3];
    myData.CH3_69R = angle_roll_output[1][3];
    
    myData.CH4_68P = angle_pitch_output[0][4];
    myData.CH4_68R= angle_roll_output[0][4];
    myData.CH4_69P = angle_pitch_output[1][4];
    myData.CH4_69R = angle_roll_output[1][4];
    
    myData.CH5_68P = angle_pitch_output[0][5];
    myData.CH5_68R = angle_roll_output[0][5];
    myData.CH5_69P = angle_pitch_output[1][5];
    myData.CH5_69R = angle_roll_output[1][5];
    
  
  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  if (result == ESP_OK) {
    Serial.println("Sending confirmed");
  }
  else {
    Serial.println("Sending error");
      }
  
  while(micros() - loop_timer < 4000);                                 //Wait until the loop_timer reaches 4000us (250Hz) before starting the next loop
  loop_timer = micros();                                               //Reset the loop timer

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
      Wire.write(0x08);                                //0x00 for ±250dps/ 0x08 for ±500dps/ 0x10 for ±1000dps 0x18 for ±2000dps
      //Wire.write(0x02);                                                    //trying 1000dps
      //Wire.write(0x10);                                                    //Set the register bits as 00000000 (250dps full scale)
      //Wire.write(0x00);                                                    //Set the register bits as 00000000 (250dps full scale)
      Wire.endTransmission();                                              //End the transmission
  }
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
      if (gyro_x[0] > 32000 ){
        gyro_x[0] = 32000;
      }
      if (gyro_x[0] < -32000){
        gyro_x[0] = -32000;
      }
      
      gyro_y[0] = Wire.read()<<8|Wire.read();// 0x45 (GYRO_YOUT_H) & 0x46 (GYRO_YOUT_L)
      if (gyro_y[0] > 32000 ){
        gyro_y[0] = 32000;
      }
      if (gyro_y[0] < -32000){
        gyro_y[0] = -32000;
      }
      
      gyro_z[0] = Wire.read()<<8|Wire.read();// 0x47 (GYRO_ZOUT_H) & 0x48 (GYRO_ZOUT_L)
      if (gyro_z[0] > 32000 ){
        gyro_z[0] = 32000;
      }
      if (gyro_z[0] < -32000){
        gyro_z[0] = -32000;
      }
      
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
      if (gyro_x[1] > 32000 ){
        gyro_x[1] = 32000;
      }
      if (gyro_x[1] < -32000){
        gyro_x[1] = -32000;
      }
      gyro_y[1] = Wire.read()<<8|Wire.read();// 0x45 (GYRO_YOUT_H) & 0x46 (GYRO_YOUT_L)
      if (gyro_y[1] > 32000 ){
        gyro_y[1] = 32000;
      }
      if (gyro_y[1] < -32000){
        gyro_y[1] = -32000;
      }
      gyro_z[1] = Wire.read()<<8|Wire.read();// 0x47 (GYRO_ZOUT_H) & 0x48 (GYRO_ZOUT_L)
      if (gyro_z[1] > 32000 ){
        gyro_z[1] = 32000;
      }
      if (gyro_z[1] < -32000){
        gyro_z[1] = -32000;
      }
}

void Calibration(){
    Serial.println("Calibration all IMU and store values !");
    for (uint8_t t=0; t<6; t++) {
      tcaselect(t);
      setup_mpu_6050_registers(MPU1);     
      setup_mpu_6050_registers(MPU2);
      Serial.print("Calibrating gyro 0x68 at CH ");Serial.print(t);                                    //Print text to screen
      for (int cal_int = 0; cal_int < cal ; cal_int ++){                  //Run this code 2000 times
        if(cal_int % 10 == 0){
           Serial.print(".");                              //Print a dot on the LCD every 125 readings
           digitalWrite(LED_CAL, currentstate);   // turn the LED on (HIGH is the voltage level)
           currentstate = !currentstate;           // revere state
          }
        GetMpuValue1(MPU1);                                          //Read the raw acc and gyro data from the MPU-6050
        gyro_x_cal[0][t] += gyro_x[0];                                              //Add the gyro x-axis offset to the gyro_x_cal variable
        gyro_y_cal[0][t] += gyro_y[0];                                              //Add the gyro y-axis offset to the gyro_y_cal variable
        gyro_z_cal[0][t] += gyro_z[0];                                              //Add the gyro z-axis offset to the gyro_z_cal variable
        delay(3);                                                          //Delay 3us to simulate the 250Hz program loop
       }

      Serial.println(" ");
      Serial.print("0x68: ");
      gyro_x_cal[0][t] /= cal;                                                //Divide the gyro_x_cal variable by 2000 to get the avarage offset
      Serial.print(gyro_x_cal[0][t]);
      Serial.print(" , ");
      gyro_y_cal[0][t] /= cal;                                                //Divide the gyro_y_cal variable by 2000 to get the avarage offset
      Serial.print(gyro_y_cal[0][t]);
      Serial.print(" , ");
      gyro_z_cal[0][t] /= cal;                                                //Divide the gyro_z_cal variable by 2000 to get the avarage offset
      Serial.println(gyro_z_cal[0][t]);
      SaveCal68();
    loop_timer = micros();                                               //Reset the loop timer


      Serial.print("Calibrating gyro 0x69 at CH "); Serial.print(t);                                  //Print text to screen
      for (int cal_int = 0; cal_int < cal ; cal_int ++){                  //Run this code 2000 times
        if(cal_int % 25 == 0){
          Serial.print(".");                           //Print a dot on the LCD every 125 readings
          digitalWrite(LED_CAL, currentstate);   // turn the LED on (HIGH is the voltage level)
          currentstate = ! currentstate;
          }
        GetMpuValue2(MPU2);                                          //Read the raw acc and gyro data from the MPU-6050
        gyro_x_cal[1][t] += gyro_x[1];                                              //Add the gyro x-axis offset to the gyro_x_cal variable
        gyro_y_cal[1][t] += gyro_y[1];                                              //Add the gyro y-axis offset to the gyro_y_cal variable
        gyro_z_cal[1][t] += gyro_z[1];                                              //Add the gyro z-axis offset to the gyro_z_cal variable
        delay(3);                                                          //Delay 3us to simulate the 250Hz program loop
    }
      Serial.println(" ");
      Serial.print("0x69: ");
      gyro_x_cal[1][t] /= cal;                                                //Divide the gyro_x_cal variable by 2000 to get the avarage offset
      Serial.print(gyro_x_cal[1][t]);
      Serial.print(" , ");
      gyro_y_cal[1][t] /= cal;                                                //Divide the gyro_y_cal variable by 2000 to get the avarage offset
      Serial.print(gyro_y_cal[1][t]);
      Serial.print(" , ");
      gyro_z_cal[1][t] /= cal;                                                //Divide the gyro_z_cal variable by 2000 to get the avarage offset
      Serial.println(gyro_z_cal[1][t]);
      SaveCal69();
    loop_timer = micros();                                               //Reset the loop timer
  }
  digitalWrite(LED_CAL, 0);   // turn the LED on (HIGH is the voltage level)
  Serial.println("Calibration completed");
  delay(1000); 
}


void SaveCal68(){
    for (uint8_t j=0; j<6; j++) {
      EEPROM.put(j*12+a, gyro_x_cal[0][j]);
      EEPROM.commit();
      EEPROM.put(j*12+4+a, gyro_y_cal[0][j]);
      EEPROM.commit();
      EEPROM.put(j*12+8+a, gyro_z_cal[0][j]);
      EEPROM.commit();
  }
}

void SaveCal69(){
    for (uint8_t j=0; j<6; j++) {
      EEPROM.put(96+j*12+a, gyro_x_cal[1][j]);
      EEPROM.commit();
      EEPROM.put(96+j*12+4+a, gyro_y_cal[1][j]);
      EEPROM.commit();
      EEPROM.put(96+j*12+8+a, gyro_z_cal[1][j]);
      EEPROM.commit();
  }
}

void GetCal68(){
    for (uint8_t mem=0; mem<6; mem++) {
      EEPROM.get(mem*12+a, gyro_x_cal[0][mem]);
      EEPROM.get(mem*12+4+a, gyro_y_cal[0][mem]);
      EEPROM.get(mem*12+8+a, gyro_z_cal[0][mem]);
  }
}

void GetCal69(){
    for (uint8_t mem=0; mem<6; mem++) {
      EEPROM.get(96+mem*12+a, gyro_x_cal[1][mem]);
      EEPROM.get(96+mem*12+4+a, gyro_y_cal[1][mem]);
      EEPROM.get(96+mem*12+8+a, gyro_z_cal[1][mem]);
  }
}
