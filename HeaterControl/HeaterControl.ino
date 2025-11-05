#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_VL53L0X.h>

#define ARRAY_SIZE 100
int myArray[ARRAY_SIZE];
int currentIndex = 0;
int total = 0;
int LED = D6;     //LED and SPDT controller

Adafruit_VL53L0X lox = Adafruit_VL53L0X();
void setup() {
  Serial.begin(9600);
  if (!lox.begin()) {
    Serial.println("Failed to initialize sensor");
    while (1);
  }
  Serial.println("VL53L0X sensor initialized");
  for (int i = 0; i<ARRAY_SIZE ; i++) {
    myArray[i] = 0;
  }
  pinMode(LED, OUTPUT);
  
}

void loop() {
  VL53L0X_RangingMeasurementData_t measure;
  lox.rangingTest(&measure, false);
  int sensorValue = measure.RangeMilliMeter;
    
  moveArray();   // move Array
  myArray[ARRAY_SIZE-1] = sensorValue;
  printArray();   // print Array

  int minValue = myArray[0];
  int maxValue = myArray[0];
  int total = 0;
  
  for (int i = 0; i < ARRAY_SIZE; i++) {
    if (myArray[i] < minValue) {
          minValue = myArray[i];
        }
    if (myArray[i] > maxValue) {
          maxValue = myArray[i];
        }
    total += myArray[i];
      }

    float average = total / (float)ARRAY_SIZE;

    Serial.print("Minimum distance: ");
    Serial.println(minValue);
    Serial.print("Maximum distance: ");
    Serial.println(maxValue);
    Serial.print("Average distance: ");
    Serial.println(average);
    Serial.println(""); 
    if (maxValue - minValue < 30) {
      digitalWrite(LED, LOW); // turn off LED
      Serial.println("LED off");
      } else {
      digitalWrite(LED, HIGH); // turn on LED
      Serial.println("LED on");
      }
       
  // float average = total / (float)min(currentIndex, ARRAY_SIZE);

  delay(2000);
}

void printArray() {
  for (int i = 0; i<ARRAY_SIZE ; i++) {
    Serial.print(myArray[i]);Serial.print(",");
  }
  Serial.println("")  ;
}

void moveArray() {
  for (int i = 0; i<ARRAY_SIZE ; i++) {
    myArray[i] = myArray[i+1];
  }
}
