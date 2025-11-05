/*
Jay Moon Hand motion project!
GPIO out
19
05  18
16  17
    04
*/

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


// Define a data structure
typedef struct struct_message {
  float CH0_68P;            //P stands for Pitch
  float CH0_68R;            //R stands for Roll
  float CH0_68Z_acc; 
  float CH1_68P;
  float CH1_68R;
  float CH1_68Z_acc;
  float CH2_68P;
  float CH2_68R;
  float CH2_68Z_acc;
  float CH3_68P;
  float CH3_68R;
  float CH3_68Z_acc;
  float CH4_68P;
  float CH4_68R;
  float CH4_68Z_acc;
  float CH5_68P;
  float CH5_68R;
  float CH5_68Z_acc;
} struct_message;

// Create a structured object
struct_message myData;


// Callback function executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  //Serial.print("||CH0 0x68 Pitch : ");
  Serial.print(myData.CH0_68P);
  Serial.print(",");
  //Serial.print("CH0 0x68 Roll : ");
  //Serial.print(myData.CH0_68R);
  //Serial.print(",");
  
  //Serial.print("||CH1 0x68 Pitch : ");
  Serial.print(myData.CH1_68P);
  Serial.print(",");
  //Serial.print("CH1 0x68 Roll: ");
  //Serial.print(myData.CH1_68R);
  //Serial.print(",");

  //Serial.print("||CH2 0x68 Pitch: ");
  Serial.print(myData.CH2_68P);
  Serial.print(",");
  //Serial.print("CH2 0x68 Roll: ");
  //Serial.print(myData.CH2_68R);
  //Serial.print(",");
  
  //Serial.print("||CH3 0x68 Pitch: "); 
  Serial.print(myData.CH3_68P);
  Serial.print(",");
  //Serial.print("CH3 0x68 Roll: ");
  //Serial.print(myData.CH3_68R);
  //Serial.print(",");

  //Serial.print("||CH4 0x68 Pitch : ");
  Serial.print(myData.CH4_68P);
  Serial.print(",");
  //Serial.print("CH4 0x68 Roll: ");
  //Serial.print(myData.CH4_68R);
  //Serial.print(",");

  //Serial.print("||CH5 0x68 Pitch : ");
  Serial.println(-myData.CH5_68R);             //Swich between P and R for on board sensor
  //Serial.print(",");
  //Serial.print("CH5 0x68 Roll: ");
  //Serial.println(myData.CH5_68P);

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

  //Servo and attach GPIO pin
  index_servo.attach(19);  // attaches the servo on pin 13 to the servo object
  middle_servo.attach(5);  // attaches the servo on pin 13 to the servo object
  ring_servo.attach(16);  // attaches the servo on pin 13 to the servo object
  little_servo.attach(18);  // attaches the servo on pin 13 to the servo object
  thumb1_servo.attach(17);  // attaches the servo on pin 13 to the servo object
  thumb2_servo.attach(4);  // attaches the servo on pin 13 to the servo object
}
 
void loop() {
  index_pos = (myData.CH0_68P)*2;
  index_servo.write(index_pos);             // tell servo to go to position in variable 'pos'
  
  middle_pos = (myData.CH0_68P)*2;
  middle_servo.write(middle_pos);            // tell servo to go to position in variable 'pos'
  
  ring_pos = (myData.CH0_68P)*2;
  ring_servo.write(ring_pos);              // tell servo to go to position in variable 'pos'
   
  little_pos = (myData.CH0_68P)*2;
  little_servo.write(little_pos);            // tell servo to go to position in variable 'pos'
    
  thumb1_pos = (myData.CH0_68P)*2;
  thumb1_servo.write(thumb1_pos);            // tell servo to go to position in variable 'pos'
  
  thumb2_pos = (myData.CH0_68P)*2;
  thumb2_servo.write(thumb2_pos);            // tell servo to go to position in variable 'pos'

delay(25);
}
