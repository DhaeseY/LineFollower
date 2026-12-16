#pragma once

// Instellingen die tijdens het rijden aanpasbaar zijn. Na 'save' blijven ze bewaard in het flashgeheugen.
struct Instellingen {
  float speed, kp, ki, kd, maxcorr, search, lost, minpwm, calspeed, caltime, loop;

  void standaard();
  bool laad();             // false = niets (geldigs) bewaard, dan gelden de standaardwaarden
  bool bewaar() const;
};

struct Parameter {
  const char* naam;
  float Instellingen::*veld;
  float standaard, min, max;
  const char* uitleg;
};

constexpr int AANTAL_PARAMETERS = 11;
extern const Parameter PARAMETERS[AANTAL_PARAMETERS];
extern Instellingen instellingen;
