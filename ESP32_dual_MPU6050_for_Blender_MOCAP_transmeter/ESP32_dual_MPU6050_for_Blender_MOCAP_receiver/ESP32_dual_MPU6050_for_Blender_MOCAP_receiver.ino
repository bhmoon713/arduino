/*
Jay Moon Hand motion project!
GPIO out
19
05  18
16  17
    04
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
  float a;
  float b;
  float c;
  float d;
  float e;
  float f;
  float g;
  float h;

} struct_message;

// Create a structured object
struct_message myData;


// Callback function executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));


  Serial.print("{\"key\": \"/joint/1\", \"value\": [");   // Sequence changed to fit to model
  Serial.print(myData.a);Serial.print(", ");
  Serial.print(-myData.c);Serial.print(", ");
  Serial.print(myData.b);Serial.print(", ");
  Serial.print(myData.d);
  Serial.print("]}\n");

  Serial.print("{\"key\": \"/joint/0\", \"value\": [");
  Serial.print(myData.e);Serial.print(", ");
  Serial.print(-myData.g);Serial.print(", ");
  Serial.print(myData.f);Serial.print(", ");
  Serial.print(myData.h);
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
  pos = (myData.c)*180 + 180;
myservo.write(pos);              // tell servo to go to position in variable 'pos'
// Serial.println(pos);
delay(15);                       // waits 15ms for the servo to reach the position
}
