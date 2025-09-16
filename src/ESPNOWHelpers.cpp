#include "ESPNOWHelpers.h"
#include "WiFi.h"
#include <ESP32_NOW.h>

void ESPNOWHelpers::initWifi (uint8_t channel) {
  WiFi.mode(WIFI_STA);
  WiFi.setChannel(channel);
  while (!WiFi.STA.started()) {
    delay(100);
  }
}

void ESPNOWHelpers::initESPNow () {
  bool result = ESP_NOW.begin();
  if (!result) {
    delay(5000);
    ESP.restart();
  }
}
