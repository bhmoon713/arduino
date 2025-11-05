/*
This is Blender project
*/

// Include Libraries
#include <esp_now.h>
#include <WiFi.h>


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
  boardsStruct[myData.id-1].w68 = myData.w68;
  boardsStruct[myData.id-1].x68 = myData.x68;
  boardsStruct[myData.id-1].y68 = myData.y68;
  boardsStruct[myData.id-1].z68 = myData.z68;
  boardsStruct[myData.id-1].w69 = myData.w69;
  boardsStruct[myData.id-1].x69 = myData.x69;
  boardsStruct[myData.id-1].y69 = myData.y69;
  boardsStruct[myData.id-1].z69 = myData.z69;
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
if (myData.id = 1)
  //Serial.print("joint number:");Serial.print((myData.id-1)*2);Serial.print(", ");Serial.println((myData.id-1)*2+1);
  Serial.print("{\"key\": \"/joint/");Serial.print((myData.id-1)*2);Serial.print("\"");Serial.print(", \"value\": ["); 
  Serial.print(boardsStruct[myData.id-1].w68);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].x68);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].y68);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].z68);
  Serial.print("]}\n");

  Serial.print("{\"key\": \"/joint/");Serial.print((myData.id-1)*2+1);Serial.print("\"");Serial.print(", \"value\": [");
  Serial.print(boardsStruct[myData.id-1].w69);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].x69);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].y69);Serial.print(", ");
  Serial.print(boardsStruct[myData.id-1].z69);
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



}
 
void loop() {
}
