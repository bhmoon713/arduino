/*
  Rui Santos & Sara Santos - Random Nerd Tutorials
  Complete project details at https://RandomNerdTutorials.com/esp-now-esp32-arduino-ide/
  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.
  The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
*/
#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>

void setup_mpu_6050_registers(int addr);
void read_mpu_6050_data(int addr);

int addr0 = 0x68;
int addr1 = 0x69;

long acc_x, acc_y, acc_z;
//int gyro_x, gyro_y, gyro_z;

// REPLACE WITH YOUR RECEIVER MAC Address
uint8_t broadcastAddress[] = {0x94, 0x3C, 0xC6, 0xBB, 0xA0, 0x5C}; //94:3c:c6:bb:a0:5c
const int ledPin = 25; // Pin where the LED is connected
// Structure example to send data
// Must match the receiver structure
typedef struct struct_message {
  float a;
  float b;
  float c;
} struct_message;

// Create a struct_message called myData
struct_message myData;

esp_now_peer_info_t peerInfo;

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}
 
void setup() {
  // Init Serial Monitor
  Wire.begin();                                                        //Start I2C as master
  Serial.begin(115200);
 
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  pinMode(ledPin, OUTPUT); // Set pin 25 as output
  digitalWrite(ledPin, HIGH); // Turn the LED ON
  
  setup_mpu_6050_registers(0x68);                                      //Setup the registers of the MPU-6050 (500dfs / +/-8g) and start the gyro
  
  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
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
 
void loop() {
  // Set values to send
  read_mpu_6050_data(0x68);                                            //Read the raw acc and gyro data from the MPU-6050
  myData.a = acc_x;
  myData.b = acc_y;
  myData.c = acc_z;
  
  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  delay(100);
}

void setup_mpu_6050_registers(int addr){
  //Activate the MPU-6050
  Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
  Wire.write(0x6B);                                                    //Send the requested starting register
  Wire.write(0x00);                                                    //Set the requested starting register
  Wire.endTransmission();                                              //End the transmission
  //Configure the accelerometer (+/-8g)
  Wire.beginTransmission(addr);                                        //Start communicating with the MPU-6050
  Wire.write(0x1C);                                                    //Send the requested starting register
  Wire.write(0x00);                                                    //Set the requested starting register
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
  Wire.write(0x08);                                                    //Set the requested starting register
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
  //temperature = Wire.read()<<8|Wire.read();                            //Add the low and high byte to the temperature variable
  //gyro_x = Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_x variable
  //gyro_y = Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_y variable
  //gyro_z = Wire.read()<<8|Wire.read();                                 //Add the low and high byte to the gyro_z variable
}