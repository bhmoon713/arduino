#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// ---------------- Pins ----------------
#define NRF_CE_PIN   9
#define NRF_CSN_PIN  10

// ---------------- Radio ----------------
static const byte RADIO_ADDR[6] = "00001";
RF24 radio(NRF_CE_PIN, NRF_CSN_PIN);

// ---------------- Packet (must match TX) ----------------
struct __attribute__((packed)) ImuPacket {
  uint32_t t_us;
  float ax, ay, az;
  float gx, gy, gz;
  uint32_t seq;
};

// ------- Output settings (tune these) -------
#define SERIAL_BAUD     2000000     // fast to avoid bottleneck (use 115200 only if you must)
#define PRINT_EVERY_N   1           // set to 2 or 4 to downsample printed lines
#define PRINT_HEADER    0           // 1 = print CSV header once, 0 = no header

// ---------------- State ----------------
uint32_t last_seq = 0;
bool have_seq = false;
uint32_t pkt_count = 0;
uint32_t loss_count = 0;

void setup() {
  Serial.begin(SERIAL_BAUD);
  SPI.begin();

  radio.begin();
  radio.setPALevel(RF24_PA_HIGH);
  radio.setDataRate(RF24_1MBPS);
  radio.setChannel(76);
  radio.setAutoAck(false);
  radio.setPayloadSize(sizeof(ImuPacket));
  radio.openReadingPipe(1, RADIO_ADDR);
  radio.startListening();

#if PRINT_HEADER
  Serial.println("t_us,ax,ay,az,gx,gy,gz,seq");
#endif
}

void loop() {
  static uint32_t print_gate = 0;

  while (radio.available()) {
    ImuPacket pkt;
    radio.read(&pkt, sizeof(pkt));
    pkt_count++;

    if (have_seq) {
      if (pkt.seq != last_seq + 1) {
        // handle wrap naturally because uint32_t math wraps too
        loss_count += (uint32_t)(pkt.seq - (last_seq + 1));
      }
    }
    last_seq = pkt.seq;
    have_seq = true;

    // Optional downsample printing to reduce USB load
    if ((print_gate++ % PRINT_EVERY_N) == 0) {
      // ultra-lean CSV (no spaces)
      Serial.print(pkt.t_us); Serial.print(',');
      Serial.print(pkt.ax, 6); Serial.print(',');
      Serial.print(pkt.ay, 6); Serial.print(',');
      Serial.print(pkt.az, 6); Serial.print(',');
      Serial.print(pkt.gx, 6); Serial.print(',');
      Serial.print(pkt.gy, 6); Serial.print(',');
      Serial.print(pkt.gz, 6); Serial.print(',');
      Serial.println(pkt.seq);
    }
  }
}
