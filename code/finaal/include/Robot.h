#pragma once
#include "Lijnsensor.h"
#include "Pid.h"

// Toestanden van de robot: stilstand -> kalibreren -> stilstand -> rijden -> stilstand.
// Een fout van de motordriver leidt altijd naar FOUT.
class Robot {
 public:
  void begin();
  void verwerk();       // oproepen in loop()

  void knop();          // START-knop
  void start();
  void stop();
  void kalibreer();

  bool stilstand() const { return toestand == Toestand::STILSTAND; }
  void toonSensoren();

 private:
  enum class Toestand { STILSTAND, KALIBREREN, RIJDEN, TESTEN, FOUT };
  Toestand toestand = Toestand::STILSTAND;
  uint32_t sinds = 0;         // begin van de huidige toestand (ms)
  Lijnsensor sensor;
  Pid pid;
  uint32_t vorigeRegeling = 0;   // us
  uint32_t laatstGezien = 0;     // ms
  float laatstePos = 0;
  int testStap = -1;

  void ga(Toestand nieuw);
  void stuurKalibratie();
  void regel();
  void test();
};
