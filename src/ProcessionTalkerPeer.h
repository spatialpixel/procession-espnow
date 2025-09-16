#ifndef PROCESSION_ESPNOW_TALKERPEER_H
#define PROCESSION_ESPNOW_TALKERPEER_H

#include "ProcessionTalker.h"
#include "ProcessionUtil.h"
#include <Arduino.h>
#include <WiFi.h>


class ProcessionTalkerPeer : public ProcessionTalker {
public:
  explicit ProcessionTalkerPeer(const String &macAddr, uint8_t channel=DEFAULT_WIFI_CHANNEL);
  explicit ProcessionTalkerPeer(const uint8_t *mac_addr, uint8_t channel, wifi_interface_t iface, const uint8_t *lmk);
  ~ProcessionTalkerPeer();

  void onReceive(const uint8_t *data, size_t len, bool broadcast);
  void forwardMessage(const String &message);
};

#endif // PROCESSION_ESPNOW_TALKERPEER_H
