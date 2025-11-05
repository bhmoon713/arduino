#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <ICM42688.h>

// ---------- Pins (edit if needed) ----------
#define IMU_CS_PIN   8
#define NRF_CE_PIN   9
#define NRF_CSN_PIN  10

// ---------- Radio ----------
static const byte RADIO_ADDR[6] = "00001";
RF24 radio(NRF_CE_PIN, NRF_CSN_PIN);

// ---------- IMU ----------
ICM42688 imu(SPI, IMU_CS_PIN);

//  t_us + 6 floats + seq  => 4 + 24 + 4 = 32 bytes (fits NRF24)
struct __attribute__((packed)) ImuPacket {
  uint32_t t_us;
  float ax, ay, az;
  float gx, gy, gz;
  uint32_t seq;
};

// const uint32_t SAMPLE_US = 1000;  // 1 kHz
const uint32_t SAMPLE_US = 2000;  // 500 Hz sampling

uint32_t next_tick = 0;
uint32_t tx_seq = 0;

bool imu_init() {
  SPI.begin();
  pinMode(IMU_CS_PIN, OUTPUT);
  digitalWrite(IMU_CS_PIN, HIGH);
  if (!imu.begin()) {
    Serial.println("ICM42688 begin() failed. Check wiring.");
    return false;
  }
  // If you previously wrote registers (ODR 1kHz etc.), do it here:
  imu.writeUserRegister(0x4F, 0x06); // Gyro 500 Hz
  imu.writeUserRegister(0x50, 0x06); // Accel 500 Hz
  // Desired rate	SAMPLE_US	Optional register ODR
  // 1000 Hz	1000 µs	0x05
  // 500 Hz	2000 µs	0x06
  // 250 Hz	4000 µs	0x07
  // 125 Hz	8000 µs	0x08
  Serial.println("ICM42688 initialized.");
  return true;
}

// EXACTLY like your working code style: getAGT() then acc*/gyr*()
bool imu_read(float &ax, float &ay, float &az, float &gx, float &gy, float &gz) {
  if (imu.getAGT()) {        // refresh Accel/Gyro/Temp sample
    ax = imu.accX();
    ay = imu.accY();
    az = imu.accZ();
    gx = imu.gyrX();
    gy = imu.gyrY();
    gz = imu.gyrZ();
    return true;
  }
  return false;
}

void setup() {
  Serial.begin(115200);

  bool imu_ok = imu_init();
  if (!radio.begin()) {
    Serial.println("RF24 begin() failed.");
  }
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_1MBPS);   // robust
  radio.setChannel(76);
  radio.setAutoAck(false);
  radio.setRetries(0, 0);
  radio.setPayloadSize(sizeof(ImuPacket));
  radio.openWritingPipe(RADIO_ADDR);
  radio.stopListening();

  Serial.print("Payload bytes: ");
  Serial.println(sizeof(ImuPacket));
  next_tick = micros();
}

void loop() {
  const uint32_t now = micros();
  if ((int32_t)(now - next_tick) >= 0) {
    next_tick += SAMPLE_US;

    ImuPacket pkt;
    pkt.t_us = now;
    pkt.seq  = tx_seq++;

    float ax, ay, az, gx, gy, gz;
    if (!imu_read(ax, ay, az, gx, gy, gz)) {
      ax = ay = az = gx = gy = gz = 0.0f;
    }
    pkt.ax = ax; pkt.ay = ay; pkt.az = az;
    pkt.gx = gx; pkt.gy = gy; pkt.gz = gz;

    radio.writeFast(&pkt, sizeof(pkt));
    radio.txStandBy(0);

    // Optional: 1 Hz sanity print (won’t hurt timing)
    // static uint32_t lastPrint = 0;
    // if (millis() - lastPrint > 1000) {
    //   Serial.print("TX seq="); Serial.print(pkt.seq);
    //   Serial.print("  ax="); Serial.print(pkt.ax,3);
    //   Serial.print(" ay=");  Serial.print(pkt.ay,3);
    //   Serial.print(" az=");  Serial.print(pkt.az,3);
    //   Serial.print(" gx=");  Serial.print(pkt.gx,2);
    //   Serial.print(" gy=");  Serial.print(pkt.gy,2);
    //   Serial.print(" gz=");  Serial.println(pkt.gz,2);
    //   lastPrint = millis();
    // }
  }
}
