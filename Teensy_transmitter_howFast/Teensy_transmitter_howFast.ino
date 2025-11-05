#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";
float n = 0; // Use float instead of double
int prevMillis =0;

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_2MBPS);   // Fastest speed (default is 1MBPS)
  radio.stopListening();
}

void loop() {
  //float test = 1234.0;
  unsigned long currentMillis = micros(); // Get the current time in microseconds  
  
  //Send data and check if transmission was successful
  if (radio.write(&test, sizeof(test))) {
    Serial.print("Sent: ");
    Serial.println(test);
   } else {
     Serial.println("Failed to send data!");
   }
  n++;
  Serial.print("Time gap: ");
  Serial.print(currentMillis - prevMillis); // Print the elapsed time in microseconds
  Serial.println(" micros");
  prevMillis = currentMillis;
  delayMicroseconds(10); // Small delay to prevent flooding
}
