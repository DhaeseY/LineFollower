#pragma once

// Start/stop-knop met een hardware-interrupt (knop naar GND, interne pull-up).
namespace Drukknop {
void begin(int pin);
bool ingedrukt();   // een keer true per druk
}
