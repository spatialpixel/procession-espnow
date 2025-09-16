#ifndef PROCESSION_UTIL_H
#define PROCESSION_UTIL_H

#include <Arduino.h>


#define DEFAULT_WIFI_CHANNEL 3

namespace ProcessionUtil {
  static const uint8_t MAX_CHARS = 200;

  typedef struct processionESPNOWData {
    uint8_t numChars;
    char text[MAX_CHARS];
  } processionESPNOWData;

  /**
   * @brief A utility for parsing MAC addresses expressed as Strings.
   */
  uint8_t* parseMacAddress(const String &macStr);

  /**
   * @brief Given an incoming message from Procession, process it for ease of use.
   */
  String processProcessionMessage(String message);

  /**
  * @brief A utility for helping add a debounce behavior to hardware events.
  */
  class Debouncer {
  public:
    int debounceTime;

    unsigned long lastDebounceTime;
    unsigned long currentTime;
    unsigned long diff;

    Debouncer()
      : debounceTime(75), lastDebounceTime(0), currentTime(0), diff(0) {
    }
    Debouncer(int time)
      : debounceTime(time), lastDebounceTime(0), currentTime(0), diff(0) {
    }

    void reset () {
      lastDebounceTime = millis();
    }

    bool ready () {
      diff = millis() - lastDebounceTime;
      return diff >= debounceTime;
    }
  };
}

#endif // PROCESSION_UTIL_H
