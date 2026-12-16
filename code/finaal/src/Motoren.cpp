#include "Motoren.h"

#include "Instellingen.h"
#include "config.h"

namespace {
// PWM-kanaal per ingang: IN1, IN2, IN3, IN4
constexpr int PINNEN[] = {Config::PIN_IN1, Config::PIN_IN2, Config::PIN_IN3, Config::PIN_IN4};
constexpr int LINKS = 0, RECHTS = 2;   // eerste kanaal van elke motor
bool actief = false;

// Slow decay (datasheet DRV8833): een ingang blijft hoog, de andere krijgt de geinverteerde PWM.
void zetMotor(int kanaal, int snelheid, bool omgekeerd) {
  snelheid = constrain(snelheid, -255, 255);
  if (omgekeerd) snelheid = -snelheid;
  int sturing = 0;
  if (snelheid != 0) {
    int laagste = (int)instellingen.minpwm;   // onder deze sturing staat de motor stil: overslaan
    sturing = laagste + abs(snelheid) * (255 - laagste) / 255;
  }
  ledcWrite(kanaal, snelheid >= 0 ? 255 : 255 - sturing);
  ledcWrite(kanaal + 1, snelheid >= 0 ? 255 - sturing : 255);
}
}  // namespace

void Motoren::begin() {
  pinMode(Config::PIN_SLEEP, OUTPUT);
  digitalWrite(Config::PIN_SLEEP, LOW);
  pinMode(Config::PIN_FAULT, INPUT_PULLUP);
  for (int kanaal = 0; kanaal < 4; kanaal++) {
    ledcSetup(kanaal, Config::PWM_FREQ, 8);
    ledcAttachPin(PINNEN[kanaal], kanaal);
    ledcWrite(kanaal, 0);
  }
}

void Motoren::aan() {
  digitalWrite(Config::PIN_SLEEP, HIGH);
  if (!actief) delay(2);   // de driver heeft tot 1 ms nodig om wakker te worden
  actief = true;
}

void Motoren::uit() {
  for (int kanaal = 0; kanaal < 4; kanaal++) ledcWrite(kanaal, 0);
  digitalWrite(Config::PIN_SLEEP, LOW);
  actief = false;
}

void Motoren::rij(int links, int rechts) {
  zetMotor(LINKS, links, Config::INVERT_LEFT);
  zetMotor(RECHTS, rechts, Config::INVERT_RIGHT);
}

bool Motoren::fout() { return actief && digitalRead(Config::PIN_FAULT) == LOW; }
