# basis programma

volgende zaken werken samen in dit template project  

* instelbare parameters mbv. SerialCommands 
  * cyclus tijd
  * debug on/off
  * start/stop
* parameters worden opgeslagen in eeprom geheugen
* start/stop kan ook geactiveerd worden mbv. een externe interrupt
* draadloze communicatie

Met behulp van de cyclus kan je bvb. een knipperende led programmeren.


### gebruik
[src/main.cpp](src/main.cpp) is een PlatformIO-project. Open deze map in VS Code, klik op **Upload** en open de **Serial Monitor** (115200 baud). Dezelfde commando's werken via Bluetooth LE: verbind met `LineFollower` in de app Serial Bluetooth Terminal.

| Commando | Werking |
|---|---|
| `help` | lijst van commando's |
| `show` | parameters en status tonen |
| `cyclus <ms>` | cyclustijd instellen, van 1 tot 10000 ms (standaard 500) |
| `debug on` / `debug off` | bij elke cyclus de gemeten cyclustijd tonen, of niet |
| `start` / `stop` | programma starten of stoppen |

De start/stop-knop doet hetzelfde als `start` en `stop`. Als het programma gestart is, wisselt de Busy-LED elke cyclus tussen aan en uit. De cyclustijd en de debuginstelling worden bij elke wijziging in EEPROM bewaard. De robot start na het inschakelen altijd in stilstand.

### schema
De gebruikte pinnen staan in het [volledige schema](../../technische%20tekeningen/elektronisch/LineFollower%20Elektrisch.pdf): start/stop-knop op GPIO45 en Busy-LED op GPIO8.

### opbouw
- [src/main.cpp](src/main.cpp): parameters, commando's en de cyclus
- [src/Communicatie.cpp](src/Communicatie.cpp): Bluetooth LE als seriële verbinding, en uitvoer naar USB en Bluetooth tegelijk
- [src/Drukknop.cpp](src/Drukknop.cpp): start/stop-knop met interrupt en ontdendering

De ESP32-S3 heeft geen echte EEPROM. De bibliotheek `EEPROM` bewaart de gegevens in het flashgeheugen.
