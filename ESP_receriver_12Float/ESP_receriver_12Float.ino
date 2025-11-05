/*
  ESP-NOW Demo - Receive
  esp-now-demo-rcv.ino
  Reads data from Initiator
  
  DroneBot Workshop 2022
  https://dronebotworkshop.com
*/

// Include Libraries
#include <esp_now.h>
#include <WiFi.h>

// Define a data structure
typedef struct struct_message {
  float CH0_68P;
  float CH0_68R;
  float CH0_69P;
  float CH0_69R;
  
  float CH1_68P;
  float CH1_68R;
  float CH1_69P;
  float CH1_69R;
  
  float CH2_68P;
  float CH2_68R;
  float CH2_69P;
  float CH2_69R;
  
  float CH3_68P;
  float CH3_68R;
  float CH3_69P;
  float CH3_69R;
  
  float CH4_68P;
  float CH4_68R;
  float CH4_69P;
  float CH4_69R;


} struct_message;

// Create a structured object
struct_message myData;


// Callback function executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  //Serial.print("Data received: ");
  //Serial.print(len);
  //Serial.print("||CH0 0x68 Pitch : ");
  Serial.print(myData.CH0_68P);
  Serial.print(",");
  //Serial.print("CH0 0x68 Roll : ");
  Serial.print(myData.CH0_68R);
  Serial.print(",");
  //Serial.print("CH0 0x69 Pitch: ");
  Serial.print(myData.CH0_69P);
  Serial.print(",");
  //Serial.print("CH0 0x69 Roll: ");
  Serial.print(myData.CH0_69R);
  Serial.print(",");
  //Serial.print("||CH1 0x68 Pitch : ");
  Serial.print(myData.CH1_68P);
  Serial.print(",");
  //Serial.print("CH1 0x68 Roll: ");
  Serial.print(myData.CH1_68R);
  Serial.print(",");
  //Serial.print("CH1 0x69 Pitch: ");
  Serial.print(myData.CH1_69P);
  Serial.print(",");
  //Serial.print("CH1 0x69 Roll: ");
  Serial.print(myData.CH1_69R);
  Serial.print(",");
  //Serial.print("||CH2 0x68 Pitch: ");
  Serial.print(myData.CH2_68P);
  Serial.print(",");
  //Serial.print("CH2 0x68 Roll: ");
  Serial.print(myData.CH2_68R);
  Serial.print(",");
  //Serial.print("CH2 0x69 Pitch: ");
  Serial.print(myData.CH2_69P);
  Serial.print(",");
  //Serial.print("CH2 0x69 Roll: ");
  Serial.print(myData.CH2_69R);
  Serial.print(",");
  //Serial.print("||CH3 0x68 Pitch: "); 
  Serial.println(myData.CH3_68P);

}

void setup() {
  // Set up Serial Monitor
  Serial.begin(115200);
  
  // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Register callback function
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {

}
