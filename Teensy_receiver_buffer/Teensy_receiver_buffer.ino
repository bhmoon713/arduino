#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <SD.h>

RF24 radio(9, 10);
const byte address[6] = "00001";
const int chipSelect = BUILTIN_SDCARD;  // ✅ Use built-in SD slot

// ✅ Buffer Configuration
const int BUFFER_SIZE = 100;
const int PACKET_SIZE = 16;
int16_t accelX_buffer[BUFFER_SIZE];
int bufferIndex = 0;
unsigned long lastSaveTime = 0;  // ✅ For SD logging every 1 min

void setup() {
  Serial.begin(115200);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_2MBPS);
  radio.startListening();

  if (!SD.begin(chipSelect)) {
    Serial.println("❌ SD card initialization failed!");
    while (1);
  }
  Serial.println("✅ SD card ready.");
}

void loop() {
  while (radio.available()) {  // ✅ Read multiple packets
    int16_t tempBuffer[PACKET_SIZE];
    radio.read(&tempBuffer, sizeof(tempBuffer));

    // ✅ Store received values in buffer
    for (int i = 0; i < PACKET_SIZE; i++) {
      accelX_buffer[bufferIndex] = tempBuffer[i];
      bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;
    }
  }

  // ✅ Print received buffer every 50ms
  static unsigned long lastPrintTime = 0;
  if (millis() - lastPrintTime >= 50) {
    lastPrintTime = millis();
    Serial.println("📥 Received buffer:");
    for (int i = 0; i < BUFFER_SIZE; i++) {
      Serial.print(accelX_buffer[i]);
      Serial.print(", ");
    }
    Serial.println("\n");
  }

  // ✅ Save to SD every 1 min (60,000ms)
  if (millis() - lastSaveTime >= 60000) {
    lastSaveTime = millis();
    saveToSD();
  }
}

// ✅ Save Data to SD Card
void saveToSD() {
  File dataFile = SD.open("data_log.txt", FILE_WRITE);
  if (dataFile) {
    unsigned long timestamp = millis();  // ✅ Get timestamp in ms

    // ✅ Write timestamp
    dataFile.print("[" + String(timestamp) + "] ");

    // ✅ Write sensor data
    for (int i = 0; i < BUFFER_SIZE; i++) {
      dataFile.print(accelX_buffer[i]);
      if (i < BUFFER_SIZE - 1) dataFile.print(", ");
    }
    dataFile.println();  // ✅ New line

    dataFile.flush();  // ✅ Ensure full write before closing
    dataFile.close();

    Serial.println("✅ Data saved to SD!");
  } else {
    Serial.println("❌ Failed to write to SD card.");
  }
}
