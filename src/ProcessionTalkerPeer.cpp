#include "ProcessionTalkerPeer.h"
#include "ProcessionUtil.h"


ProcessionTalkerPeer::ProcessionTalkerPeer(const String &macStr, uint8_t channel)
  : ProcessionTalker(macStr, channel) {

}

ProcessionTalkerPeer::ProcessionTalkerPeer(const uint8_t *mac_addr, uint8_t channel, wifi_interface_t iface, const uint8_t *lmk)
  : ProcessionTalker(mac_addr, channel, iface, lmk) {

}

ProcessionTalkerPeer::~ProcessionTalkerPeer() {
  remove();
}

void printDiagnostic(const String &message, const uint8_t* mac_addr) {
  Serial.print("Sending " + message + " to ");
  for (uint8_t i = 0; i < 6; i++) {
    Serial.print(String(mac_addr[i], HEX));
  }
  Serial.println();
}

void ProcessionTalkerPeer::forwardMessage(const String &message) {
  ProcessionUtil::processionESPNOWData toSend;

  // printDiagnostic(message, addr());

  uint8_t copyLen = message.length();
  toSend.numChars = copyLen;
  message.toCharArray(toSend.text, copyLen + 1); // terminate with null character

  send((uint8_t *) &toSend, sizeof(toSend));
}

void ProcessionTalkerPeer::onReceive(const uint8_t *data, size_t len, bool broadcast) {
  ProcessionUtil::processionESPNOWData dataReceived;
  memcpy(&dataReceived, data, min(len, sizeof(dataReceived)));

  // Relay the text of the struct to Procession via Serial.
  // Using println ensures there's a newline char at the end that the
  // Procession protocol looks for.
  Serial.println(dataReceived.text);
  Serial.flush();
}
