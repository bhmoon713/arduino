/*
  ESP-NOW Demo - Receive
  esp-now-demo-rcv.ino
  Reads data from Initiator
  
  DroneBot Workshop 2022
  https://dronebotworkshop.com
*/
float data = 0 ;
// Include Libraries
#include <esp_now.h>
#include <WiFi.h>

// Define a data structure
typedef struct struct_message {
  char a[32];
  float b;
  float c;
  float d;

} struct_message;

// Create a structured object
struct_message myData;


// Callback function executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  /*Serial.print("Data received: ");
  Serial.println(len);
  Serial.print("Character Value: ");
  Serial.println(myData.a);
  Serial.print("Algle X: ");
  Serial.println(myData.b);
  Serial.print("Angle Y: ");
  Serial.println(myData.c);
  Serial.print("Angle Z: ");
  Serial.println(myData.d);
  Serial.print("Data Count: ");
  */
  Serial.print(myData.b);
  Serial.print(",");
  Serial.print(myData.c);
  Serial.print(",");
  Serial.print(myData.d);
  Serial.print(",");
  Serial.print(myData.e);
  Serial.print(",");
  Serial.print(myData.f);
  Serial.print(",");
  Serial.print(myData.g);
  Serial.print(",");
  Serial.print(myData.h);
  Serial.print(",");
  Serial.print(myData.i);
  Serial.print(",");
  Serial.println(myData.j);
  //Serial.println();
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
