#include "ProcessionUtil.h"
#include <Arduino.h>


uint8_t* ProcessionUtil::parseMacAddress(const String &macStr) {
  static uint8_t mac[6];

  // sscanf expects a C‑string; c_str() gives us one.
  int n = sscanf(macStr.c_str(),
      "%2hhx:%2hhx:%2hhx:%2hhx:%2hhx:%2hhx",
      &mac[0], &mac[1], &mac[2],
      &mac[3], &mac[4], &mac[5]);

  if (n != 6) {
    for (int i = 0; i < 6; ++i) mac[i] = -1;
  }

  return mac;
}

String ProcessionUtil::processProcessionMessage(String message) {
  message.trim();

  if (message.length() == 0) {
    return String();
  }

  int start = 0;
  int end = message.length();

  // remove "data." from the start
  if (message.startsWith("data.")) {
    start += 5;
  }

  return message.substring(start, end);
}
