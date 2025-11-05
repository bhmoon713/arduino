/*
Blender project, reading 6 channel both 0x68 and 0x69.
*/

// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <ESP32Servo.h>
#include <OneButton.h>
//#include <Arduino.h>
//#include <math.h>

#define buttonPin 32  
#define LED_PW 33
#define LED_CAL 3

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
float  angle_thumb1;
float  angle_thumb2;
float  angle_index;
float  angle_middle;
float  angle_ring;
float angle_little; 


//quartonian data container, finger ID, quat, phalanges
float dataArray[6][4][3];
float dataArray_final[6][4][3];
float dataArray_final_reset[6][4][3];
float dataArray_inv[6][4][3];
float reset_point[6][4][3];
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
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(LED_CAL, OUTPUT);
  pinMode(LED_PW, OUTPUT); // Set the pin as OUTPUT

  digitalWrite(LED_PW, HIGH);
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
  
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 3; j++) {
      yprArray[j][i][0] = 0.0;
    }
  }
}
float correction_thumb1 = 0;
float correction_thumb2 = 0;
float correction_index = 0;
float correction_middle = 0;
float correction_ring = 0;
float correctin_little = 0;

void loop() {
  
  inverse_Quaternion();  
  multiplyQuaternion();  //calculate relative rotation of each finger from hand
  quaternionToEulerAngles(); //covert quat to angle (radian)


  // covert negative value to positive value for servo
  for (int i = 0; i < 5; i++) {
    if (-3.14 < yprArray[i][0][0] && yprArray[i][0][0] < -0.50) {
      yprArray[i][0][0] = 6.28 + yprArray[i][0][0];
      }
    }

  //covert radian angle to degree with conversion factor
  float t = 0.666;    // conversion factor 
  val_index = (yprArray[0][0][0] * 180.0 / 3.141592 - correction_index) * t;
  val_middle = (yprArray[1][0][0]* 180.0 / 3.141592 - correction_middle)* t;
  val_ring = (yprArray[2][0][0] * 180.0 / 3.141592 - correction_ring)* t;
  val_little = (yprArray[3][0][0] * 180.0 / 3.141592 - correctin_little)* t;

  // Data mapping
  angle_thumb1 = yprArray[4][0][0] * 180.0 / 3.141592 - correction_thumb1;  // 0 at reset
  val_thumb1 = map(angle_thumb1,0,25,0,50); // 15~40 thumb1
  if (val_thumb1 <= 0)
    val_thumb1 = 0; // 
  else if (val_thumb1 >= 50)
    val_thumb1 = 50; // 

  angle_thumb2 = yprArray[4][2][0] * 180.0 / 3.141592 - correction_thumb2;  // 0 at reset
  val_thumb2 = map(angle_thumb2,-65,45,0,170); // 20~145 thumb2
  if (val_thumb1 >= 15) {
    if (val_thumb2 <= int(114.54 - val_thumb1 * 1.63)) {
      val_thumb2 = int(114.54 - val_thumb1 * 1.63);
      }
  } else if (val_thumb1 < 15) {
      if (val_thumb2 <= 90) {
          val_thumb2 = 90;
      }
  }

  //print_ypr();
  //print_raw_quartonian();   
  //print_multi_quartonian();
  print_servo_val();
  move_finger();
  delay(16);  // for debug only!
  if (digitalRead(buttonPin) == LOW) {
    delay(200);
    //read current value and update to correction value. 
    angle_thumb1 = yprArray[4][0][0] * 180.0 / 3.141592;
    angle_thumb2 = yprArray[4][2][0] * 180.0 / 3.141592;
    angle_index = yprArray[0][0][0] * 180.0 / 3.141592;
    angle_middle = yprArray[1][0][0]* 180.0 / 3.141592;
    angle_ring = yprArray[2][0][0] * 180.0 / 3.141592;
    angle_little = yprArray[3][0][0] * 180.0 / 3.141592;    
    correction_thumb1 = angle_thumb1;
    correction_thumb2 = angle_thumb2;
    correction_index = angle_index;
    correction_middle = angle_middle;
    correction_ring = angle_ring;
    correctin_little = angle_little;
  }
// reset_robot();
}

void move_finger() {
  
  index_pos = (val_index);
  index_servo.write(index_pos);             // tell servo to go to position in variable 'pos'
  
  middle_pos = (val_middle);
  middle_servo.write(middle_pos);            // tell servo to go to position in variable 'pos'

  ring_pos = (val_ring);
  ring_servo.write(ring_pos);              // tell servo to go to position in variable 'pos'

  little_pos = (val_little);
  little_servo.write(little_pos);            // tell servo to go to position in variable 'pos'
    
  thumb1_pos = (val_thumb1);
  thumb1_servo.write(thumb1_pos);            // tell servo to go to position in variable 'pos'

  thumb2_pos = (val_thumb2);
  thumb2_servo.write(thumb2_pos);            // tell servo to go to position in variable 'pos'
  }


void inverse_Quaternion() {
  for (int i = 0; i < 6; i++) {
      dataArray_inv[i][0][0] = dataArray[i][0][0];
      dataArray_inv[i][1][0] = -dataArray[i][1][0];
      dataArray_inv[i][2][0] = -dataArray[i][2][0];
      dataArray_inv[i][3][0] = -dataArray[i][3][0];
    }
  }
void multiplyQuaternion_to_reset() {
  for (int i = 0; i < 6; i++) {
    float w0 = reset_point[i][0][0];
    float x0 = reset_point[i][1][0];
    float y0 = reset_point[i][2][0];
    float z0 = reset_point[i][3][0];
    
    float w1 = dataArray_inv[i][0][0];
    float x1 = dataArray_inv[i][1][0];
    float y1 = dataArray_inv[i][2][0];
    float z1 = dataArray_inv[i][3][0];
    
    dataArray_final[i][0][0] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
    dataArray_final[i][1][0] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
    dataArray_final[i][2][0] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
    dataArray_final[i][3][0] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
    }
  }    
void multiplyQuaternion() {
  for (int i = 0; i < 6; i++) {

    float w0 = dataArray[5][0][0];
    float x0 = dataArray[5][1][0];
    float y0 = dataArray[5][2][0];
    float z0 = dataArray[5][3][0];
    
    float w1 = dataArray_inv[i][0][0];
    float x1 = dataArray_inv[i][1][0];
    float y1 = dataArray_inv[i][2][0];
    float z1 = dataArray_inv[i][3][0];
    
    dataArray_final[i][0][0] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
    dataArray_final[i][1][0] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
    dataArray_final[i][2][0] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
    dataArray_final[i][3][0] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
    }
  }

/*
void print_raw_quartonian() {
  Serial.print("original quartonian : ");  
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 4; j++) {
    Serial.print(dataArray[i][j]);
    Serial.print(", ");
    }
   Serial.print("//"); 
  }
  Serial.println(' ');
}
*/

void print_multi_quartonian() {
  Serial.println("multi quartonian result: ");
  for (int i = 0; i < 6; i++) {
    Serial.print("CH");Serial.print(i);Serial.print(": ");
    for (int j = 0; j < 4; j++) { 
        Serial.print(dataArray_final[i][j][0]);
        Serial.print(", ");
    }
  Serial.println(" ");  
  }
  Serial.println(" ");
}

void quaternionToEulerAngles( ) {
    // Calculate the pitch (x-axis rotation)

  for (int i = 0; i < 5; i++) {
    float qw = dataArray_final[i][0][0];
    float qx = dataArray_final[i][1][0];
    float qy = dataArray_final[i][2][0];
    float qz = dataArray_final[i][3][0];  

    float sinr_cosp = 2.0f * (qw * qx + qy * qz);
    float cosr_cosp = 1.0f - 2.0f * (qx * qx + qy * qy);
    yprArray[i][0][0] = atan2(sinr_cosp, cosr_cosp);


    // Calculate the roll (y-axis rotation)
    float sinp = 2.0f * (qw * qy - qz * qx);
    if (fabs(sinp) >= 1)
        yprArray[i][1][0] = copysign(M_PI / 2, sinp); // Use 90 degrees if out of range
    else
        yprArray[i][1][0] = asin(sinp);

    // Calculate the yaw (z-axis rotation)
    float siny_cosp = 2.0f * (qw * qz + qx * qy);
    float cosy_cosp = 1.0f - 2.0f * (qy * qy + qz * qz);
    yprArray[i][2][0] = atan2(siny_cosp, cosy_cosp);
  }
}

void print_ypr() {
    // Print the Euler angles
    for (int i = 0; i < 5; i++) {
      Serial.print(i);Serial.print("  Pitch: "); 
      Serial.print(yprArray[i][0][0] * 180.0 / 3.141592); // Convert radians to degrees
      Serial.print(" degrees, Roll: ");
      Serial.print(yprArray[i][1][0] * 180.0 / 3.141592); // Convert radians to degrees
      Serial.print(" degrees, Yaw: ");
      Serial.print(yprArray[i][2][0] * 180.0 / 3.141592); // Convert radians to degrees
      Serial.println(" degrees");
  }
}

void reset_robot() {
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 3; j++) {
      reset_point[i][j][0] = dataArray_final[i][j][0];
      }
    }
  }


void print_servo_val() {
  Serial.print("Index:");Serial.print(val_index);Serial.print(", ");
  Serial.print("Middle:");Serial.print(val_middle);Serial.print(", ");
  Serial.print("Ring:");Serial.print(val_ring);Serial.print(", ");
  Serial.print("Little:");Serial.print(val_little);Serial.print(", ");
  Serial.print("Thumb1:");Serial.print(val_thumb1);Serial.print(", "); 
  Serial.print("Thumb2:");Serial.print(val_thumb2);Serial.println(" "); 
  //Serial.print("Angle_Thumb1:");Serial.print(angle_thumb1);Serial.print(", "); 
  //Serial.print("Angle_Thumb2:");Serial.print(angle_thumb2);Serial.print(", ");
  //Serial.print("Thumb3:");Serial.print(val_thumb3);Serial.print(",");
  //Serial.print("Correction1:");Serial.print(correction_thumb1);Serial.print(", "); 
  //Serial.print("Correction2:");Serial.print(correction_thumb2);Serial.println("/"); 

}

