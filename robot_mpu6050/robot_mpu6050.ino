#include "I2Cdev.h"
#include "MPU6050_6Axis_MotionApps612.h"   // "" is user defined library.
#include <Wire.h>

// Enable 0x69 for internal MUO6050
const int ledPin_pw = 32; // Pin number for GPIO 25 on Arduino Uno
const int ledPin_op = 33; // Pin number for GPIO 25 on Arduino Uno

// Variables for test data
int int_value;
float float_value ;
float count=0 ;
bool bool_value = true;

// initialize the two MPUs with their I2C ID
MPU6050 mpu68(0x68);




void setup() {
  pinMode(ledPin_pw, OUTPUT); // Set the pin as OUTPUT
  pinMode(ledPin_op, OUTPUT); // Set the pin as OUTPUT
  digitalWrite(ledPin_pw, HIGH);
  Wire.begin();
  // it seems that we cannot use too high clock rate, due to the long I2C wire.
  // cannot flash firmware if signal integrity is too bad.
  // Wire.setClock(400000);
  Wire.setClock(100000);
  Serial.begin(115200);
  
  Serial.print("{\"key\": \"/log\", \"value\": \"Initializing device 0x68...\", \"level\": \"DEBUG\"}\n");
  mpu68.initialize();
  error_code = mpu68.dmpInitialize();
  
  // 1 = initial memory load failed
  // 2 = DMP configuration updates failed
  // (if it's going to break, usually the code will be 1)
  if (error_code == 1U) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x68 initialization failed: initial memory load failed.\", \"level\": \"ERROR\"}\n");
    while (1) {}
  }
  if (error_code == 2U) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x68 initialization failed: DMP configuration updates failed.\", \"level\": \"ERROR\"}\n");
    while (1) {}
  }
  
  
  // verify connection
  if (!mpu68.testConnection()) {
    Serial.print("{\"key\": \"/log\", \"value\": \"device 0x68 connection failed.\", \"level\": \"ERROR\"}\n"); 
  }


  // supply your own gyro offsets here, scaled for min sensitivity
  mpu68.setXGyroOffset(0);
  mpu68.setYGyroOffset(0);
  mpu68.setZGyroOffset(0);
  mpu68.setXAccelOffset(0);
  mpu68.setYAccelOffset(0);
  mpu68.setZAccelOffset(0);
  
  
  // Calibration Time: generate offsets and calibrate our MPU6050
  mpu68.CalibrateAccel(6);
  mpu68.CalibrateGyro(6);


  // calibration procedure will dump garbage on serial, we use a newline to fence it
  Serial.print("\n");

  // turn on the DMP, now that it's ready
  Serial.print("{\"key\": \"/log\", \"value\": \"Enabling DMP...\", \"level\": \"DEBUG\"}\n");
  mpu68.setDMPEnabled(true);

  Serial.print("{\"key\": \"/log\", \"value\": \"Device ready.\", \"level\": \"INFO\"}\n");
  Serial.print("CH:");Serial.print(t);Serial.println(" DMP turned on");
  }
  // Turn on LED to inform initialization done well
  digitalWrite(ledPin_op, HIGH);
}

void loop() {
  // Get the Latest packet 
  uint8_t fifo_buffer68[64]; // FIFO storage buffer

  // orientation/motion vars


  // Channel selection
  for (uint8_t t=0; t<6; t++) {
    tcaselect(t);
  if (!mpu68.dmpGetCurrentFIFOPacket(fifo_buffer68)) {
    return;
  }

  Quaternion q68;           // [w, x, y, z]         quaternion container

  
  mpu68.dmpGetQuaternion(&q68, fifo_buffer68);

  Serial.print("{\"key\": \"/joint/");Serial.print(t*2);Serial.print("\"");Serial.print(", \"value\": ["); 
  Serial.print(q68.w);Serial.print(", ");
  Serial.print(q68.x);Serial.print(", ");
  Serial.print(q68.y);Serial.print(", ");
  Serial.print(q68.z);
  Serial.print("]}\n");



// Format structured data for Wifi transmition
  myData.id = t;
  myData.w0 = q68.w;
  myData.x0 = -q68.x;
  myData.y0 = -q68.y;
  myData.z0 = q68.z;


  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));

  if (result == ESP_OK) {
    Serial.println("Sending confirmed");
  }
  else {
    Serial.println("Sending error");
    }
  }
  //delay(16);  // 60Hz
}
