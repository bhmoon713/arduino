/*
Blender project, reading 6 channel both 0x68 and 0x69.
*/

float data = 0 ;
// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <Servo.h>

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
float  dataArray[4];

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
  boardsStruct[myData.id-1].w0 = myData.w0;
  boardsStruct[myData.id-1].x0 = myData.x0;
  boardsStruct[myData.id-1].y0 = myData.y0;
  boardsStruct[myData.id-1].z0 = myData.z0;

/*
  Serial.printf("w0 value: %.3f \n", boardsStruct[myData.id-1].w0);
  Serial.printf("x0 value: %.3f \n", boardsStruct[myData.id-1].x0);
  Serial.printf("y0 value: %.3f \n", boardsStruct[myData.id-1].y0);
  Serial.printf("z0 value: %.3f \n", boardsStruct[myData.id-1].z0);
  Serial.printf("w1 value: %.3f \n", boardsStruct[myData.id-1].w1);
  Serial.printf("x1 value: %.3f \n", boardsStruct[myData.id-1].x1);
  Serial.printf("y1 value: %.3f \n", boardsStruct[myData.id-1].y1);
  Serial.printf("z1 value: %.3f \n", boardsStruct[myData.id-1].z1);

  Serial.println();
*/
  Serial.print("{\"key\": \"/joint/");Serial.print((myData.id)*2);Serial.print("\"");Serial.print(", \"value\": ["); 
  Serial.print(boardsStruct[myData.id-1].w0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].x0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].y0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].z0);
  Serial.print("]}\n");

/*
  float dataArray[4] = {boardsStruct[myData.id-1].w0, boardsStruct[myData.id-1].x0, boardsStruct[myData.id-1].y0, boardsStruct[myData.id-1].z0};

  for (int i = 0; i < 4; i++) {
  Serial.print(dataArray[i]);
  Serial.print(", ");
  }
  Serial.println(); // Print a newline to separate the output
*/
}

void setup() {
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
  index_servo.attach(8);  // attaches the servo on pin 13 to the servo object
  middle_servo.attach(7);  // attaches the servo on pin 13 to the servo object
  ring_servo.attach(6);  // attaches the servo on pin 13 to the servo object
  little_servo.attach(11);  // attaches the servo on pin 13 to the servo object
  thumb1_servo.attach(10);  // attaches the servo on pin 13 to the servo object
  thumb2_servo.attach(9);  // attaches the servo on pin 13 to the servo object

}
 
void loop() {
  
  // Move servo position
  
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

delay(17);
}

/*
void multiplyQuaternion(float daughter[4], float parent[4]) {
    float w0 = parent[0];
    float x0 = parent[1];
    float y0 = parent[2];
    float z0 = parent[3];

    float w1 = daughter[0];
    float x1 = daughter[1];
    float y1 = daughter[2];
    float z1 = daughter[3];
    
    float w2 = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
    float x2 = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
    float y2 = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
    float z2 = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
    
    float result[4] = {w2, x2, y2, z2};
    
    // You can print the result if needed
    Serial.print("Result: ");
    Serial.print(result[0]);
    Serial.print(", ");
    Serial.print(result[1]);
    Serial.print(", ");
    Serial.print(result[2]);
    Serial.print(", ");
    Serial.println(result[3]);
}
*/

