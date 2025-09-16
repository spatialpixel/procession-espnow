#ifndef PROCESSION_ESPNOW_TALKER_H
#define PROCESSION_ESPNOW_TALKER_H

#include "ProcessionUtil.h"
#include <Arduino.h>
#include <ESP32_NOW.h>
#include <WiFi.h>


class ProcessionTalker : public ESP_NOW_Peer {
public:

  explicit ProcessionTalker(const String &macAddr, uint8_t channel=DEFAULT_WIFI_CHANNEL);
  explicit ProcessionTalker(const uint8_t *mac_addr, uint8_t channel, wifi_interface_t iface, const uint8_t *lmk);
  ~ProcessionTalker();

  /**
   * @brief Connect this device as a peer via ESP-NOW.
   */
  bool connect();

  /**
   * @brief Method for sending a topic/value message to Procession.
   *
   * This "topic" can then be "subscribed" to in a Procession sketch.
   *
   * @param topic  String describing the topic being sent sending.
   * @param value  Value associated with the topic.
   */
  void sendMessage(const String &topic, const String &value, const String &meta = "");

  /**
   * #brief called when ESP-NOW messages are received.
   */
  void onReceive(const uint8_t *data, size_t len, bool broadcast);

  String getLastMessageReceived();

private:
  String _receivedMessage;
};

#endif // PROCESSION_ESPNOW_TALKER_H
