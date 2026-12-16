#include "Instellingen.h"

#include <EEPROM.h>

#include "config.h"

using I = Instellingen;
const Parameter PARAMETERS[AANTAL_PARAMETERS] = {
    {"speed", &I::speed, Config::SPEED, 0, 255, "basissnelheid"},
    {"kp", &I::kp, Config::KP, 0, 1000, "P-versterking"},
    {"ki", &I::ki, Config::KI, 0, 1000, "I-versterking"},
    {"kd", &I::kd, Config::KD, 0, 1000, "D-versterking"},
    {"maxcorr", &I::maxcorr, Config::MAX_CORRECTION, 0, 510, "maximale stuurcorrectie"},
    {"search", &I::search, Config::SEARCH_SPEED, 0, 255, "draaisnelheid bij zoeken"},
    {"lost", &I::lost, Config::LOST_MS, 0, 10000, "zoektijd voor stoppen (ms)"},
    {"minpwm", &I::minpwm, Config::MIN_PWM, 0, 255, "minimale motorsturing"},
    {"calspeed", &I::calspeed, Config::CAL_SPEED, 0, 255, "snelheid kalibratie"},
    {"caltime", &I::caltime, Config::CAL_MS, 500, 20000, "duur kalibratie (ms)"},
    {"loop", &I::loop, Config::LOOP_MS, 1, 100, "regelperiode (ms)"},
};

Instellingen instellingen;

namespace {
// Herkent eerder bewaarde instellingen; wijzig dit getal als de struct Instellingen verandert
constexpr uint32_t GELDIG = 0x4C465931;

struct Opslag {
  uint32_t geldig;
  Instellingen waarden;
};

bool openEeprom() {
  static bool open = EEPROM.begin(sizeof(Opslag));
  return open;
}
}  // namespace

void Instellingen::standaard() {
  for (const Parameter& p : PARAMETERS) this->*p.veld = p.standaard;
}

bool Instellingen::laad() {
  standaard();
  if (!openEeprom()) return false;
  Opslag opslag;
  EEPROM.get(0, opslag);
  if (opslag.geldig != GELDIG) return false;
  for (const Parameter& p : PARAMETERS) {
    float waarde = opslag.waarden.*p.veld;
    if (!(waarde >= p.min && waarde <= p.max)) return false;   // ook false bij NaN
  }
  *this = opslag.waarden;
  return true;
}

bool Instellingen::bewaar() const {
  if (!openEeprom()) return false;
  Opslag opslag{GELDIG, *this};
  EEPROM.put(0, opslag);
  return EEPROM.commit();
}
