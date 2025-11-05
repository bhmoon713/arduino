#include <MPU6050.h>
#include "driver/ledc.h" // include the ledc library

MPU6050 mpu6050; // create an MPU6050 object

// define the PWM frequency and resolution
#define PWM_FREQ 1000
#define PWM_RESOLUTION 8

void setup() {
  Serial.begin(9600); // start serial communication at 9600 baud rate
  mpu6050.begin(); // initialize the MPU6050
  ledcSetup(0, PWM_FREQ, PWM_RESOLUTION); // set up channel 0 with the specified frequency and resolution
  ledcAttachPin(15, 0); // attach pin 15 to channel 0
}

void loop() {
  // read the angle data from the MPU6050
  int16_t ax, ay, az;
  mpu6050.getMotion6(&ax, &ay, &az, NULL, NULL, NULL);
  float pitch = atan2(ay, az) * 180 / PI; // calculate pitch angle
  
  // map the pitch angle to a PWM value between 0 and 255
  int pwm = map(pitch, -90, 90, 0, 255);
  
  // write the PWM value to the MG90S motor
  ledcWrite(0, pwm);
  
  // print the angle data to the serial monitor
  Serial.print("Pitch: ");
  Serial.println(pitch);
  
  delay(100); // delay for 100 milliseconds
}
