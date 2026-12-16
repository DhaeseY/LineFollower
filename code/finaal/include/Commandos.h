#pragma once
#include "Robot.h"

// Tekstcommando's via USB en Bluetooth (SerialCommands).
namespace Commandos {
void begin(Robot& robot);
void verwerk();      // oproepen in loop()
bool debugAan();
}
