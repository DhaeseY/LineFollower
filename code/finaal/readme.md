# finale code

De firmware van de linefollower, een PlatformIO-project voor de ESP32-S3. Open deze map in VS Code met de extensie PlatformIO IDE en klik op **Upload**. De bediening, de commando's en het afstellen staan in de [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md), de eerste hardwaretest in de [instructable](../../instructable/readme.md).

### werking
1. **Kalibreren**: de robot draait heen en weer over de lijn en onthoudt per sensor de laagste en hoogste waarde.
2. **Positie bepalen**: elke sensorwaarde wordt omgerekend naar 0 (ondergrond) tot 1000 (lijn). Het zwaartepunt van de 8 waarden geeft de positie van de lijn: van -3,5 (links) over 0 (midden) tot +3,5 (rechts).
3. **Regelen**: een PID-regelaar zet de positie om in een stuurcorrectie. Het linkerwiel krijgt `speed + correctie`, het rechterwiel `speed - correctie`. Dat gebeurt standaard elke 5 ms.
4. **Lijn kwijt**: de robot draait naar de kant waar hij de lijn het laatst zag en stopt als hij ze niet op tijd terugvindt.

### opbouw
| Bestand | Taak |
|---|---|
| [include/config.h](include/config.h) | pinnen, vaste instellingen en standaardwaarden |
| [src/main.cpp](src/main.cpp) | opstarten en hoofdlus |
| [src/Robot.cpp](src/Robot.cpp) | toestanden: stilstand, kalibreren, rijden, testen en fout |
| [src/Lijnsensor.cpp](src/Lijnsensor.cpp) | QTR-8A uitlezen, kalibreren en positie berekenen |
| [include/Pid.h](include/Pid.h) | PID-regelaar |
| [src/Motoren.cpp](src/Motoren.cpp) | DRV8833 aansturen met PWM |
| [src/Commandos.cpp](src/Commandos.cpp) | tekstcommando's (bibliotheek SerialCommands) |
| [src/Instellingen.cpp](src/Instellingen.cpp) | instellingen bewaren in het flashgeheugen |
| [src/Communicatie.cpp](src/Communicatie.cpp) | Bluetooth LE en gezamenlijke uitvoer naar USB en Bluetooth |
| [src/Drukknop.cpp](src/Drukknop.cpp) | START-knop met interrupt |

### schema
Zie het [volledige elektrische schema](../../technische%20tekeningen/elektronisch/LineFollower%20Elektrisch.pdf).
