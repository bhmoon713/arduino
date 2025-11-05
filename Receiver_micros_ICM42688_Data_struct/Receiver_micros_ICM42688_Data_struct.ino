#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// CE and CSN pins
#define INT_IMU_CS_PIN 7
#define EXT_IMU_CS_PIN 8
#define NRF_CE_PIN 9
#define CSN_PIN 10

RF24 radio(NRF_CE_PIN, CSN_PIN);

// Address (must match transmitter)
const byte address[6] = "00001";

// Struct must match transmitter exactly
struct IMUData {
  float accX;
  float accY;
  float accZ;
  float gyrX;
  float gyrY;
  float gyrZ;
  float temp;
  unsigned long count;
};

// Variables to track data rate
unsigned long lastRatePrint = 0;
unsigned long receivedCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(INT_IMU_CS_PIN, OUTPUT);
  digitalWrite(INT_IMU_CS_PIN, HIGH); // Deselect
  pinMode(EXT_IMU_CS_PIN, OUTPUT);
  digitalWrite(EXT_IMU_CS_PIN, HIGH); // Deselect

  if (!radio.begin()) {
    Serial.println("❌ NRF24L01 init failed!");
    while (1);
  }
  radio.setDataRate(RF24_2MBPS);
  radio.setRetries(0, 0);
  radio.setPALevel(RF24_PA_LOW);
  radio.openReadingPipe(1, address);
  radio.startListening();

  Serial.println("✅ Receiver ready. Listening for data...");
}

void loop() {
  if (radio.available()) {
    IMUData receivedData;
    radio.read(&receivedData, sizeof(receivedData));
    receivedCount++;

    // Print data every 10 packets (to avoid serial bottleneck)
    static int printCounter = 0;
    printCounter++;
    if (printCounter % 10 == 0) {
      Serial.println("📡 Received IMU Data:");
      Serial.print("  Accel (X,Y,Z): ");
      Serial.print(receivedData.accX); Serial.print(", ");
      Serial.print(receivedData.accY); Serial.print(", ");
      Serial.println(receivedData.accZ);

      Serial.print("  Gyro  (X,Y,Z): ");
      Serial.print(receivedData.gyrX); Serial.print(", ");
      Serial.print(receivedData.gyrY); Serial.print(", ");
      Serial.println(receivedData.gyrZ);

      Serial.print("  Temp: ");
      Serial.println(receivedData.temp);

      Serial.print("  Count: ");
      Serial.println(receivedData.count);

      Serial.println("-----------------------------");
    }
  }

  // Print data rate every 1000ms
  unsigned long now = millis();
  if (now - lastRatePrint >= 1000) {
    Serial.print("📈 Rate: ");
    Serial.print(receivedCount);
    Serial.println(" packets/sec");
    receivedCount = 0;
    lastRatePrint = now;
  }
}
