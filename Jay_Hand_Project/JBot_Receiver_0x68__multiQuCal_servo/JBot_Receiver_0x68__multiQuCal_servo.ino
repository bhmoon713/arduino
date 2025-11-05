/*
Blender project, reading 6 channel both 0x68 and 0x69.
*/

// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <Servo.h>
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
int f = 0;

//quartonian data container
float dataArray[6][4];
float dataArray_final[6][4];
float dataArray_inv[6][4];

float data = 0 ;

// Define a data structure
typedef struct struct_message {
  int id;
  float w0;
  float x0;
  float y0;
  float z0;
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
  boardsStruct[myData.id].w0 = myData.w0;
  boardsStruct[myData.id].x0 = myData.x0;
  boardsStruct[myData.id].y0 = myData.y0;
  boardsStruct[myData.id].z0 = myData.z0;

  dataArray[myData.id][0] = boardsStruct[myData.id].w0;
  dataArray[myData.id][1] = boardsStruct[myData.id].x0;
  dataArray[myData.id][2] = boardsStruct[myData.id].y0;
  dataArray[myData.id][3] = boardsStruct[myData.id].z0;
 }

void setup() {

 /*
  pinMode(19, OUTPUT); // Set the pin as OUTPUT
  pinMode(5, OUTPUT); // Set the pin as OUTPUT
  pinMode(16, OUTPUT); // Set the pin as OUTPUT
  pinMode(18, OUTPUT); // Set the pin as OUTPUT
  pinMode(17, OUTPUT); // Set the pin as OUTPUT
  pinMode(4, OUTPUT); // Set the pin as OUTPUT
  */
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

}
 
void loop() {
  
  inverse_Quaternion();
  multiplyQuaternion();
  //toEulerAngles();

  val_index = (dataArray_final[0][1])*(dataArray_final[0][1])*180;
  val_middle = (dataArray_final[1][1])*(dataArray_final[1][1])*180;
  val_ring = (dataArray_final[2][1])*(dataArray_final[2][1])*180;
  val_little = (dataArray_final[3][1])*(dataArray_final[3][1])*180;
  val_thumb1 = (dataArray_final[4][1])*(dataArray_final[4][1])*180;
  val_thumb2 = ((dataArray_final[4][3])*(dataArray_final[4][3])*180)/1.5;

  //print_raw_quartonian();   
  //print_multi_quartonian();
 
  Serial.print(val_index);Serial.print(",");
  Serial.print(val_middle);Serial.print(",");
  Serial.print(val_ring);Serial.print(",");
  Serial.print(val_little);Serial.print(",");
  Serial.print(val_thumb1);Serial.print(","); 
  Serial.print(val_thumb2);Serial.println("//");

  move_finger();

  delay(16);  // for debug only!

}

void move_finger() {
  
  index_pos = int(val_index);
  index_servo.write(index_pos);             // tell servo to go to position in variable 'pos'
  
  middle_pos = int(val_middle);
  middle_servo.write(middle_pos);            // tell servo to go to position in variable 'pos'

  ring_pos = int(val_ring);
  ring_servo.write(ring_pos);              // tell servo to go to position in variable 'pos'

  little_pos = int(val_little);
  little_servo.write(little_pos);            // tell servo to go to position in variable 'pos'
    
  thumb1_pos = int(val_thumb1);
  thumb1_servo.write(thumb1_pos);            // tell servo to go to position in variable 'pos'

  thumb2_pos = int(val_thumb2);
  thumb2_servo.write(thumb2_pos);            // tell servo to go to position in variable 'pos'
  }


void inverse_Quaternion() {
  for (int j = 0; j < 6; j++) {
    dataArray_inv[j][0] = dataArray[j][0];
    dataArray_inv[j][1] = -dataArray[j][1];
    dataArray_inv[j][2] = -dataArray[j][2];
    dataArray_inv[j][3] = -dataArray[j][3];
    }
  }

void multiplyQuaternion() {
  for (int j = 0; j < 6; j++) {
    float w0 = dataArray[5][0];
    float x0 = dataArray[5][1];
    float y0 = dataArray[5][2];
    float z0 = dataArray[5][3];
    
    float w1 = dataArray_inv[j][0];
    float x1 = dataArray_inv[j][1];
    float y1 = dataArray_inv[j][2];
    float z1 = dataArray_inv[j][3];
    
    dataArray_final[j][0] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
    dataArray_final[j][1] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
    dataArray_final[j][2] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
    dataArray_final[j][3] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
    }
}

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

void print_multi_quartonian() {
  Serial.print("multi quartonian result: ");
  for (int j = 0; j < 6; j++) {
    for (int i = 0; i < 4; i++) {
    Serial.print(dataArray_final[j][i]);
    Serial.print(", ");
    }
  Serial.print("//"); 
  }
  
  Serial.println(" ");

}


/*
void toEulerAngles() {
  // Iterate through each row of the dataArray
  for (int i = 0; i < 6; i++) {
    // Extract quaternion from dataArray
    float qw = dataArray[i][0];
    float qx = dataArray[i][1];
    float qy = dataArray[i][2];
    float qz = dataArray[i][3];

    // Calculate yaw (heading) angle
    float yaw = atan2(2.0 * (qw * qz + qx * qy), 1.0 - 2.0 * (qy * qy + qz * qz));

    // Calculate pitch angle
    float pitch = asin(2.0 * (qw * qy - qz * qx));

    // Calculate roll angle
    float roll = atan2(2.0 * (qw * qx + qy * qz), 1.0 - 2.0 * (qx * qx + qy * qy));

    // Convert angles to degrees (optional)
    yaw = yaw * 180.0 / M_PI;
    pitch = pitch * 180.0 / M_PI;
    roll = roll * 180.0 / M_PI;


    // Convert angles to degrees (optional)
    yaw = yaw * 180.0 / M_PI;
    pitch = pitch * 180.0 / M_PI;
    roll = roll * 180.0 / M_PI;

    // Print the results
    Serial.print("Quaternion ");
    Serial.print(i);
    Serial.print(": Yaw: ");
    Serial.print(yaw);
    Serial.print(" degrees, Pitch: ");
    Serial.print(pitch);
    Serial.print(" degrees, Roll: ");
    Serial.print(roll);
    Serial.println(" degrees");
  }
}
*/


