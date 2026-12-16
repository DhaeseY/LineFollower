#pragma once
#include <Arduino.h>

// Alle vaste instellingen van de linefollower.
namespace Config {

// --- pinnen (zie technische tekeningen/elektronisch/LineFollower Elektrisch.pdf) ---
constexpr int PIN_IN1 = 41, PIN_IN2 = 40;   // motor A (links)
constexpr int PIN_IN3 = 39, PIN_IN4 = 38;   // motor B (rechts)
constexpr int PIN_SLEEP = 42;               // nSLEEP: hoog = driver actief
constexpr int PIN_FAULT = 1;                // nFAULT: open drain, laag = fout
constexpr int PIN_START = 45;               // strapping-pin: nooit een externe pull-up plaatsen
constexpr int PIN_LED_FAULT = 46;           // strapping-pin: nooit een externe pull-up plaatsen
constexpr int PIN_LED_BUSY = 8;

// LED1 ... LED8 van de QTR-8A, van links naar rechts. Draai de volgorde om als 'pos' omgekeerd is.
constexpr int AANTAL_SENSOREN = 8;
constexpr int SENSOR_PINS[AANTAL_SENSOREN] = {18, 17, 16, 15, 7, 6, 5, 4};

// --- werking ---
constexpr bool HARDWARE_TEST = false;   // true = motortest in plaats van rijden
constexpr bool BLUETOOTH = true;
constexpr const char* BLE_NAAM = "LineFollower";
constexpr bool INVERT_LEFT = false;     // true als de motor achteruit draait in plaats van vooruit
constexpr bool INVERT_RIGHT = false;

// --- standaardwaarden, aan te passen met 'set <naam> <waarde>' en te bewaren met 'save' ---
constexpr float SPEED = 100;         // basissnelheid, 0 ... 255
constexpr float KP = 20, KI = 0, KD = 0;
constexpr float MAX_CORRECTION = 200;
constexpr float SEARCH_SPEED = 120;  // draaisnelheid als de lijn kwijt is
constexpr float LOST_MS = 500;       // zo lang zoeken voor de robot stopt
constexpr float MIN_PWM = 40;        // laagste sturing waarbij de motoren draaien
constexpr float CAL_SPEED = 80;
constexpr float CAL_MS = 3000;
constexpr float LOOP_MS = 5;         // regelperiode

// --- detectie van de lijn ---
constexpr int MIN_CONTRAST = 300;     // minimaal verschil wit/zwart per sensor (ruwe ADC-waarde, 0 ... 4095)
constexpr int RUIS = 100;             // genormaliseerde waarden (0 ... 1000) hieronder tellen niet mee
constexpr int LIJN_DREMPEL = 300;     // minstens een sensor moet hierboven zitten

// --- overige ---
constexpr int PWM_FREQ = 20000;       // Hz, boven het hoorbare bereik
constexpr int TEST_SPEED = 150;       // snelheid in de hardwaretest
constexpr uint32_t DEBUG_MS = 250;
}  // namespace Config
