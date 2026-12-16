// Proof of concept sensoren (QTR-8A): 8 analoge sensoren onafhankelijk uitlezen.
// Toont enkel ruwe waarden: geen kalibratie, normalisatie of interpolatie.
#include <Arduino.h>

// LED1 ... LED8 van de QTR-8A, zoals in het schema van de linefollower
constexpr int SENSOR_PINNEN[] = {18, 17, 16, 15, 7, 6, 5, 4};
constexpr int AANTAL = sizeof(SENSOR_PINNEN) / sizeof(SENSOR_PINNEN[0]);

int laagste[AANTAL], hoogste[AANTAL];   // gemeten sinds het opstarten, toont het gebruikte ADC-bereik

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);          // volle resolutie: 0 ... 4095
  analogSetAttenuation(ADC_11db);    // grootste ingangsbereik van de ADC
  for (int i = 0; i < AANTAL; i++) {
    laagste[i] = 4095;
    hoogste[i] = 0;
  }
}

void loop() {
  Serial.print("waarde:  ");
  for (int i = 0; i < AANTAL; i++) {
    int waarde = analogRead(SENSOR_PINNEN[i]);
    laagste[i] = min(laagste[i], waarde);
    hoogste[i] = max(hoogste[i], waarde);
    Serial.printf("S%d=%4d  ", i + 1, waarde);
  }
  Serial.print("\nbereik:  ");
  for (int i = 0; i < AANTAL; i++) Serial.printf("%4d-%-4d ", laagste[i], hoogste[i]);
  Serial.println("\n");
  delay(250);
}
