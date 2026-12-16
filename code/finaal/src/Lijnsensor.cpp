#include "Lijnsensor.h"

void Lijnsensor::begin() {
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);   // grootste ingangsbereik
  wisKalibratie();
}

void Lijnsensor::lees() {
  for (int i = 0; i < N; i++) waarde[i] = analogRead(Config::SENSOR_PINS[i]);
}

void Lijnsensor::wisKalibratie() {
  for (int i = 0; i < N; i++) {
    laagste[i] = 4095;
    hoogste[i] = 0;
  }
}

void Lijnsensor::kalibreer() {
  lees();
  for (int i = 0; i < N; i++) {
    laagste[i] = min(laagste[i], waarde[i]);
    hoogste[i] = max(hoogste[i], waarde[i]);
  }
}

bool Lijnsensor::gekalibreerd() const {
  for (int i = 0; i < N; i++) {
    if (hoogste[i] - laagste[i] < Config::MIN_CONTRAST) return false;
  }
  return true;
}

// Zwaartepunt van de genormaliseerde waarden (0 = ondergrond, 1000 = zwarte lijn).
bool Lijnsensor::positie(float& pos) const {
  // Zonder kalibratie (hardwaretest): vergelijk de sensoren onderling
  bool ijk = gekalibreerd();
  int min8 = 4095, max8 = 0;
  for (int i = 0; i < N; i++) {
    min8 = min(min8, waarde[i]);
    max8 = max(max8, waarde[i]);
  }
  if (!ijk && max8 - min8 < Config::MIN_CONTRAST) return false;

  int sterkste = 0;
  float som = 0, gewogen = 0;
  for (int i = 0; i < N; i++) {
    int laag = ijk ? laagste[i] : min8;
    int hoog = ijk ? hoogste[i] : max8;
    int norm = constrain((waarde[i] - laag) * 1000 / (hoog - laag), 0, 1000);
    sterkste = max(sterkste, norm);
    if (norm < Config::RUIS) continue;
    som += norm;
    gewogen += (float)norm * i;
  }
  if (sterkste < Config::LIJN_DREMPEL) return false;
  pos = gewogen / som - (N - 1) / 2.0f;
  return true;
}
