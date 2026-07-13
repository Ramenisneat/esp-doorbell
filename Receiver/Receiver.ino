/*
  Rui Santos & Sara Santos - Random Nerd Tutorials
  Complete project details at https://RandomNerdTutorials.com/esp-now-esp32-arduino-ide/  
  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files.
  The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
*/

#include <esp_now.h>
#include <WiFi.h>

#include "AudioTools.h"
#include "loudest.h"

AudioInfo info(38000, 1, 16);
I2SStream i2s;  // Output to I2S
MemoryStream music(loudest_wav, loudest_wav_len);
StreamCopy copier(i2s, music);  // copies sound into i2s
VolumeStream volume(i2s);

// Structure example to receive data
// Must match the sender structure
typedef struct struct_message {
  bool b;
} struct_message;

// Create a struct_message called myData
struct_message myData;

bool triggered = true;

// callback function that will be executed when data is received
void OnDataRecv(const uint8_t *mac, const uint8_t *incomingData, int len) {
  // memcpy(&myData, incomingData, sizeof(myData));
  // Serial.print("Bytes received: ");
  // Serial.println(len);
  // Serial.print("Triggered: ");
  // Serial.println(myData.b);
  triggered = true;
}

void setup() {
  // Initialize Serial Monitor
  Serial.begin(19200);

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);
  // WiFi.STA.begin();
  // WiFi.setTxPower(WIFI_POWER_19_5dBm);
  esp_wifi_set_max_tx_power(84);


  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));

  // AudioLogger::instance().begin(Serial, AudioLogger::Info);


  auto config = i2s.defaultConfig(TX_MODE);
  config.copyFrom(info);

  config.pin_ws = 25;
  config.pin_bck = 26;
  config.pin_data = 22;

  i2s.begin(config);

  volume.setVolume(1);
}

void loop() {
  Serial.println("Waiting");
  if (triggered) {
    Serial.println("Got something!");
    music.begin();
    copier.begin();
    copier.copyAll();
    triggered = false;
  }
}
