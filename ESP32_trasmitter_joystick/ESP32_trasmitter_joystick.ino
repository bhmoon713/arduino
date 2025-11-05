/*
  ESP-NOW Demo - Transmit
  esp-now-demo-xmit.ino
  Sends data to Responder
  
  DroneBot Workshop 2022
  https://dronebotworkshop.com
*/

// Include Libraries
#include <esp_now.h>
#include <WiFi.h>

#define VRX_PIN  36 // ESP32 pin GIOP36 (ADC0) connected to VRX pin
#define VRY_PIN  39 // ESP32 pin GIOP39 (ADC0) connected to VRY pin

// Variables for test data
int int_value = 0;
float float_value;
//bool bool_value = true;
int i = 0;
int valueX = 0; // to store the X-axis value
int valueY = 0; // to store the Y-axis value
int count = 0; // count



// MAC Address of responder - edit as required
uint8_t broadcastAddress[] = {0x24, 0xD7, 0xEB, 0x7E, 0x51, 0x60};

// Define a data structure
typedef struct struct_message {
  char a[32];
  int b;
  int c;
  int d;
  int e;
} struct_message;

// Create a structured object
struct_message myData;

// Peer info
esp_now_peer_info_t peerInfo;

// Callback function called when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void setup() {
  
  // Set up Serial Monitor
  Serial.begin(115200);
 
  // Set ESP32 as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Initilize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register the send callback
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
}

void loop() {

  // read X and Y analog values
  valueX = analogRead(VRX_PIN);
  valueX = map (valueX, 0, 4095, 0, 255); //reverse Y value
  valueY = analogRead(VRY_PIN);
  valueY = map (valueY, 0, 4095, 255, 0); //reverse Y value
  
  // Create test data

  // Generate a random integer
  int_value = random(1,20000);
    
  // Use integer to make a new float
  float_value = 1.3 * int_value;

  // Invert the boolean value
  count = i;
  i = i+1;
  
  // Format structured data
  strcpy(myData.a, "Welcome to the Workshop!");
  myData.b = valueX;
  myData.c = valueY;
  myData.d = count;
  myData.e = int_value;
  
  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  if (result == ESP_OK) {
    Serial.println("Sending confirmed");
  }
  else {
    Serial.println("Sending error");
  }
  delay(25);
}
