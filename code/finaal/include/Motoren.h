#pragma once

// Twee motoren op de DRV8833. Snelheden van -255 (achteruit) tot 255 (vooruit), 0 = remmen.
namespace Motoren {
void begin();
void aan();                          // driver wekken
void uit();                          // uitlopen en driver in slaapstand
void rij(int links, int rechts);
bool fout();                         // true als de driver een fout meldt
}
