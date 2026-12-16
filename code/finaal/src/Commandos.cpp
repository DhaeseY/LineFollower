#include "Commandos.h"

#include <SerialCommands.h>

#include "Communicatie.h"
#include "Instellingen.h"

namespace {
Robot* robot = nullptr;
bool debug = true;

void cmdHelp(SerialCommands*) {
  uit.println("help                 deze lijst");
  uit.println("show                 alle instellingen");
  uit.println("set <naam> <waarde>  instelling wijzigen, bv. set kp 18");
  uit.println("save                 instellingen bewaren");
  uit.println("defaults             standaardwaarden terugzetten");
  uit.println("start / stop         rijden starten of stoppen");
  uit.println("calibrate            opnieuw kalibreren");
  uit.println("sensors              sensorwaarden en positie tonen");
  uit.println("debug on|off         sensorwaarden blijven tonen in stilstand");
}

void cmdShow(SerialCommands*) {
  for (const Parameter& p : PARAMETERS) {
    uit.printf("%-8s = %g  (%g ... %g) %s\n", p.naam, instellingen.*p.veld, p.min, p.max, p.uitleg);
  }
}

void cmdSet(SerialCommands* afzender) {
  const char* naam = afzender->Next();
  const char* tekst = afzender->Next();
  if (!naam || !tekst) {
    uit.println("Gebruik: set <naam> <waarde>");
    return;
  }
  for (const Parameter& p : PARAMETERS) {
    if (strcmp(naam, p.naam) != 0) continue;
    char* einde;
    float waarde = strtof(tekst, &einde);
    if (*einde != '\0' || !(waarde >= p.min && waarde <= p.max)) {
      uit.printf("Ongeldige waarde, kies %g ... %g\n", p.min, p.max);
      return;
    }
    instellingen.*p.veld = waarde;
    uit.printf("%s = %g\n", p.naam, waarde);
    return;
  }
  uit.printf("Onbekende instelling '%s', typ show\n", naam);
}

void cmdSave(SerialCommands*) { uit.println(instellingen.bewaar() ? "Instellingen bewaard." : "Bewaren mislukt."); }

void cmdDefaults(SerialCommands*) {
  instellingen.standaard();
  uit.println("Standaardwaarden teruggezet. Typ save om ze te bewaren.");
}

void cmdDebug(SerialCommands* afzender) {
  const char* tekst = afzender->Next();
  if (tekst && strcmp(tekst, "on") == 0) {
    debug = true;
  } else if (tekst && strcmp(tekst, "off") == 0) {
    debug = false;
  } else {
    uit.println("Gebruik: debug on|off");
    return;
  }
  uit.printf("debug %s\n", debug ? "on" : "off");
}

void cmdStart(SerialCommands*) { robot->start(); }
void cmdStop(SerialCommands*) { robot->stop(); }
void cmdCalibrate(SerialCommands*) { robot->kalibreer(); }
void cmdSensors(SerialCommands*) { robot->toonSensoren(); }
void cmdOnbekend(SerialCommands*, const char* commando) { uit.printf("Onbekend commando '%s', typ help\n", commando); }

// Een eigen lijst per verbinding: SerialCommands schakelt de commando-objecten zelf aan elkaar
struct Commandolijn {
  Invoer invoer;
  char buffer[64];
  SerialCommands lijn;
  SerialCommand lijst[10] = {{"help", cmdHelp},         {"show", cmdShow},   {"set", cmdSet},
                             {"save", cmdSave},         {"defaults", cmdDefaults}, {"start", cmdStart},
                             {"stop", cmdStop},         {"calibrate", cmdCalibrate},
                             {"sensors", cmdSensors},   {"debug", cmdDebug}};

  explicit Commandolijn(Stream& bron) : invoer(bron), lijn(&invoer, buffer, sizeof(buffer), "\n", " ") {}
  void begin() {
    for (SerialCommand& commando : lijst) lijn.AddCommand(&commando);
    lijn.SetDefaultHandler(cmdOnbekend);
  }
};

Commandolijn viaUsb(Serial);
Commandolijn viaBle(ble);
}  // namespace

void Commandos::begin(Robot& r) {
  robot = &r;
  viaUsb.begin();
  viaBle.begin();
}

void Commandos::verwerk() {
  viaUsb.lijn.ReadSerial();
  viaBle.lijn.ReadSerial();
}

bool Commandos::debugAan() { return debug; }
