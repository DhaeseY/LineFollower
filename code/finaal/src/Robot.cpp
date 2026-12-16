#include "Robot.h"

#include "Communicatie.h"
#include "Instellingen.h"
#include "Motoren.h"

void Robot::begin() {
  sensor.begin();
  Motoren::begin();
  if (Config::HARDWARE_TEST) {
    uit.println("Hardwaretest: druk op START om de motoren te testen.");
  } else {
    uit.println("Plaats de robot boven de lijn en druk op START om te kalibreren.");
  }
}

void Robot::ga(Toestand nieuw) {
  toestand = nieuw;
  sinds = millis();
  bool beweegt = nieuw != Toestand::STILSTAND && nieuw != Toestand::FOUT;
  if (beweegt) {
    Motoren::aan();
  } else {
    Motoren::uit();
  }
  digitalWrite(Config::PIN_LED_BUSY, beweegt);
  digitalWrite(Config::PIN_LED_FAULT, nieuw == Toestand::FOUT);
}

void Robot::knop() {
  if (toestand == Toestand::FOUT) {
    stop();
    uit.println("Fout gewist. Druk op START om verder te gaan.");
  } else if (stilstand()) {
    start();
  } else {
    stop();
  }
}

void Robot::start() {
  if (toestand == Toestand::FOUT) {
    uit.println("De motordriver meldde een fout. Wis die eerst met START of 'stop'.");
  } else if (!stilstand()) {
    uit.println("De robot is al bezig.");
  } else if (Config::HARDWARE_TEST) {
    testStap = -1;
    ga(Toestand::TESTEN);
  } else if (!sensor.gekalibreerd()) {
    kalibreer();
  } else {
    pid.reset();
    laatstePos = 0;
    ga(Toestand::RIJDEN);
    laatstGezien = millis();
    vorigeRegeling = micros();
    uit.println("Rijden.");
  }
}

void Robot::stop() {
  ga(Toestand::STILSTAND);
  uit.println("Gestopt.");
}

void Robot::kalibreer() {
  if (Config::HARDWARE_TEST) {
    uit.println("Kalibreren kan niet in de hardwaretest.");
  } else if (!stilstand()) {
    uit.println("Stop de robot eerst.");
  } else {
    sensor.wisKalibratie();
    ga(Toestand::KALIBREREN);
    uit.println("Kalibreren...");
  }
}

void Robot::verwerk() {
  if (Motoren::fout()) {
    ga(Toestand::FOUT);
    uit.println("Fout in de motordriver (nFAULT). Motoren uitgeschakeld.");
  }
  switch (toestand) {
    case Toestand::KALIBREREN: stuurKalibratie(); break;
    case Toestand::RIJDEN: regel(); break;
    case Toestand::TESTEN: test(); break;
    default: break;
  }
}

// Draait een kwart van de tijd naar rechts, de helft naar links en weer een kwart naar rechts.
// Zo ziet elke sensor de lijn en eindigt de robot ongeveer waar hij begon.
void Robot::stuurKalibratie() {
  uint32_t verstreken = millis() - sinds;
  uint32_t duur = (uint32_t)instellingen.caltime;
  if (verstreken >= duur) {
    bool gelukt = sensor.gekalibreerd();
    ga(Toestand::STILSTAND);
    if (gelukt) {
      uit.println("Kalibratie OK. Druk op START om te rijden.");
    } else {
      sensor.wisKalibratie();
      uit.println("Kalibratie mislukt: te weinig contrast");
    }
    return;
  }
  sensor.kalibreer();
  digitalWrite(Config::PIN_LED_BUSY, (verstreken / 150) % 2 == 0);
  bool naarRechts = verstreken < duur / 4 || verstreken >= duur * 3 / 4;
  int snelheid = (int)instellingen.calspeed;
  Motoren::rij(naarRechts ? snelheid : -snelheid, naarRechts ? -snelheid : snelheid);
}

void Robot::regel() {
  uint32_t nu = micros();
  uint32_t verstreken = nu - vorigeRegeling;
  if (verstreken < instellingen.loop * 1000) return;
  vorigeRegeling = nu;

  sensor.lees();
  float pos;
  if (!sensor.positie(pos)) {
    // Lijn kwijt: draai naar de kant waar ze het laatst te zien was
    if (millis() - laatstGezien >= (uint32_t)instellingen.lost) {
      ga(Toestand::STILSTAND);
      uit.println("Lijn kwijt, gestopt. Zet de robot op de lijn en druk op START.");
      return;
    }
    pid.reset();
    int snelheid = laatstePos >= 0 ? (int)instellingen.search : -(int)instellingen.search;
    Motoren::rij(snelheid, -snelheid);
    return;
  }

  laatstGezien = millis();
  laatstePos = pos;
  // Lijn rechts (pos > 0): links sneller en rechts trager, dus de robot draait naar rechts
  float correctie = pid.bereken(pos, verstreken / 1e6f, instellingen.kp, instellingen.ki, instellingen.kd,
                                instellingen.maxcorr);
  Motoren::rij(instellingen.speed + correctie, instellingen.speed - correctie);
}

// Motor A, motor B en dan beide samen, telkens 2 s met 0,5 s pauze ertussen.
void Robot::test() {
  struct Stap {
    const char* tekst;
    int links, rechts;
    uint32_t duur;
  };
  constexpr int V = Config::TEST_SPEED;
  static const Stap STAPPEN[] = {
      {"Motor A (links) vooruit", V, 0, 2000},    {nullptr, 0, 0, 500},
      {"Motor A (links) achteruit", -V, 0, 2000}, {nullptr, 0, 0, 500},
      {"Motor B (rechts) vooruit", 0, V, 2000},   {nullptr, 0, 0, 500},
      {"Motor B (rechts) achteruit", 0, -V, 2000}, {nullptr, 0, 0, 500},
      {"Beide motoren vooruit", V, V, 2000},
  };
  constexpr int AANTAL = sizeof(STAPPEN) / sizeof(STAPPEN[0]);

  if (testStap >= 0 && millis() - sinds < STAPPEN[testStap].duur) return;
  testStap++;
  sinds = millis();
  if (testStap >= AANTAL) {
    ga(Toestand::STILSTAND);
    uit.println("Test klaar.");
    return;
  }
  if (STAPPEN[testStap].tekst) uit.println(STAPPEN[testStap].tekst);
  Motoren::rij(STAPPEN[testStap].links, STAPPEN[testStap].rechts);
}

void Robot::toonSensoren() {
  sensor.lees();
  uit.printf("START: %s  nFAULT: %s  ", digitalRead(Config::PIN_START) == LOW ? "in" : "los",
             digitalRead(Config::PIN_FAULT) == LOW ? "laag" : "ok");
  for (int i = 0; i < Config::AANTAL_SENSOREN; i++) uit.printf("%4d ", sensor.ruw(i));
  float pos;
  if (sensor.positie(pos)) {
    uit.printf(" pos: %.2f\n", pos);
  } else {
    uit.println(" pos: --");
  }
}
