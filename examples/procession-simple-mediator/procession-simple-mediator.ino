/**
* This is a test implementation for a "Mediator" that will serve multiple "Talkers."
* Note that this uses the "ESP32" core from espressif.
*/

#include <ProcessionMediator.h>
#include <ESPNOWHelpers.h>
#include <ESP32_NOW.h>
#include <WiFi.h>


ProcessionMediator mediator;

void setup() {
  Serial.begin(115200);
  while(!Serial);

  // Helpers provided from ProcessionESPNOW.
  ESPNOWHelpers::initWifi();
  ESPNOWHelpers::initESPNow();

  // Start the Mediator's listening for Talker connections.
  mediator.setup();
}

void loop() {
  mediator.loop();
}
