#ifndef PROCESSION_ESPNOW_MEDIATOR_H
#define PROCESSION_ESPNOW_MEDIATOR_H

#include "ProcessionTalkerPeer.h"
#include "ProcessionUtil.h"
#include <Arduino.h>
#include <ESP32_NOW.h>
#include <vector>


class ProcessionMediator {
public:
  explicit ProcessionMediator();
  ~ProcessionMediator();

  void setup(uint8_t channel=DEFAULT_WIFI_CHANNEL);

  std::vector<ProcessionTalkerPeer *> registeredPeers;

  static void handleNewPeer(const esp_now_recv_info_t *info, const uint8_t *data, int len, void *arg);

  uint8_t wifiChannel;

  void loop();
};

#endif // PROCESSION_ESPNOW_MEDIATOR_H
