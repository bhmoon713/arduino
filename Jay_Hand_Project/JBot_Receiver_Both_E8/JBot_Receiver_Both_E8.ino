/*
Blender project, reading 6 channel both 0x68 and 0x69.
*/

// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <ESP32Servo.h>
//#include <Arduino.h>
//#include <math.h>

Servo index_servo;  // create servo object to control a servo
int index_pos = 0;    // variable to store the servo position
Servo middle_servo;  // create servo object to control a servo
int middle_pos = 0;    // variable to store the servo position
Servo ring_servo;  // create servo object to control a servo
int ring_pos = 0;    // variable to store the servo position
Servo little_servo;  // create servo object to control a servo
int little_pos = 0;    // variable to store the servo position
Servo thumb1_servo;  // create servo object to control a servo
int thumb1_pos = 0;    // variable to store the servo position
Servo thumb2_servo;  // create servo object to control a servo
int thumb2_pos = 0;    // variable to store the servo position

float  val_index;
float  val_middle;
float  val_ring;
float  val_little;
float  val_thumb1;
float  val_thumb2;
float  val_thumb3;


//quartonian data container
float dataArray[6][4][3];
float dataArray_final[6][4][3];
float dataArray_inv[6][4][3];
float yprArray[5][3][3];


void inverse_Quaternion();
void multiplyQuaternion();
void quaternionToEulerAngles();
void print_raw_quartonian();
void print_multi_quartonian();
void print_ypr();

// Define a data structure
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

// Create a structure to hold the readings from each board
struct_message board1;
struct_message board2;
struct_message board3;
struct_message board4;
struct_message board5;
struct_message board6;

// Create an array with all the structures
struct_message boardsStruct[6] = {board1, board2, board3, board4, board5, board6};

// callback function that will be executed when data is received
void OnDataRecv(const uint8_t * mac_addr, const uint8_t *incomingData, int len) {
  char macStr[18];
  //Serial.print("Packet received from: ");
  snprintf(macStr, sizeof(macStr), "%02x:%02x:%02x:%02x:%02x:%02x",
           mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
  //Serial.println(macStr);
  memcpy(&myData, incomingData, sizeof(myData));
  //Serial.println("");
  //Serial.printf("Board ID %u: %u bytes\n", myData.id, len);
  
  // Update the structures with the new incoming data
  //boardsStruct[myData.id].w0 = myData.w0;
  //boardsStruct[myData.id].x0 = myData.x0;
  //boardsStruct[myData.id].y0 = myData.y0;
  //boardsStruct[myData.id].z0 = myData.z0;

  dataArray[myData.id][0][0] = myData.w68;
  dataArray[myData.id][1][0] = myData.x68;
  dataArray[myData.id][2][0] = myData.y68;
  dataArray[myData.id][3][0] = myData.z68;
  dataArray[myData.id][0][2] = myData.w69;
  dataArray[myData.id][1][2] = myData.x69;
  dataArray[myData.id][2][2] = myData.y69;
  dataArray[myData.id][3][2] = myData.z69;
 }

void setup() {

  //New board (corrected) 04,02,15,13,14,12,27
  pinMode(4, OUTPUT); // Set the pin as OUTPUT
  pinMode(2, OUTPUT); // Set the pin as OUTPUT
  pinMode(15, OUTPUT); // Set the pin as OUTPUT
  pinMode(13, OUTPUT); // Set the pin as OUTPUT
  pinMode(14, OUTPUT); // Set the pin as OUTPUT
  pinMode(12, OUTPUT); // Set the pin as OUTPUT
  pinMode(27, OUTPUT); // Set the pin as OUTPUT

  // Set up Serial Monitor
  Serial.begin(115200);
  
  // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);
 
  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    //Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register callback function
  esp_now_register_recv_cb(OnDataRecv);
  

  //Servo and attach GPIO pin
  index_servo.attach(4);  // attaches the servo on pin 13 to the servo object
  middle_servo.attach(2);  // attaches the servo on pin 13 to the servo object
  ring_servo.attach(15);  // attaches the servo on pin 13 to the servo object
  little_servo.attach(13);  // attaches the servo on pin 13 to the servo object
  thumb1_servo.attach(14);  // attaches the servo on pin 13 to the servo object
  thumb2_servo.attach(12);  // attaches the servo on pin 13 to the servo object
  
  for (int j = 0; j < 5; j++) {
    for (int i = 0; i < 3; i++) {
      yprArray[j][i][0] = 0.0;
    }
  }
}
 
void loop() {
  
  inverse_Quaternion();
  multiplyQuaternion();
  //print_ypr();
  //print_raw_quartonian();  
  generateSecond(0.5); 
  print_multi_quartonian();
  delay(16);
}

void inverse_Quaternion() {
  for (int j = 0; j < 6; j++) {
    for (int k = 0; k < 3; k++) {
      dataArray_inv[j][0][k] = dataArray[j][0][k];
      dataArray_inv[j][1][k] = -dataArray[j][1][k];
      dataArray_inv[j][2][k] = -dataArray[j][2][k];
      dataArray_inv[j][3][k] = -dataArray[j][3][k];
      }
    }
  }

void multiplyQuaternion() {
  for (int j = 0; j < 6; j++) {
    for (int k = 0; k < 3; k++) {
      float w0 = dataArray[5][0][0];
      float x0 = dataArray[5][1][0];
      float y0 = dataArray[5][2][0];
      float z0 = dataArray[5][3][0];
      
      float w1 = dataArray_inv[j][0][k];
      float x1 = dataArray_inv[j][1][k];
      float y1 = dataArray_inv[j][2][k];
      float z1 = dataArray_inv[j][3][k];
      
      dataArray_final[j][0][k] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
      dataArray_final[j][1][k] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
      dataArray_final[j][2][k] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
      dataArray_final[j][3][k] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
      }
    }
  }


// This do later...................
void secondQuaternion() {
  for (int j = 0; j < 6; j++) {
    for (int k = 0; k < 3; k++) {
      float w0 = dataArray[5][0][0];
      float x0 = dataArray[5][1][0];
      float y0 = dataArray[5][2][0];
      float z0 = dataArray[5][3][0];
      
      float w1 = dataArray_inv[j][0][k];
      float x1 = dataArray_inv[j][1][k];
      float y1 = dataArray_inv[j][2][k];
      float z1 = dataArray_inv[j][3][k];
      
      dataArray_final[j][0][k] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
      dataArray_final[j][1][k] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
      dataArray_final[j][2][k] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
      dataArray_final[j][3][k] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
      }
    }
  }
/*
void print_raw_quartonian() {
  Serial.print("original quartonian : ");  
  for (int j = 0; j < 6; j++) {
    for (int i = 0; i < 4; i++) {
    Serial.print(dataArray[j][i]);
    Serial.print(", ");
    }
   Serial.print("//"); 
  }
  Serial.println(' ');
}
*/

void print_multi_quartonian() {
  Serial.println("multi quartonian result: ");
  for (int j = 0; j < 6; j++) {
    for (int k = 0; k < 3; k++) { 
      for (int i = 0; i < 4; i++) {
        //Serial.print(j);Serial.print(i);Serial.print(k);Serial.print(": ");
        Serial.print(dataArray_final[j][i][k]);
        Serial.print(", ");
      }  
    Serial.print("//  ");
    }
  Serial.println(" ");  
  }
Serial.println(" ");
}


void generateSecond(float t) {
  for (int j = 0; j < 5; j++) {
    dataArray_final[j][0][1] = cos(acos(dataArray_final[j][0][0])*t);
    dataArray_final[j][1][1] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][1][0];
    dataArray_final[j][2][1] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][2][0];
    dataArray_final[j][3][1] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][3][0];
  }
}

