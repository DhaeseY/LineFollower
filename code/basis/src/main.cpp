// Basisprogramma: instelbare parameters (SerialCommands), EEPROM, start/stop via commando of
// interrupt, en draadloze communicatie. Het vaste cyclusritme laat hier de Busy-LED knipperen.
#include <Arduino.h>
#include <EEPROM.h>
#include <SerialCommands.h>

#include "Communicatie.h"
#include "Drukknop.h"

constexpr int PIN_KNOP = 45;
constexpr int PIN_LED_BUSY = 8;
constexpr const char* BLE_NAAM = "LineFollower";

// --- parameters, bewaard in EEPROM -----------------------------------------------------------
constexpr uint32_t GELDIG = 0x42415331;   // herkent eerder bewaarde parameters; wijzig bij een andere indeling
constexpr uint32_t CYCLUS_MIN = 1, CYCLUS_MAX = 10000;

struct Parameters {
  uint32_t geldig = GELDIG;
  uint32_t cyclus = 500;   // ms
  bool debug = false;
} parameters;

void laadParameters() {
  Parameters bewaard;
  EEPROM.get(0, bewaard);
  if (bewaard.geldig == GELDIG && bewaard.cyclus >= CYCLUS_MIN && bewaard.cyclus <= CYCLUS_MAX) parameters = bewaard;
}

void bewaarParameters() {
  EEPROM.put(0, parameters);
  if (!EEPROM.commit()) uit.println("bewaren in EEPROM mislukt");
}

// --- start/stop ------------------------------------------------------------------------------
bool gestart = false;

void zetGestart(bool aan) {
  gestart = aan;
  if (!aan) digitalWrite(PIN_LED_BUSY, LOW);
  uit.println(aan ? "gestart" : "gestopt");
}

// --- commando's ------------------------------------------------------------------------------
void cmdHelp(SerialCommands*) {
  uit.println("help             deze lijst");
  uit.println("show             parameters tonen");
  uit.println("cyclus <ms>      cyclustijd instellen (1 ... 10000)");
  uit.println("debug on|off     debugberichten aan of uit");
  uit.println("start / stop     programma starten of stoppen");
}

void cmdShow(SerialCommands*) {
  uit.printf("cyclus = %u ms\n", (unsigned)parameters.cyclus);
  uit.printf("debug  = %s\n", parameters.debug ? "on" : "off");
  uit.printf("status = %s\n", gestart ? "gestart" : "gestopt");
}

void cmdCyclus(SerialCommands* afzender) {
  const char* tekst = afzender->Next();
  long waarde = tekst ? atol(tekst) : 0;
  if (waarde < (long)CYCLUS_MIN || waarde > (long)CYCLUS_MAX) {
    uit.println("gebruik: cyclus <1 ... 10000>");
    return;
  }
  parameters.cyclus = waarde;
  bewaarParameters();
  cmdShow(afzender);
}

void cmdDebug(SerialCommands* afzender) {
  const char* tekst = afzender->Next();
  bool aan = tekst && strcmp(tekst, "on") == 0;
  if (!aan && !(tekst && strcmp(tekst, "off") == 0)) {
    uit.println("gebruik: debug on|off");
    return;
  }
  parameters.debug = aan;
  bewaarParameters();
  cmdShow(afzender);
}

void cmdStart(SerialCommands*) { zetGestart(true); }
void cmdStop(SerialCommands*) { zetGestart(false); }
void cmdOnbekend(SerialCommands*, const char* commando) { uit.printf("onbekend commando '%s', typ help\n", commando); }

// Een eigen lijst per verbinding: SerialCommands schakelt de commando-objecten zelf aan elkaar
struct Commandolijn {
  Invoer invoer;
  char buffer[64];
  SerialCommands lijn;
  SerialCommand lijst[6] = {{"help", cmdHelp},   {"show", cmdShow},   {"cyclus", cmdCyclus},
                            {"debug", cmdDebug}, {"start", cmdStart}, {"stop", cmdStop}};

  explicit Commandolijn(Stream& bron) : invoer(bron), lijn(&invoer, buffer, sizeof(buffer), "\n", " ") {}
  void begin() {
    for (SerialCommand& commando : lijst) lijn.AddCommand(&commando);
    lijn.SetDefaultHandler(cmdOnbekend);
  }
};

Commandolijn viaUsb(Serial);
Commandolijn viaBle(ble);

// --- programma -------------------------------------------------------------------------------
void cyclus() {
  static bool led = false;
  led = !led;
  digitalWrite(PIN_LED_BUSY, led);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED_BUSY, OUTPUT);
  Drukknop::begin(PIN_KNOP);
  if (!EEPROM.begin(sizeof(Parameters))) Serial.println("EEPROM niet beschikbaar");
  laadParameters();
  ble.begin(BLE_NAAM);
  viaUsb.begin();
  viaBle.begin();
  uit.println("Basisprogramma klaar, typ help");
}

void loop() {
  viaUsb.lijn.ReadSerial();
  viaBle.lijn.ReadSerial();
  ble.verwerk();
  if (Drukknop::ingedrukt()) zetGestart(!gestart);

  static uint32_t vorigeCyclus = 0;
  uint32_t nu = millis();
  if (gestart && nu - vorigeCyclus >= parameters.cyclus) {
    if (parameters.debug) uit.printf("cyclus na %u ms\n", (unsigned)(nu - vorigeCyclus));
    vorigeCyclus = nu;
    cyclus();
  }
}
