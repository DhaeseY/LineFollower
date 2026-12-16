// Proof of concept H-brug (DRV8833): twee motoren onafhankelijk en traploos regelen.
// Commando's in de seriele monitor (115200 baud):
//   a 120    motor A (links)  vooruit op 120   (-255 ... 255, negatief = achteruit)
//   b -80    motor B (rechts) achteruit op 80
//   demo     beide motoren traploos versnellen, in tegengestelde richting
//   stop     beide motoren stoppen
#include <Arduino.h>

// Pinnen zoals in het schema van de linefollower
constexpr int PIN_IN1 = 41, PIN_IN2 = 40;   // motor A (links)
constexpr int PIN_IN3 = 39, PIN_IN4 = 38;   // motor B (rechts)
constexpr int PIN_SLEEP = 42;               // nSLEEP: hoog = driver actief
constexpr int PIN_FAULT = 1;                // nFAULT: open drain, laag = fout

constexpr int PWM_FREQ = 20000;             // boven het hoorbare bereik
constexpr int PWM_BITS = 8;                 // duty 0 ... 255

// Elke ingang heeft een eigen PWM-kanaal
constexpr int KANAAL_A1 = 0, KANAAL_A2 = 1, KANAAL_B1 = 2, KANAAL_B2 = 3;

// Slow decay (datasheet DRV8833): een ingang blijft hoog, de andere krijgt de geinverteerde PWM.
// Snelheid 0 geeft twee hoge ingangen = remmen.
void zetMotor(int kanaal1, int kanaal2, int snelheid) {
  snelheid = constrain(snelheid, -255, 255);
  ledcWrite(kanaal1, snelheid >= 0 ? 255 : 255 + snelheid);
  ledcWrite(kanaal2, snelheid >= 0 ? 255 - snelheid : 255);
}

void motorA(int snelheid) { zetMotor(KANAAL_A1, KANAAL_A2, snelheid); }
void motorB(int snelheid) { zetMotor(KANAAL_B1, KANAAL_B2, snelheid); }

// Loopt traploos 0 -> 255 -> 0 -> -255 -> 0; motor B draait telkens omgekeerd aan motor A
void demo() {
  Serial.println("demo gestart");
  for (int stap = 0; stap < 4 * 255; stap++) {
    int snelheid = stap < 255 ? stap : stap < 3 * 255 ? 2 * 255 - stap : stap - 4 * 255;
    motorA(snelheid);
    motorB(-snelheid);
    delay(8);
  }
  motorA(0);
  motorB(0);
  Serial.println("demo klaar");
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);

  const int pinnen[] = {PIN_IN1, PIN_IN2, PIN_IN3, PIN_IN4};
  for (int kanaal = 0; kanaal < 4; kanaal++) {
    ledcSetup(kanaal, PWM_FREQ, PWM_BITS);
    ledcAttachPin(pinnen[kanaal], kanaal);
  }
  motorA(0);
  motorB(0);

  pinMode(PIN_FAULT, INPUT_PULLUP);
  pinMode(PIN_SLEEP, OUTPUT);
  digitalWrite(PIN_SLEEP, HIGH);
  delay(2);   // de driver heeft tot 1 ms nodig om wakker te worden

  Serial.println("H-brug test: a <snelheid>, b <snelheid>, demo, stop");
}

void loop() {
  static bool vorigeFout = false;
  bool fout = digitalRead(PIN_FAULT) == LOW;
  if (fout != vorigeFout) Serial.println(fout ? "DRV8833 meldt een fout (nFAULT laag)" : "DRV8833 ok");
  vorigeFout = fout;

  if (!Serial.available()) return;
  String regel = Serial.readStringUntil('\n');
  regel.trim();
  if (regel.isEmpty()) return;

  int snelheid = constrain((int)regel.substring(1).toInt(), -255, 255);
  if (regel == "stop") {
    motorA(0);
    motorB(0);
    Serial.println("gestopt");
  } else if (regel == "demo") {
    demo();
  } else if (regel.startsWith("a ")) {
    motorA(snelheid);
    Serial.printf("motor A: %d\n", snelheid);
  } else if (regel.startsWith("b ")) {
    motorB(snelheid);
    Serial.printf("motor B: %d\n", snelheid);
  } else {
    Serial.println("onbekend commando, gebruik: a <snelheid>, b <snelheid>, demo, stop");
  }
}
