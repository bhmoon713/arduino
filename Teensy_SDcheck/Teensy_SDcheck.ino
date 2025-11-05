#include <SD.h>
#include <SPI.h>

const int chipSelect = BUILTIN_SDCARD;  // For Teensy's built-in SD slot
// const int chipSelect = 10;  // Use this for external SD card modules

void setup() {
  Serial.begin(115200);
  while (!Serial) {;}  // Wait for Serial Monitor

  Serial.println("Initializing SD card...");

  if (!SD.begin(chipSelect)) {
    Serial.println("❌ SD card initialization failed! Check wiring.");
    while (1);  // Stop execution
  }

  Serial.println("✅ SD card initialized successfully!");

  File dataFile = SD.open("test.txt", FILE_WRITE);
  if (dataFile) {
    dataFile.println("SD card test successful!");
    dataFile.close();
    Serial.println("✅ Successfully wrote to test.txt");
  } else {
    Serial.println("❌ Failed to write to SD card.");
  }
}

void loop() {
}
