#include <esp_now.h>
#include <WiFi.h>
#include "esp_wifi.h"


//0x1C,0x69,0x20,0x89,0x66,0x5C
//Receiver MAC Address
uint8_t broadcastAddress[] = {0x1C,0x69,0x20,0x89,0x66,0x5C};


typedef struct struct_message {
  bool b;
} struct_message;

struct_message myData;

esp_now_peer_info_t peerInfo = {};


int button = 26;
int last = 0;
int curr = 0;
volatile bool sent = false;


void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  sent = true;
}


void ESPnowInit(){
  WiFi.disconnect();

  WiFi.mode(WIFI_STA);
  


  if (esp_now_init() != ESP_OK) {
    esp_wifi_stop();
    esp_wifi_deinit();
    WiFi.mode(WIFI_OFF);
    btStop();
    esp_deep_sleep_start();
    return;
  }

  esp_now_register_send_cb(OnDataSent);
  
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    esp_deep_sleep_start();
    return;
  }

}



void sendBing(){

  myData.b = true;
   // Send message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));

}


void setup() {
  setCpuFrequencyMhz(80);

  pinMode(button, INPUT_PULLUP);

  // attachInterrupt(button, isr, FALLING);

  esp_sleep_enable_ext0_wakeup((gpio_num_t)button, LOW);

  ESPnowInit();
  
  sendBing();


  while(!sent || digitalRead(button) == LOW){
    delay(1);
  }

  esp_wifi_stop();
  esp_wifi_deinit();
  WiFi.mode(WIFI_OFF);
  btStop();
  esp_deep_sleep_start();
  

}
 
void loop() {

}
