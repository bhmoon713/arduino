/*
Blender project, reading 6 channel both 0x68 and 0x69.
*/
#include <Arduino.h>
// Include Libraries

//quartonian data container
float dataArray[6][4][3];
float dataArray_final[6][4][3];
float dataArray_inv[6][4][3];


void inverse_Quaternion();
void multiplyQuaternion();
void generateMiddle();
void print_raw_quartonian();
void print_multi_quartonian();




void setup() {
 
  Serial.begin(115200);

  dataArray[0][0][0] = 0.0;
  dataArray[0][1][0] = 1.0;
  dataArray[0][2][0] = 0.0;
  dataArray[0][3][0] = 0.0;

  dataArray[1][0][0] = 0.707;
  dataArray[1][1][0] = 0.707;
  dataArray[1][2][0] = 0.0;
  dataArray[1][3][0] = 0.0;

  dataArray[2][0][0] = -0.99;
  dataArray[2][1][0] = 0.14;
  dataArray[2][2][0] = 0.0;
  dataArray[2][3][0] = 0.0;

  dataArray[3][0][0] = 0.707;
  dataArray[3][1][0] = 0.707;
  dataArray[3][2][0] = 0.0;
  dataArray[3][3][0] = 0.0;


  dataArray[4][0][0] = 0.707;
  dataArray[4][1][0] = 0.707;
  dataArray[4][2][0] = 0.0;
  dataArray[4][3][0] = 0.0;


  dataArray[5][0][0] = 1.0;
  dataArray[5][1][0] = 0.0;
  dataArray[5][2][0] = 0.0;
  dataArray[5][3][0] = 0.0;

} 

void loop() {
  
  inverse_Quaternion();
  multiplyQuaternion();
  generateSecond(0.5);
  generateThird(0.25);

  //print_raw_quartonian();   
  print_multi_quartonian();
  delay(500);
}

void inverse_Quaternion() {
  for (int j = 0; j < 6; j++) {
    for (int k = 0; k < 3; k++) {
      dataArray_inv[j][0][k] = dataArray[j][0][k];
      dataArray_inv[j][1][k] = -dataArray[j][1][k];
      dataArray_inv[j][2][k] = -dataArray[j][2][k];
      dataArray_inv[j][3][k] = -dataArray[j][3][k];
      }
    }
  }

void multiplyQuaternion() {
  for (int j = 0; j < 6; j++) {
    for (int k = 0; k < 3; k++) {
      float w0 = dataArray[5][0][0];
      float x0 = dataArray[5][1][0];
      float y0 = dataArray[5][2][0];
      float z0 = dataArray[5][3][0];
      
      float w1 = dataArray_inv[j][0][k];
      float x1 = dataArray_inv[j][1][k];
      float y1 = dataArray_inv[j][2][k];
      float z1 = dataArray_inv[j][3][k];
      
      dataArray_final[j][0][k] = -x1 * x0 - y1 * y0 - z1 * z0 + w1 * w0;
      dataArray_final[j][1][k] = x1 * w0 + y1 * z0 - z1 * y0 + w1 * x0;
      dataArray_final[j][2][k] = -x1 * z0 + y1 * w0 + z1 * x0 + w1 * y0;
      dataArray_final[j][3][k] = x1 * y0 - y1 * x0 + z1 * w0 + w1 * z0;
      }
    }
  }

void print_raw_quartonian() {
  Serial.print("original quartonian : ");  
  for (int j = 0; j < 1; j++) {
    for (int i = 0; i < 4; i++) {
      for (int k = 0; k < 3; k++) {
        Serial.print(dataArray[j][i][k]);
        Serial.print(", ");
      }
    }
   Serial.print("//"); 
  }
  Serial.println(' ');
}

void print_multi_quartonian() {
  Serial.println("multi quartonian result: ");
  for (int j = 0; j < 6; j++) {
    for (int k = 0; k < 3; k++) { 
      for (int i = 0; i < 4; i++) {
        //Serial.print(j);Serial.print(i);Serial.print(k);Serial.print(": ");
        Serial.print(dataArray_final[j][i][k]);
        Serial.print(", ");
      }  
    Serial.print("//");
    }
  Serial.println(" ");  
  }
  Serial.println(" ");
}


void generateSecond(float t) {
  for (int j = 0; j < 5; j++) {
    float theta = 2*acos(dataArray_final[j][0][0]);
    Serial.print("theta: ");Serial.println(theta);
    dataArray_final[j][0][1] = cos(acos(dataArray_final[j][0][0])*t);
    dataArray_final[j][1][1] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][1][0];
    dataArray_final[j][2][1] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][2][0];
    dataArray_final[j][3][1] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][3][0];
  }
}

void generateThird(float t) {
  for (int j = 0; j < 5; j++) {
    dataArray_final[j][0][2] = cos(acos(dataArray_final[j][0][0])*t);
    dataArray_final[j][1][2] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][1][0];
    dataArray_final[j][2][2] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][2][0];
    dataArray_final[j][3][2] = sin(acos(dataArray_final[j][0][0])*t)/(sin(acos(dataArray_final[j][0][0])))*dataArray_final[j][3][0];
  }
}
