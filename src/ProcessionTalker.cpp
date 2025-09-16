#include "ProcessionTalker.h"
#include "ProcessionUtil.h"


ProcessionTalker::ProcessionTalker(const String &macStr, uint8_t channel)
  : ESP_NOW_Peer(ProcessionUtil::parseMacAddress(macStr), channel, WIFI_IF_STA, nullptr) {

}

ProcessionTalker::ProcessionTalker(const uint8_t *mac_addr, uint8_t channel, wifi_interface_t iface, const uint8_t *lmk)
  : ESP_NOW_Peer(mac_addr, channel, iface, lmk) {

}

ProcessionTalker::~ProcessionTalker() {
  remove();
}

bool ProcessionTalker::connect() {
  return add();
}

void ProcessionTalker::sendMessage(const String &topic, const String &value, const String &meta) {
  String payload;
  if (meta.length() == 0) {
    payload = "{\"data." + topic + "\":\"" + value + "\"}";
  } else {
    payload = "{\"data." + topic + "\":\"" + value + "\",\"meta\":\"" + meta + "\"}";
  }

  ProcessionUtil::processionESPNOWData toSend;
  uint8_t textLen = payload.length();
  toSend.numChars = textLen;
  payload.toCharArray(toSend.text, textLen + 1); // terminate with null character

  send((uint8_t *) &toSend, sizeof(toSend));
}

void ProcessionTalker::onReceive(const uint8_t *data, size_t len, bool broadcast) {
  ProcessionUtil::processionESPNOWData dataReceived;
  memcpy(&dataReceived, data, min(len, sizeof(dataReceived)));

  int textLen = dataReceived.numChars;
  _receivedMessage = String(dataReceived.text, textLen);

  _receivedMessage.trim();
}

String ProcessionTalker::getLastMessageReceived() {
  return _receivedMessage;
}
