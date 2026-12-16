#include "Drukknop.h"

#include <Arduino.h>

namespace {
constexpr uint32_t DENDER_MS = 20;
int knopPin = -1;
volatile bool flank = false;
volatile uint32_t flankTijd = 0;

void IRAM_ATTR bijFlank() {
  flank = true;
  flankTijd = millis();
}
}  // namespace

void Drukknop::begin(int pin) {
  knopPin = pin;
  pinMode(pin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(pin), bijFlank, FALLING);
}

// 20 ms na de laatste flank moet de knop nog ingedrukt zijn: denderen, loslaten en
// korte stoorpulsen tellen zo niet mee.
bool Drukknop::ingedrukt() {
  if (!flank || millis() - flankTijd < DENDER_MS) return false;
  flank = false;
  return digitalRead(knopPin) == LOW;
}
