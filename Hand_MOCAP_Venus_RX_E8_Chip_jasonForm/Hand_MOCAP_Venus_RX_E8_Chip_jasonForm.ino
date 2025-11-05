// Include Libraries
#include <esp_now.h>
#include <WiFi.h>

//#include <Arduino.h>
//#include <math.h>


//quartonian data container
float dataArray[6][3][4];
float dataArray_final[6][3][4];
float dataArray_inv[6][3][4];
float yprArray[5][3][3];


void inverse_Quaternion();
void multiplyQuaternion();
void quaternionToEulerAngles();
void print_raw_quartonian();
void print_multi_quartonian();
void print_ypr();
void print_json();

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
  //boardsStruct[myData.id-1].w0 = myData.w0;
  //boardsStruct[myData.id-1].x0 = myData.x0;
  //boardsStruct[myData.id-1].y0 = myData.y0;
  //boardsStruct[myData.id-1].z0 = myData.z0;

  dataArray[myData.id-1][0][0] = myData.w68;
  dataArray[myData.id-1][0][1] = myData.x68;
  dataArray[myData.id-1][0][2] = myData.y68;
  dataArray[myData.id-1][0][3] = myData.z68;
  dataArray[myData.id-1][2][0] = myData.w69;
  dataArray[myData.id-1][2][1] = myData.x69;
  dataArray[myData.id-1][2][2] = myData.y69;
  dataArray[myData.id-1][2][3] = myData.z69;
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
  
  inverse_Quaternion();
  multiplyQuaternion();
  //print_ypr();
  //print_raw_quartonian();  
  generateSecond(0.5); 
  //print_multi_quartonian();
  print_json();
  delay(16);
}

void inverse_Quaternion() {
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 3; j++) {
      dataArray_inv[i][j][0] = dataArray[i][j][0];
      dataArray_inv[i][j][1] = -dataArray[i][j][1];
      dataArray_inv[i][j][2] = -dataArray[i][j][2];
      dataArray_inv[i][j][3] = -dataArray[i][j][3];
      }
    }
  }

void multiplyQuaternion() {
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 3; j++) {
      float w0 = dataArray[5][0][0];
      float x0 = dataArray[5][0][1];
      float y0 = dataArray[5][0][2];
      float z0 = dataArray[5][0][3];
      
      float w1 = dataArray_inv[i][j][0];
      float x1 = dataArray_inv[i][j][1];
      float y1 = dataArray_inv[i][j][2];
      float z1 = dataArray_inv[i][j][3];
      
      dataArray_final[i][j][0] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
      dataArray_final[i][j][1] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
      dataArray_final[i][j][2] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
      dataArray_final[i][j][3] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
      }
    }
  }


// This do later...................
void secondQuaternion() {
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 3; j++) {
      float w0 = dataArray[5][0][0];
      float x0 = dataArray[5][0][1];
      float y0 = dataArray[5][0][2];
      float z0 = dataArray[5][0][3];
      
      float w1 = dataArray_inv[i][j][0];
      float x1 = dataArray_inv[i][j][1];
      float y1 = dataArray_inv[i][j][2];
      float z1 = dataArray_inv[i][j][3];
      
      dataArray_final[i][j][0] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
      dataArray_final[i][j][1] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
      dataArray_final[i][j][2] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
      dataArray_final[i][j][3] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
      }
    }
  }


void print_multi_quartonian() {
  Serial.println("multi quartonian result: ");
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 3; j++) { 
      for (int k = 0; k < 4; k++) {
        //Serial.print(j);Serial.print(i);Serial.print(k);Serial.print(": ");
        Serial.print(dataArray_final[i][j][k]);
        Serial.print(", ");
      }  
    Serial.print("//  ");
    }
  Serial.println(" ");  
  }
Serial.println(" ");
}


void generateSecond(float t) {
  for (int i = 0; i < 5; i++) {
    dataArray_final[i][1][0] = cos(acos(dataArray_final[i][0][0])*t);
    dataArray_final[i][1][1] = sin(acos(dataArray_final[i][0][0])*t)/(sin(acos(dataArray_final[i][0][0])))*dataArray_final[i][0][1];
    dataArray_final[i][1][2] = sin(acos(dataArray_final[i][0][0])*t)/(sin(acos(dataArray_final[i][0][0])))*dataArray_final[i][0][2];
    dataArray_final[i][1][3] = sin(acos(dataArray_final[i][0][0])*t)/(sin(acos(dataArray_final[i][0][0])))*dataArray_final[i][0][3];
  }
}

void print_json() {
  
  // q0
  Serial.print("{\"key\": \"/joint/");Serial.print("0");Serial.print("\"");Serial.print(", \"value\": ["); 
  Serial.print(dataArray_final[5][0][0]);Serial.print(", ");
  Serial.print(dataArray_final[5][0][1]);Serial.print(", ");
  Serial.print(dataArray_final[5][0][2]);Serial.print(", ");
  Serial.print(dataArray_final[5][0][3]);
  Serial.print("]}\n");

  // q1~q15
  for (int i = 0; i < 5; i++) {     // for fingers
    for (int j = 0; j < 3; j++) {     // for joints in the fingers
      Serial.print("{\"key\": \"/joint/");Serial.print((j+1)+(3*i));Serial.print("\"");Serial.print(", \"value\": ["); 
      Serial.print(dataArray_final[i][2-j][0]);Serial.print(", ");
      Serial.print(dataArray_final[i][2-j][1]);Serial.print(", ");
      Serial.print(dataArray_final[i][2-j][2]);Serial.print(", ");
      Serial.print(dataArray_final[i][2-j][3]);
      Serial.print("]}\n");
    }
  }
  // q16
  Serial.print("{\"key\": \"/joint/");Serial.print("16");Serial.print("\"");Serial.print(", \"value\": ["); 
  Serial.print(dataArray_final[5][2][0]);Serial.print(", ");
  Serial.print(dataArray_final[5][2][1]);Serial.print(", ");
  Serial.print(dataArray_final[5][2][2]);Serial.print(", ");
  Serial.print(dataArray_final[5][2][3]);
  Serial.print("]}\n");
}