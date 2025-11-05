/**
 * TCA9548 I2CScanner.ino -- I2C bus scanner for Arduino
 *
 * Based on https://playground.arduino.cc/Main/I2cScanner/
 *
 */

#include "Wire.h"
#include <basicMPU6050.h> 
basicMPU6050<> imu;
#define TCAADDR 0x70

void tcaselect(uint8_t i) {
  if (i > 7) return;
 
  Wire.beginTransmission(TCAADDR);
  Wire.write(1 << i);
  Wire.endTransmission();  
}


// standard Arduino setup()
void setup()
{
    while (!Serial);
    delay(1000);

    Wire.begin();
   
    Serial.begin(115200);
    Serial.println("\nTCAScanner ready!");
   
    for (uint8_t t=0; t<8; t++) {
      tcaselect(t);
      Serial.print("TCA Port #"); Serial.println(t);

      for (uint8_t addr = 0; addr<=127; addr++) {
        Wire.beginTransmission(addr);
        if (addr == TCAADDR) continue;
        if (!Wire.endTransmission()) {
          Serial.print("Found I2C 0x");  Serial.println(addr,HEX);

        }
      }
    }
    Serial.println("\ndone");
    delay(5000);
}

void loop() {
    for (uint8_t t=0; t<2; t++) {
      tcaselect(t);          
          Wire.beginTransmission(0x68);
        //if (addr == TCAADDR) continue;
        if (!Wire.endTransmission()) {
          
          Serial.print("CH");  
          Serial.print(t);
          Serial.print("-");
          Serial.print("0x68");
          Serial.print(": ");
          Serial.print( imu.rawAx() );
          Serial.print(",");    // prints a tab character
          
          /*Serial.print( imu.rawAy() );
          Serial.print(",");    // prints a tab character
          Serial.print( imu.rawAz() );
          Serial.print(",");    // prints a tab character
                    
            // Gyro
          
          Serial.print( imu.rawGx() );
          Serial.print(",");    // prints a tab character
          
          Serial.print( imu.rawGy() );
          Serial.print(",");    // prints a tab character
          
          Serial.print( imu.rawGz() );
          Serial.print( " " ); 
          */
          Wire.endTransmission(0x68);
          Wire.beginTransmission(0x69);
        //if (addr == TCAADDR) continue;
        if (!Wire.endTransmission()) {
          
          Serial.print("CH");  
          Serial.print(t);
          Serial.print("-");
          Serial.print("0x69");
          Serial.print(": ");
          Serial.print( imu.rawAx() );
          Serial.print(",");    // prints a tab character
          
          /*Serial.print( imu.rawAy() );
          Serial.print(",");    // prints a tab character
          Serial.print( imu.rawAz() );
          Serial.print(",");    // prints a tab character
                    
            // Gyro
          
          Serial.print( imu.rawGx() );
          Serial.print(",");    // prints a tab character
          
          Serial.print( imu.rawGy() );
          Serial.print(",");    // prints a tab character
          
          Serial.print( imu.rawGz() );
          Serial.print( " " ); 
          */
          Wire.endTransmission(0x69);
         }
      }
    Serial.println( " " );
    delay(50);                       // wait for a second
    }
}
