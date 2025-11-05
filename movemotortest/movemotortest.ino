#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include "driver/ledc.h" // include the ledc library

Adafruit_MPU6050 srituhobby;

// define the PWM frequency and resolution
#define PWM_FREQ 1000
#define PWM_RESOLUTION 8

void setup(void) {
Serial.begin(19200);
Wire.begin();

srituhobby.begin();
ledcSetup(0, PWM_FREQ, PWM_RESOLUTION); // set up channel 0 with the specified frequency and resolution
ledcAttachPin(D3, 0); // attach pin D3 to channel 0
srituhobby.setAccelerometerRange(MPU6050_RANGE_8_G);//2_G,4_G,8_G,16_G
srituhobby.setGyroRange(MPU6050_RANGE_500_DEG);//250,500,1000,2000
srituhobby.setFilterBandwidth(MPU6050_BAND_21_HZ);
delay(100);
}

void loop() {
/* Get new sensor events with the readings */
sensors_event_t a, g, temp;
srituhobby.getEvent(&a, &g, &temp);

int value = a.acceleration.y;

value = map(value, -10, 10, 0, 255); // map the acceleration value to a PWM value
ledcWrite(0, value); // write the PWM value to the MG90S motor
Serial.println(value);
}
