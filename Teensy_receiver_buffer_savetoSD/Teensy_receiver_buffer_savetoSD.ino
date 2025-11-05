#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <SD.h>
#include <TimeLib.h>

RF24 radio(9, 10);  // CE, CSN
const byte address[6] = "00001";
const int chipSelect = BUILTIN_SDCARD;  // SD card CS pin

// ✅ Buffer to store received data for 1 minute (1000 values)
const int BUFFER_SIZE = 1000;  // Stores 1-minute data (10Hz × 60s)
const int PACKET_SIZE = 10;
int16_t accelX_buffer[BUFFER_SIZE];
int bufferIndex = 0;

unsigned long lastSaveTime = 0;  // Track when to save data

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_2MBPS);
  radio.startListening();

  // ✅ Initialize SD card
  if (!SD.begin(chipSelect)) {
    Serial.println("❌ SD card initialization failed!");
    while (1);
  }
  Serial.println("✅ SD card ready.");

  // ✅ Initialize RTC (Set the time once and remove this line after first boot)
  setTime(12, 30, 0, 1, 1, 2024);  // HH, MM, SS, DD, MM, YYYY
}

void loop() {
  while (radio.available()) {  // ✅ Read multiple packets
    int16_t tempBuffer[PACKET_SIZE];
    radio.read(&tempBuffer, sizeof(tempBuffer));

    // ✅ Store received values in buffer
    for (int i = 0; i < PACKET_SIZE; i++) {
      accelX_buffer[bufferIndex] = tempBuffer[i];  // Store correct data
      bufferIndex++;

      // ✅ Print received data for debugging
      Serial.print(tempBuffer[i]);
      Serial.print(", ");
    }
    Serial.println();
  }

  // ✅ Save all collected data to SD every minute
  if (millis() - lastSaveTime >= 60000) {
    lastSaveTime = millis();
    saveToSD();
    bufferIndex = 0;  // ✅ Reset buffer after saving
  }
}

// ✅ Function to Save Data to SD Card
void saveToSD() {
  File dataFile = SD.open("data_log.txt", FILE_WRITE);
  if (dataFile) {
    // ✅ Use real date/time
    dataFile.print("[");
    dataFile.print(hour());
    dataFile.print(":");
    dataFile.print(minute());
    dataFile.print(":");
    dataFile.print(second());
    dataFile.print("] ");

    // ✅ Write all stored sensor data (1000 values)
    for (int i = 0; i < bufferIndex; i++) {
      dataFile.print(accelX_buffer[i]);
      if (i < bufferIndex - 1) dataFile.print(", ");
    }
    dataFile.println();

    dataFile.close();
    Serial.println("✅ Data saved with RTC timestamp!");
  } else {
    Serial.println("❌ Failed to write to SD card.");
  }
}
