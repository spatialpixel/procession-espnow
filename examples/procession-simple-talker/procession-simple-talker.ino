/**
* Sample "Talker" client that send messages to the Procession ESP-NOW "Mediator."
* Note that this uses the "ESP32" core from espressif.
*
* This sketch uses the following:
* + Arduino Nano ESP32
* + A single white LED on pin 2.
* + A button on pin 4.
*
* It needs a Mediator to talk to. Get the MAC address for it.
*/

#include <ProcessionTalker.h>
#include <ESPNOWHelpers.h>
#include <ESP32_NOW.h>
#include <WiFi.h>


// We need to debounce the button presses so we don't send messages with a single press.
// This is the state needed to compute the debouncing.
ProcessionUtil::Debouncer db;

// Instantiate a Talker connected to a Mediator, given the Mediator's MAC address.
ProcessionTalker procession(F("DC:DA:0C:20:FA:88"));

// Keep track of the last button value so we can check for changes.
bool lastButtonValue = LOW;

// Keep track of the last message received from Procession so we can check for changes.
String lastMessage = "";


void setup() {
  Serial.begin(115200);

  // Helpers provided from ProcessionESPNOW.
  ESPNOWHelpers::initWifi();
  ESPNOWHelpers::initESPNow();

  // Connect this Talker to the Mediator via ESP-NOW
  procession.connect();

  pinMode(2, OUTPUT); // LED pin
  pinMode(4, INPUT);  // Button pin
  pinMode(13, OUTPUT);
}

void loop() {
  // Handle the button behavior.
  bool buttonValue = digitalRead(4);

  // Read for changes in value and whether the debouncer will allow another press.
  if ((lastButtonValue == LOW && buttonValue == HIGH) && db.ready()) {
    procession.sendMessage("arduino.button", "down");
    lastButtonValue = buttonValue;
    db.reset();

  } else if ((lastButtonValue == HIGH && buttonValue == LOW) && db.ready()) {
    procession.sendMessage("arduino.button", "up");
    lastButtonValue = buttonValue;
    db.reset();

  }

  // Test for any messages from Procession.
  // These messages are typically simple strings in "key=value" format.
  // You can test for discrete ones, like the example below, or parse it.
  String message = procession.getLastMessageReceived();
  if (message != lastMessage) {

    blink();

    if (message.startsWith("led=on")) {
      digitalWrite(2, HIGH);
    }
    if (message.startsWith("led=off")) {
      digitalWrite(2, LOW);
    }

    lastMessage = message;
  }
}

void blink () {
  digitalWrite(13, HIGH);
  delay(250);
  digitalWrite(13, LOW);
}
