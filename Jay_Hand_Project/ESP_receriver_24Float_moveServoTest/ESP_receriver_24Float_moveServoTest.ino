// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include <ESP32Servo.h>

// Constants
const int servoPin = 2;      // Servo control pin
// Variables
float sensorValue = 0;        // Value read from the potentiometer
int servoAngle = 0;          // Angle of the servo motor
long loop_timer;

Servo servo;                 // Create a servo object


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
  float CH5_68P;
  float CH5_68R;
  float CH5_69P;
  float CH5_69R;
} struct_message;

// Create a structured object
struct_message myData;


// Callback function executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  /*Serial.print("||CH0 0x68 Pitch : ");
  Serial.print(myData.CH0_68P);
  Serial.print(",");
  //Serial.print("CH0 0x68 Roll : ");
  Serial.print(myData.CH0_68R);
  Serial.print(",");
  //Serial.print("||CH0 0x69 Pitch : ");
  Serial.print(myData.CH0_69P);
  Serial.print(",");
  //Serial.print("CH0 0x69 Roll : ");
  Serial.print(myData.CH0_69R);
  Serial.print(",");
  
  
  //Serial.print("||CH1 0x68 Pitch : ");
  Serial.print(myData.CH1_68P);
  Serial.print(",");
  //Serial.print("CH1 0x68 Roll: ");
  Serial.print(myData.CH1_68R);
  Serial.print(",");
  //Serial.print("||CH1 0x69 Pitch : ");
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
  //Serial.print("||CH2 0x69 Pitch: ");
  Serial.print(myData.CH2_69P);
  Serial.print(",");
  //Serial.print("CH2 0x69 Roll: ");
  Serial.print(myData.CH2_69R);
  Serial.print(",");

   
  //Serial.print("||CH3 0x68 Pitch: "); 
  Serial.print(myData.CH3_68P);
  Serial.print(",");
  //Serial.print("CH3 0x68 Roll: ");
  Serial.print(myData.CH3_68R);
  Serial.print(",");
  //Serial.print("||CH3 0x69 Pitch: "); 
  Serial.print(myData.CH3_69P);
  Serial.print(",");
  //Serial.print("CH3 0x69 Roll: ");
  Serial.print(myData.CH3_69R);
  Serial.print(",");
  

  //Serial.print("||CH4 0x68 Pitch : ");
  Serial.print(myData.CH4_68P);
  Serial.print(",");
  //Serial.print("CH4 0x68 Roll: ");
  Serial.print(myData.CH4_68R);
  Serial.print(",");
  //Serial.print("||CH4 0x69 Pitch : ");
  Serial.print(myData.CH4_69P);
  Serial.print(",");
  //Serial.print("CH4 0x69 Roll: ");
  Serial.print(myData.CH4_69R);
  Serial.print(",");

  //Serial.print("||CH5 0x68 Pitch : ");
  Serial.print(myData.CH5_68P);
  Serial.print(",");
  //Serial.print("CH5 0x68 Roll: ");
  Serial.print(myData.CH5_68R);
  Serial.print(",");
  //Serial.print("||CH5 0x69 Pitch : ");
  Serial.print(myData.CH5_69P);
  Serial.print(",");
  //Serial.print("CH5 0x69 Roll: ");
  Serial.println(myData.CH5_69R);
  */


}

void setup() {
  // Set up Serial Monitor
  Serial.begin(115200);
  
  // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  servo.attach(servoPin);    // Attaches the servo on pin 9 to the servo object

  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  
  // Register callback function
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {

  //move servo
  sensorValue = myData.CH0_68P;   // Read the value from the potentiometer
  servoAngle = map(sensorValue, -180, 180, 180,-180);   // Map the potentiometer value to servo angle range
  Serial.print("sensorValue:");
  Serial.print(sensorValue);
  Serial.print("//");
  Serial.print("servoAngle");
  Serial.println(servoAngle);

  //servo.write(servoAngle);   // Set the servo motor to the desired angle

    for (uint8_t j=0; j<180; j++) {
      servo.write(j); 
      Serial.println(j);
      delay(50);
      }
  //while(micros() - loop_timer < 4000);                                 //Wait until the loop_timer reaches 4000us (250Hz) before starting the next loop
  //loop_timer = micros();                                               //Reset the loop timer
  delay(1000);
  servo.write(0);
  delay(1000);
}
