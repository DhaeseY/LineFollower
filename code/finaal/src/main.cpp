// LineFollower: finale code. Instellingen staan in include/config.h.
#include <Arduino.h>

#include "Commandos.h"
#include "Communicatie.h"
#include "Drukknop.h"
#include "Instellingen.h"
#include "Robot.h"
#include "config.h"

Robot robot;

void testLed(int pin) {
  digitalWrite(pin, HIGH);
  delay(500);
  digitalWrite(pin, LOW);
}

void setup() {
  Serial.setTxBufferSize(2048);   // zodat berichten de regeling niet ophouden
  Serial.begin(115200);
  pinMode(Config::PIN_LED_FAULT, OUTPUT);
  pinMode(Config::PIN_LED_BUSY, OUTPUT);
  testLed(Config::PIN_LED_FAULT);
  testLed(Config::PIN_LED_BUSY);

  uit.println(instellingen.laad() ? "Bewaarde instellingen geladen." : "Standaardinstellingen geladen.");
  if (Config::BLUETOOTH) {
    ble.begin(Config::BLE_NAAM);
    uit.printf("Bluetooth actief als '%s'\n", Config::BLE_NAAM);
  }
  Commandos::begin(robot);
  robot.begin();
  Drukknop::begin(Config::PIN_START);
}

void loop() {
  if (Drukknop::ingedrukt()) robot.knop();
  Commandos::verwerk();
  robot.verwerk();
  ble.verwerk();

  // Enkel in stilstand, zodat de uitvoer de regeling niet vertraagt
  static uint32_t vorigeDebug = 0;
  if (Commandos::debugAan() && robot.stilstand() && millis() - vorigeDebug >= Config::DEBUG_MS) {
    vorigeDebug = millis();
    robot.toonSensoren();
  }
}
