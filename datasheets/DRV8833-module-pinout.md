\# DRV8833 Motor Driver - Moduleaansluitingen



\## Omschrijving



De DRV8833 is een dubbele H-brug die gebruikt wordt

voor het onafhankelijk aansturen van de twee DC-motoren

van de LineFollower.



\## Technische specificaties



| Parameter | Waarde |

|---|---|

| Fabrikant IC | Texas Instruments |

| Type volgens elektrisch schema | DRV8833PW |

| Voedingsspanning IC | 2,7 - 10,8 V DC |

| Continue uitgangsstroom IC (PW) | 500 mA per H-brug bij 5 V en 25 °C |

| Piekstroom IC | 2 A per H-brug |

| Aantal H-bruggen | 2 |

| Aansturing | Digitaal en PWM |

| Aantal DC-motoren | 2 |

| Beveiliging | Overstroom, kortsluiting, onderspanning en overtemperatuur |



\## Aansluitingen volgens het elektrisch schema



| Aansluiting | Type | Functie |

|---|---|---|

| VCC | Voeding | Positieve voedingsspanning |

| GND | Voeding | Gemeenschappelijke massa |

| IN1 | Ingang | Stuursignaal motor A |

| IN2 | Ingang | Stuursignaal motor A |

| IN3 | Ingang | Stuursignaal motor B |

| IN4 | Ingang | Stuursignaal motor B |

| OUT1 | Uitgang | Aansluiting motor A |

| OUT2 | Uitgang | Aansluiting motor A |

| OUT3 | Uitgang | Aansluiting motor B |

| OUT4 | Uitgang | Aansluiting motor B |

| SLEEP | Ingang | LOW: slaapstand, HIGH: actief |

| FAULT | Uitgang | Actief laag foutsignaal |



\## Toepassing in de LineFollower



De ESP32-S3 stuurt de DRV8833 aan met digitale

signalen en PWM-signalen. Hierdoor kunnen de snelheid

en draairichting van beide motoren onafhankelijk

geregeld worden.



\## Bronvermelding



\- \[Officiële datasheet](DRV8833.pdf)

\- \[Texas Instruments - DRV8833](https://www.ti.com/product/DRV8833)

\- Elektrisch schema van de LineFollower.



De aansluitingen zijn gebaseerd op het elektrisch

schema. De fysieke pinvolgorde en maximale stroom

van de volledige module zijn niet geverifieerd.

