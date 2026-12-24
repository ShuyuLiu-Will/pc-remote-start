#include "HomeSpan.h"

const int BUTTON_PIN = 26;
const int LED_PIN = 27;

// all times in ms
const int PRESS_TIME = 300;
const int LIT_TIME = 50;
const int DARK_TIME = 3000;
const int START_WAIT = 10000;
const int SHUTDOWN_WAIT = 180000;

struct PowerSwitch : Service::Switch {
  SpanCharacteristic *power;
  bool pcOn = false;
  bool ledLit = false;
  bool pressNeeded = false;
  bool waiting = false;
  uint32_t ledChanged = 0;
  uint32_t pressedAt = 0;

  PowerSwitch() : Service::Switch() {
    power = new Characteristic::On(false);
    pinMode(BUTTON_PIN, OUTPUT);
    digitalWrite(BUTTON_PIN, LOW);
    pinMode(LED_PIN, INPUT_PULLUP);
  }

  // press only if the PC is in the wrong state and not still reacting to the last press
  boolean update() override {
    pressNeeded = !waiting && power->getNewVal() != pcOn;
    return true;
  }

  void loop() override {
    if (pressNeeded) {
      LOG0("Pressing the power button\n");
      digitalWrite(BUTTON_PIN, HIGH);
      delay(PRESS_TIME);
      digitalWrite(BUTTON_PIN, LOW);
      pressNeeded = false;
      waiting = true;
      pressedAt = millis();
    }

    // the LED blinks during sleep, so the PC only counts as off after a long dark spell
    bool lit = digitalRead(LED_PIN) == LOW;
    if (lit != ledLit) {
      ledLit = lit;
      ledChanged = millis();
    }
    if (ledLit && millis() - ledChanged > LIT_TIME) pcOn = true;
    if (!ledLit && millis() - ledChanged > DARK_TIME) pcOn = false;

    // stop waiting once the PC has reacted or run out of time
    uint32_t limit = power->getVal() ? START_WAIT : SHUTDOWN_WAIT;
    if (power->getVal() == pcOn || millis() - pressedAt > limit) waiting = false;

    // keep the tile in Apple Home matching the real PC
    if (!waiting && power->getVal() != pcOn) {
      LOG0("The PC is now %s\n", pcOn ? "on" : "off");
      power->setVal(pcOn);
    }
  }
};

void setup() {
  Serial.begin(115200);

  // restart the board by itself if it ever hangs
  homeSpan.enableWatchdog(20);
  homeSpan.begin(Category::Switches, "Desktop");

  SPAN_ACCESSORY();
  new PowerSwitch();
}

void loop() {
  homeSpan.poll();
}
