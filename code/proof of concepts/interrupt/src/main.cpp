// Proof of concept interrupt: start/stop-knop met een hardware-interrupt.
// Elke druk wisselt tussen gestart (Busy-LED aan) en gestopt (Busy-LED uit).
#include <Arduino.h>

constexpr int PIN_KNOP = 45;       // knop naar GND, interne pull-up
constexpr int PIN_LED_BUSY = 8;
constexpr uint32_t DENDER_MS = 20;

volatile bool flank = false;       // gezet door de interrupt
volatile uint32_t flankTijd = 0;

// De interrupt doet zo weinig mogelijk: enkel onthouden dat en wanneer er een flank was
void IRAM_ATTR knopInterrupt() {
  flank = true;
  flankTijd = millis();
}

// Geeft een keer true per druk. Na de laatste flank moet de knop 20 ms later nog ingedrukt zijn:
// zo tellen denderen, loslaten en korte stoorpulsen niet mee.
bool knopIngedrukt() {
  if (!flank || millis() - flankTijd < DENDER_MS) return false;
  flank = false;
  return digitalRead(PIN_KNOP) == LOW;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED_BUSY, OUTPUT);
  pinMode(PIN_KNOP, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_KNOP), knopInterrupt, FALLING);
  Serial.println("Druk op de start/stop-knop");
}

void loop() {
  static bool gestart = false;
  static uint32_t aantal = 0;

  if (knopIngedrukt()) {
    gestart = !gestart;
    aantal++;
    digitalWrite(PIN_LED_BUSY, gestart);
    Serial.printf("druk %u: %s\n", (unsigned)aantal, gestart ? "gestart" : "gestopt");
  }
}
