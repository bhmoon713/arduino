#include <esp_now.h>
#include <WiFi.h>
#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps612.h"   // "" is user defined library.
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include <Wire.h>
#define TCAADDR 0x70

// Enable 0x69 for internal MUO6050
const int ledPin_pw = 13; // Pin number for GPIO 25 on Arduino Uno
const int ledPin_op = 14; // Pin number for GPIO 25 on Arduino Uno

// Variables for test data
int int_value;
float float_value ;
float count=0 ;
bool bool_value = true;

// initialize the two MPUs with their I2C ID
MPU6050 mpu68(0x68);
MPU6050 mpu69(0x69);

uint8_t error_code = 0U;      // return status after each device operation (0 = success, !0 = error)

// MAC Address of responder - edit as required
// uint8_t broadcastAddress[] = {0x24, 0xD7, 0xEB, 0x7E, 0x51, 0x60}; // E1 ESP chip MAC address
// uint8_t broadcastAddress[] = {0xC8, 0xF0, 0x9E, 0xB9, 0x8F, 0xE0}; // E3 Blender project 
// uint8_t broadcastAddress[] = {0x94, 0x3C, 0xC6, 0xBB, 0x27, 0x14}; // E4 Jay Hand project
// uint8_t broadcastAddress[] = {0x40, 0x91, 0x51, 0xE3, 0xA0, 0x98}; // E6 Jay Hand project New corrected board
// uint8_t broadcastAddress[] = {0x40, 0x91, 0x51, 0xE3, 0xA0, 0x94}; // E7 after MD failure
uint8_t broadcastAddress[] = {0x94, 0x3C, 0xC6, 0xBB, 0xA0, 0x5C}; //E8

typedef struct struct_message {
  int id;
  float w68;
  float x68;
  float y68;
  float z68;
  float w69;
  float x69;
  float y69;
  float z69;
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

// TCA Wake up---------------------------------------------------------------------------------------------------------
void tcaselect(uint8_t i) {
  if (i > 8) return;
  //i = 1;
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();  
}

void setup() {
  pinMode(ledPin_pw, OUTPUT); // Set the pin as OUTPUT
  pinMode(ledPin_op, OUTPUT); // Set the pin as OUTPUT
  digitalWrite(ledPin_pw, HIGH);
  Wire.begin();
  // it seems that we cannot use too high clock rate, due to the long I2C wire.
  // cannot flash firmware if signal integrity is too bad.
  // Wire.setClock(400000);
  Wire.setClock(100000);
  Serial.begin(115200);
  
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); //disable brownout detector
  
    // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);
  Serial.println("WIFI ready");

  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  Serial.println("ESP_now ready");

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

  // Select channel
  for (uint8_t t=0; t<6; t++) {
    tcaselect(t);

  // initialize device
  Serial.print("{\"key\": \"/log\", \"value\": \"Initializing device 0x68...\", \"level\": \"DEBUG\"}\n");
  mpu68.initialize();
  error_code = mpu68.dmpInitialize();
  
  // 1 = initial memory load failed
  // 2 = DMP configuration updates failed
  // (if it's going to break, usually the code will be 1)
  if (error_code == 1U) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x68 initialization failed: initial memory load failed.\", \"level\": \"ERROR\"}\n");
    while (1) {}
  }
  if (error_code == 2U) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x68 initialization failed: DMP configuration updates failed.\", \"level\": \"ERROR\"}\n");
    while (1) {}
  }
  
  Serial.print("{\"key\": \"/log\", \"value\": \"Initializing device 0x69...\", \"level\": \"DEBUG\"}\n");
  mpu69.initialize();
  error_code = mpu69.dmpInitialize();

  // 1 = initial memory load failed
  // 2 = DMP configuration updates failed
  // (if it's going to break, usually the code will be 1)
  if (error_code == 1U) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x68 initialization failed: initial memory load failed.\", \"level\": \"ERROR\"}\n");
    while (1) {}
  }
  if (error_code == 2U) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x68 initialization failed: DMP configuration updates failed.\", \"level\": \"ERROR\"}\n");
    while (1) {}
  }

  
  // verify connection
  if (!mpu68.testConnection()) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x68 connection failed.\", \"level\": \"ERROR\"}\n"); 
  }
  if (!mpu69.testConnection()) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x69 connection failed.\", \"level\": \"ERROR\"}\n");
  }

  // supply your own gyro offsets here, scaled for min sensitivity
  mpu68.setXGyroOffset(0);
  mpu68.setYGyroOffset(0);
  mpu68.setZGyroOffset(0);
  mpu68.setXAccelOffset(0);
  mpu68.setYAccelOffset(0);
  mpu68.setZAccelOffset(0);
  mpu69.setXGyroOffset(0);
  mpu69.setYGyroOffset(0);
  mpu69.setZGyroOffset(0);
  mpu69.setXAccelOffset(0);
  mpu69.setYAccelOffset(0);
  mpu69.setZAccelOffset(0);
  
  
  // Calibration Time: generate offsets and calibrate our MPU6050
  mpu68.CalibrateAccel(6);
  mpu68.CalibrateGyro(6);
  mpu69.CalibrateAccel(6);
  mpu69.CalibrateGyro(6);

  // calibration procedure will dump garbage on serial, we use a newline to fence it
  Serial.print("\n");

  // turn on the DMP, now that it's ready
  Serial.print("{\"key\": \"/log\", \"value\": \"Enabling DMP...\", \"level\": \"DEBUG\"}\n");
  mpu68.setDMPEnabled(true);
  mpu69.setDMPEnabled(true);
  Serial.print("{\"key\": \"/log\", \"value\": \"Device ready.\", \"level\": \"INFO\"}\n");
  Serial.print("CH:");Serial.print(t);Serial.println(" DMP turned on");
  }
  // Turn on LED to inform initialization done well
  digitalWrite(ledPin_op, HIGH);
}

void loop() {
  // Get the Latest packet 
  uint8_t fifo_buffer68[64]; // FIFO storage buffer
  uint8_t fifo_buffer69[64]; // FIFO storage buffer
  // orientation/motion vars


  // Channel selection
  for (uint8_t t=0; t<6; t++) {
    tcaselect(t);
  if (!mpu68.dmpGetCurrentFIFOPacket(fifo_buffer68)) {
    return;
  }
  if (!mpu69.dmpGetCurrentFIFOPacket(fifo_buffer69)) {
    return;
  }

  Quaternion q68;           // [w, x, y, z]         quaternion container
  Quaternion q69;           // [w, x, y, z]         quaternion container

  
  mpu68.dmpGetQuaternion(&q68, fifo_buffer68);
  mpu69.dmpGetQuaternion(&q69, fifo_buffer69);

  Serial.print("CH");Serial.print(t);Serial.print("_");Serial.print("value: "); 
  Serial.print(q68.w);Serial.print(", ");
  Serial.print(q68.x);Serial.print(", ");
  Serial.print(q68.y);Serial.print(", ");
  Serial.print(q68.z);Serial.print(" // ");
  Serial.print(q69.w);Serial.print(", ");
  Serial.print(q69.x);Serial.print(", ");
  Serial.print(q69.y);Serial.print(", ");
  Serial.print(q69.z);
  Serial.println(" ");

// Format structured data for Wifi transmition
  myData.id = t+1;
  myData.w68 = q68.w;
  myData.x68 = q68.x;
  myData.y68 = q68.y;
  myData.z68 = -q68.z;
  myData.w69 = q69.w;
  myData.x69 = q69.x;
  myData.y69 = q69.y;
  myData.z69 = -q69.z;


  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));

  if (result == ESP_OK) {
    Serial.println("Sending confirmed");
  }
  else {
    Serial.println("Sending error");
    }
  }
  //delay(16);  // 60Hz
}
