#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define NRF_CE_PIN   9
#define NRF_CSN_PIN  10

static const byte RADIO_ADDR[6] = "00001";
RF24 radio(NRF_CE_PIN, NRF_CSN_PIN);

struct __attribute__((packed)) ImuPacket {
  uint32_t t_us;
  float ax, ay, az;
  float gx, gy, gz;
  uint32_t seq; // must match TX
};

uint32_t last_seq = 0;
bool have_seq = false;
uint32_t pkt_count = 0;
uint32_t loss_count = 0;

void setup() {
  Serial.begin(115200);
  SPI.begin();

  if (!radio.begin()) {
    Serial.println("RF24 begin() failed.");
  }
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_1MBPS);
  radio.setChannel(76);
  radio.setAutoAck(false);
  radio.setPayloadSize(sizeof(ImuPacket));
  radio.openReadingPipe(1, RADIO_ADDR);
  radio.startListening();

  Serial.println("t_us,ax,ay,az,gx,gy,gz,seq");
  radio.printDetails(); // <<< DEBUG RADIO DUMP
}

void loop() {
  while (radio.available()) {
    ImuPacket pkt;
    radio.read(&pkt, sizeof(pkt));
    pkt_count++;

    if (have_seq) {
NEW SKETCH

NEW SKETCH
NEW SKETCH


      if (pkt.seq != last_seq + 1) {
        loss_count += (pk
NEW SKETCH
t.seq - (last_seq + 1));
      }
    }
    last_seq = pkt.seq;
    have_seq = true;

    Serial.print(pkt.t_us); Serial.print(',');
    Serial.print(pkt.ax, 6); Serial.print(',');
    Serial.print(pkt.ay, 6); Serial.print(',');
    Serial.print(pkt.az, 6); Serial.print(',');
    Serial.print(pkt.gx, 6); Serial.print(',');
    Serial.print(pkt.gy, 6); Serial.print(',');
    Serial.print(pkt.gz, 6); Serial.print(',');
    Serial.println(pkt.seq);
  }

  // 1 Hz stats heartbeat so you know the loop is alive
  static uint32_t lastStat = 0;
  static uint32_t lastPktCount = 0;
  if (millis() - lastStat > 1000) {
    uint32_t pps = pkt_count - lastPktCount;
    lastPktCount = pkt_count;
    lastStat = millis();
    Serial.print("# RX alive: ");
    Serial.print(pps);
    Serial.print(" pkt/s, total=");
    Serial.print(pkt_count);
    Serial.print(", loss=");
    Serial.println(loss_count);
  }
}
