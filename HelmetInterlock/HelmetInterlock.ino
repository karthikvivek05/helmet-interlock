// Bench demonstrator only. D8 drives an indicator or active-HIGH module input.
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include "Interlock.h"

constexpr byte HEAD = 2, BUCKLE = 3, RELEASE = 8;
Interlock gate;
hd44780_I2Cexp lcd;
bool displayReady;

void report(const __FlashStringHelper *top, const __FlashStringHelper *bottom) {
  Serial.println(top);
  Serial.println(bottom);
  if (displayReady) {
    lcd.clear();
    lcd.print(top);
    lcd.setCursor(0, 1);
    lcd.print(bottom);
  }
}

void setup() {
  digitalWrite(RELEASE, LOW);
  pinMode(RELEASE, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(HEAD, INPUT_PULLUP);
  pinMode(BUCKLE, INPUT_PULLUP);
  Serial.begin(9600);
  Wire.begin();
  Wire.setWireTimeout(3000, true);
  displayReady = lcd.begin(16, 2) == 0;
}

void loop() {
  static int previous = -1;
  const bool head = digitalRead(HEAD) == LOW;
  const bool buckle = digitalRead(BUCKLE) == LOW;
  const Interlock::State state = gate.update(millis(), head, buckle);
  const bool pulse = state == Interlock::PULSING;
  digitalWrite(RELEASE, pulse);
  digitalWrite(LED_BUILTIN, pulse);
  // Keep serial and I2C operations out of the pulse interval.
  if (pulse || state == previous) return;
  previous = state;
  switch (state) {
    case Interlock::CHECK_OPEN: report(F("Remove helmet"), F("Unclip buckle")); break;
    case Interlock::WAITING: report(F("Wear helmet"), F("Fasten buckle")); break;
    case Interlock::VERIFYING: report(F("Checking fit"), F("Hold still")); break;
    case Interlock::DONE: report(F("Pulse sent"), F("Check latch")); break;
    case Interlock::INTERRUPTED: report(F("Pulse stopped"), F("Inspect & reset")); break;
    default: break;
  }
}
