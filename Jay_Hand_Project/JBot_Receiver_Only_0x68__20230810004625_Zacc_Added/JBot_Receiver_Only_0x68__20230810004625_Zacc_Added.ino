/*
Jay Moon Hand motion project!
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

float  val_index;
float  val_middle;
float  val_ring;
float  val_little;
float  val_thumb1;
float  val_thumb2;


// Define a data structure
typedef struct struct_message {
  float CH0_68P;
  float CH0_68R;
  float CH0_68_dirZ;
  float CH1_68P;
  float CH1_68R;
  float CH1_68_dirZ;
  float CH2_68P;
  float CH2_68R;
  float CH2_68_dirZ;
  float CH3_68P;
  float CH3_68R;
  float CH3_68_dirZ;
  float CH4_68P;
  float CH4_68R;
  float CH4_68_dirZ;
  float CH5_68P;
  float CH5_68R;
  float CH5_68_dirZ;
} struct_message;

// Create a structured object
struct_message myData;


// Callback function executed when data is received
void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  
  if (myData.CH0_68_dirZ < 0 && myData.CH0_68P > 0) {
      myData.CH0_68P = 180 - myData.CH0_68P;
  } else if (myData.CH0_68_dirZ < 0 && myData.CH0_68P < 0) {
      myData.CH0_68P = -180 - myData.CH0_68P;
  } else {
      // This block can be removed as it does not have any effect
  }


  if (myData.CH1_68_dirZ < 0 && myData.CH1_68P > 0) {
      myData.CH1_68P = 180 - myData.CH1_68P;
  } else if (myData.CH1_68_dirZ < 0 && myData.CH1_68P < 0) {
      myData.CH1_68P = -180 - myData.CH1_68P;
  } else {
      // This block can be removed as it does not have any effect
  }


  if (myData.CH2_68_dirZ < 0 && myData.CH2_68P > 0) {
      myData.CH2_68P = 180 - myData.CH2_68P;
  } else if (myData.CH2_68_dirZ < 0 && myData.CH2_68P < 0) {
      myData.CH2_68P = -180 - myData.CH2_68P;
  } else {
      // This block can be removed as it does not have any effect
  }

    if (myData.CH3_68_dirZ < 0 && myData.CH3_68P > 0) {
      myData.CH3_68P = 180 - myData.CH3_68P;
  } else if (myData.CH3_68_dirZ < 0 && myData.CH3_68P < 0) {
      myData.CH3_68P = -180 - myData.CH3_68P;
  } else {
      // This block can be removed as it does not have any effect
  }

    if (myData.CH4_68_dirZ < 0 && myData.CH4_68P > 0) {
      myData.CH4_68P = 180 - myData.CH4_68P;
  } else if (myData.CH4_68_dirZ < 0 && myData.CH4_68P < 0) {
      myData.CH4_68P = -180 - myData.CH4_68P;
  } else {
      // This block can be removed as it does not have any effect
  }


    if (myData.CH5_68_dirZ < 0 && myData.CH5_68R > 0) {
      myData.CH5_68P = 180 - myData.CH5_68P;
  } else if (myData.CH5_68_dirZ < 0 && myData.CH5_68R < 0) {
      myData.CH5_68R = -180 - myData.CH5_68R;
  } else {
      // This block can be removed as it does not have any effect
  }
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
  index_servo.attach(8);  // attaches the servo on pin 13 to the servo object
  middle_servo.attach(7);  // attaches the servo on pin 13 to the servo object
  ring_servo.attach(6);  // attaches the servo on pin 13 to the servo object
  little_servo.attach(11);  // attaches the servo on pin 13 to the servo object
  thumb1_servo.attach(10);  // attaches the servo on pin 13 to the servo object
  thumb2_servo.attach(9);  // attaches the servo on pin 13 to the servo object
}
 
void loop() {

  Serial.print("Sensor value: ");             //Swich between P and R for on board sensor
  //Serial.print("||CH0 0x68 Pitch : ");
  Serial.print(myData.CH0_68P);
  Serial.print(",  ");
  //Serial.print("CH0 0x68 Roll : ");
  //Serial.print(myData.CH0_68_dirZ);
  //Serial.print(":  ");
  
  //Serial.print("||CH1 0x68 Pitch : ");
  Serial.print(myData.CH1_68P);
  Serial.print(", ");
  //Serial.print("CH1 0x68 Roll: ");
  //Serial.print(myData.CH1_68_dirZ);
  //Serial.print(":  ");

  //Serial.print("||CH2 0x68 Pitch: ");
  Serial.print(myData.CH2_68P);
  Serial.print(", ");
  //Serial.print("CH2 0x68 Roll: ");
  //Serial.print(myData.CH2_68_dirZ);
  //Serial.print(":  ");
  
  //Serial.print("||CH3 0x68 Pitch: "); 
  Serial.print(myData.CH3_68P);
  Serial.print(", ");
  //Serial.print("CH3 0x68 Roll: ");
  //Serial.print(myData.CH3_68_dirZ);
  //Serial.print(":  ");

  //Serial.print("||CH4 0x68 Pitch : ");
  Serial.print(myData.CH4_68P);
  Serial.print(", ");
  //Serial.print("CH4 0x68 Roll: ");
  //Serial.print(myData.CH4_68_dirZ);
  //Serial.print(": ");

  //Serial.print("||CH5 0x68 Pitch : ");
  Serial.print(-myData.CH5_68R);             //Swich between P and R for on board sensor
  //Serial.print(",");
  //Serial.print("CH5 0x68 Roll: ");
  //Serial.println(myData.CH5_68_dirZ);
  Serial.print("///   ");

  //Calculate relative calue
  /*
  Serial.print("Relative value: ");             //Swich between P and R for on board sensor
  Serial.print(myData.CH0_68P + myData.CH5_68R);             //Swich between P and R for on board sensor
  Serial.print(", ");
  Serial.print(myData.CH1_68P + myData.CH5_68R);             //Swich between P and R for on board sensor
  Serial.print(", ");    
  Serial.print(myData.CH2_68P + myData.CH5_68R);             //Swich between P and R for on board sensor
  Serial.print(", ");    
  Serial.print(myData.CH3_68P + myData.CH5_68R);             //Swich between P and R for on board sensor
  Serial.print(", ");
  Serial.print(myData.CH4_68P + myData.CH5_68R);             //Swich between P and R for on board sensor
  Serial.print(", ");
  Serial.print(myData.CH4_68R + myData.CH5_68R);             //Swich between P and R for on board sensor
  Serial.print("///");
  */
  
  //put the cap on the negative value and decide final value
  if (myData.CH0_68P + myData.CH5_68R > 0) {
    val_index = myData.CH0_68P + myData.CH5_68R;
  }else if(myData.CH0_68P + myData.CH5_68R < 0) {
    val_index = val_index;
  };

  if (myData.CH1_68P + myData.CH5_68R > 0) {
    val_middle = myData.CH1_68P + myData.CH5_68R;
  }else if(myData.CH1_68P + myData.CH5_68R < 0) {
    val_middle = val_middle;
  };

  if (myData.CH2_68P + myData.CH5_68R > 0) {
    val_ring = myData.CH2_68P + myData.CH5_68R;
  }else if(myData.CH2_68P + myData.CH5_68R < 0) {
    val_ring = val_ring;
  };

  if (myData.CH3_68P + myData.CH5_68R > 0) {
    val_little = myData.CH3_68P + myData.CH5_68R;
  }else if(myData.CH3_68P + myData.CH5_68R < 0) {
    val_little = val_little;
  };

  if (myData.CH4_68P + myData.CH5_68R > 0) {
    val_thumb1 = myData.CH4_68P + myData.CH5_68R;
  }else if(myData.CH4_68P + myData.CH5_68R < 0) {
    val_thumb1 = val_thumb1;
  };

  if (myData.CH4_68R + myData.CH5_68R > 0) {
    val_thumb2 = myData.CH4_68P + myData.CH5_68R;
  }else if(myData.CH4_68P + myData.CH5_68R < 0) {
    val_thumb2 = val_thumb2;
  };


  Serial.print("Relative value correction: ");             //Swich between P and R for on board sensor
  //Serial.print("||CH0 0x68 Pitch : ");
  Serial.print(val_index);
  Serial.print(",  ");
  Serial.print(val_middle);
  Serial.print(",  ");
  Serial.print(val_ring);
  Serial.print(",  ");
  Serial.print(val_little);
  Serial.print(",  ");
  Serial.print(val_thumb1);
  Serial.print(",  ");
  Serial.print(val_thumb2);
  //Serial.print("CH0 0x68 Roll : ");
  //Serial.print(myData.CH0_68_dirZ);
  //Serial.print(":  ");
  
  //Serial.print("||CH1 0x68 Pitch : ");
  //Serial.print(myData.CH1_68P);
  //Serial.print(",  ");
  //Serial.print("CH1 0x68 Roll: ");
  //Serial.print(myData.CH1_68_dirZ);
  Serial.println(":  ");


  // Move servo position

  index_pos = (val_index);
  index_servo.write(index_pos);             // tell servo to go to position in variable 'pos'

  middle_pos = (val_middle);
  middle_servo.write(middle_pos);            // tell servo to go to position in variable 'pos'
 
  ring_pos = (val_ring);
  ring_servo.write(ring_pos);              // tell servo to go to position in variable 'pos'
  
  little_pos = (val_little);
  little_servo.write(little_pos);            // tell servo to go to position in variable 'pos'
   
  thumb1_pos = (val_thumb1);
  thumb1_servo.write(thumb1_pos);            // tell servo to go to position in variable 'pos'
  
  thumb2_pos = (myData.CH0_68P)*2;
  thumb2_servo.write(thumb2_pos);            // tell servo to go to position in variable 'pos'

delay(17);
}

