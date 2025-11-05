/*
This is Blender project
*/

float data = 0 ;
// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <Servo.h>

Servo myservo;  // create servo object to control a servo
int pos = 0;    // variable to store the servo position

// Define a data structure
typedef struct struct_message {
  int id;
  float w0;
  float x0;
  float y0;
  float z0;
  float w1;
  float x1;
  float y1;
  float z1;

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
  boardsStruct[myData.id-1].w1 = myData.w1;
  boardsStruct[myData.id-1].x1 = myData.x1;
  boardsStruct[myData.id-1].y1 = myData.y1;
  boardsStruct[myData.id-1].z1 = myData.z1;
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
  //Serial.print("joint number:");Serial.print((myData.id-1)*2);Serial.print(", ");Serial.println((myData.id-1)*2+1);
  Serial.print("{\"key\": \"/joint/");Serial.print((myData.id)*2);Serial.print("\"");Serial.print(", \"value\": ["); 
  Serial.print(boardsStruct[myData.id-1].w0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].x0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].y0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].z0);
  Serial.print("]}\n");

  Serial.print("{\"key\": \"/joint/");Serial.print((myData.id)*2+1);Serial.print("\"");Serial.print(", \"value\": [");
  Serial.print(boardsStruct[myData.id-1].w1);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].x1);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].y1);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].z1);
  Serial.print("]}\n");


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

  myservo.attach(19);  // attaches the servo on pin 13 to the servo object

}
 
void loop() {
}
