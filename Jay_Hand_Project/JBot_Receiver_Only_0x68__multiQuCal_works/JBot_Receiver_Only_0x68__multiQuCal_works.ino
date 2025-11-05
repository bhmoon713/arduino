/*
Blender project, reading 6 channel both 0x68 and 0x69.
*/

// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <Servo.h>

float dataArray[6][4];
float dataArray_final[6][4];
float dataArray_inv[6][4];

float data = 0 ;

Servo myservo;  // create servo object to control a servo
int pos = 0;    // variable to store the servo position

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

/*
  // float dataArray[myData.id][] = {boardsStruct[myData.id].w0, boardsStruct[myData.id].x0, boardsStruct[myData.id].y0, boardsStruct[myData.id].z0};
  for (int i = 0; i < 4; i++) {
    Serial.print(dataArray[myData.id][i]);
    Serial.print(", ");
    }
  

  Serial.printf("w0 value: %.3f \n", boardsStruct[myData.id-1].w0);
  Serial.printf("x0 value: %.3f \n", boardsStruct[myData.id-1].x0);
  Serial.printf("y0 value: %.3f \n", boardsStruct[myData.id-1].y0);
  Serial.printf("z0 value: %.3f \n", boardsStruct[myData.id-1].z0);
  Serial.printf("w1 value: %.3f \n", boardsStruct[myData.id-1].w1);
  Serial.printf("x1 value: %.3f \n", boardsStruct[myData.id-1].x1);
  Serial.printf("y1 value: %.3f \n", boardsStruct[myData.id-1].y1);
  Serial.printf("z1 value: %.3f \n", boardsStruct[myData.id-1].z1);

  Serial.println();

  Serial.print("{\"key\": \"/joint/");Serial.print((myData.id)*2);Serial.print("\"");Serial.print(", \"value\": ["); 
  Serial.print(boardsStruct[myData.id].w0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id].x0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id].y0);Serial.print(", ");
  Serial.print(boardsStruct[myData.id].z0);
  Serial.print("]}\n");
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
}
 
void loop() {
  /*
  Serial.print("original quartonian : ");  
  for (int j = 0; j < 6; j++) {
    for (int i = 0; i < 4; i++) {
    Serial.print(dataArray[j][i]);
    Serial.print(", ");
    }
   Serial.print("//"); 
  }
  Serial.println(' ');
  */
  inverse_Quaternion();
  multiplyQuaternion();
  
  //delay(1000);  // for debug only!
}

void inverse_Quaternion() {
  for (int j = 0; j < 5; j++) {
    dataArray_inv[j][0] = dataArray[j][0];
    dataArray_inv[j][1] = -dataArray[j][1];
    dataArray_inv[j][2] = -dataArray[j][2];
    dataArray_inv[j][3] = -dataArray[j][3];
    }
  }

void multiplyQuaternion() {
    float w0 = dataArray[5][0];
    float x0 = dataArray[5][1];
    float y0 = dataArray[5][2];
    float z0 = dataArray[5][3];
    
    for (int j = 0; j < 5; j++) {
      float w1 = dataArray_inv[j][0];
      float x1 = dataArray_inv[j][1];
      float y1 = dataArray_inv[j][2];
      float z1 = dataArray_inv[j][3];
      
      dataArray_final[j][0] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
      dataArray_final[j][1] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
      dataArray_final[j][2] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
      dataArray_final[j][3] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
    }
  Serial.print("multi quartonian result: ");
  for (int j = 0; j < 6; j++) {
    for (int i = 0; i < 4; i++) {
    Serial.print(dataArray_final[j][i]);
    Serial.print(", ");
    }
  Serial.print("//"); 
  }
  Serial.println("");
}




