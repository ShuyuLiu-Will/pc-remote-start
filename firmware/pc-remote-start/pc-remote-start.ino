#include "HomeSpan.h"

#if CONFIG_IDF_TARGET_ESP32C3
// pins on the circuit board
const int BUTTON_PIN = 4;
const int RESET_PIN = 5;
const int LED_PIN = 6;
const int LED_MODE = INPUT;
const int STATUS_PIN = 7;
const int SETUP_PIN = 9;

// true adds a second switch that presses the reset button
const bool RESET_SWITCH = false;
#else
// pins on the breadboard
const int BUTTON_PIN = 26;
const int LED_PIN = 27;
const int LED_MODE = INPUT_PULLUP;
#endif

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
    pinMode(LED_PIN, LED_MODE);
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

#if CONFIG_IDF_TARGET_ESP32C3
struct ResetSwitch : Service::Switch {
  SpanCharacteristic *power;
  bool pressNeeded = false;

  ResetSwitch() : Service::Switch() {
    power = new Characteristic::On(false);
    new Characteristic::ConfiguredName("Restart");
  }

  boolean update() override {
    pressNeeded = power->getNewVal();
    return true;
  }

  void loop() override {
    if (pressNeeded) {
      LOG0("Pressing the reset button\n");
      digitalWrite(RESET_PIN, HIGH);
      delay(PRESS_TIME);
      digitalWrite(RESET_PIN, LOW);
      pressNeeded = false;
    }

    // jump back to off, like a real button
    if (power->getVal() && power->timeVal() > 1000) power->setVal(false);
  }
};
#endif

void setup() {
  Serial.begin(115200);

  // restart the board by itself if it ever hangs
  homeSpan.enableWatchdog(20);

#if CONFIG_IDF_TARGET_ESP32C3
  pinMode(RESET_PIN, OUTPUT);
  digitalWrite(RESET_PIN, LOW);

  // without Wi-Fi details, the board opens its own network so a phone can set it up
  homeSpan.setStatusPin(STATUS_PIN);
  homeSpan.setControlPin(SETUP_PIN);
  homeSpan.setApSSID("PC Remote Start");
  homeSpan.enableAutoStartAP();
#endif

  homeSpan.begin(Category::Switches, "Desktop");

  SPAN_ACCESSORY();
  new PowerSwitch();
#if CONFIG_IDF_TARGET_ESP32C3
  if (RESET_SWITCH) new ResetSwitch();
#endif
}

void loop() {
  homeSpan.poll();
}
