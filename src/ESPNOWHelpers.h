#include "ProcessionUtil.h"

namespace ESPNOWHelpers {
  /**
   * @brief Helper for enabling WiFi needed for simple ESP-NOW sketches.
   */
  void initWifi(uint8_t channel=DEFAULT_WIFI_CHANNEL);

  /**
   * @brief Helper for initializing ESP-NOW in simple ESP32 sketches.
   */
  void initESPNow();
}
