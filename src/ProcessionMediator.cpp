#include "ProcessionMediator.h"
#include "ProcessionTalkerPeer.h"
#include "ProcessionUtil.h"


ProcessionMediator::ProcessionMediator() {

}

ProcessionMediator::~ProcessionMediator() {

}

void ProcessionMediator::setup(uint8_t channel) {
  wifiChannel = channel;
  ESP_NOW.onNewPeer(ProcessionMediator::handleNewPeer, this);
  Serial.println("{\"console.info\":\"Mediator ready!\"}");
}

void ProcessionMediator::handleNewPeer(const esp_now_recv_info_t *info, const uint8_t *data, int len, void *arg) {
  ProcessionMediator* self = static_cast<ProcessionMediator*>(arg);

  ProcessionTalkerPeer *new_talker = new ProcessionTalkerPeer(
    info->src_addr,
    self->wifiChannel,
    WIFI_IF_STA,
    nullptr
  );

  Serial.println("{\"console.info\":\"Registering new peer\"}");

  new_talker->connect();

  self->registeredPeers.push_back(new_talker);
}

void ProcessionMediator::loop() {
  if (Serial.available() == 0) { return; }

  String fromProcession = Serial.readStringUntil('\n');
  String message = ProcessionUtil::processProcessionMessage(fromProcession);

  for (uint8_t i = 0; i < registeredPeers.size(); i++) {
    ProcessionTalkerPeer *talker = registeredPeers.at(i);
    talker->forwardMessage(message);
  }
}
