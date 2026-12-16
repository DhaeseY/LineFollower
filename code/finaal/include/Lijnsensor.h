#pragma once
#include "config.h"

// QTR-8A: uitlezen, kalibreren en de positie van de lijn berekenen.
class Lijnsensor {
 public:
  void begin();
  void lees();

  void wisKalibratie();
  void kalibreer();              // lees() en per sensor laagste en hoogste waarde bijhouden
  bool gekalibreerd() const;     // true als elke sensor genoeg contrast zag

  // -3,5 = lijn links, 0 = midden, +3,5 = rechts. Geeft false als er geen lijn te zien is.
  bool positie(float& pos) const;
  int ruw(int i) const { return waarde[i]; }

 private:
  static constexpr int N = Config::AANTAL_SENSOREN;
  int waarde[N] = {};
  int laagste[N] = {};
  int hoogste[N] = {};
};
