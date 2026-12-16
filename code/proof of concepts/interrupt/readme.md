# start/stop interrupt proof of concept
minimale hard- en software die de correcte werking van een start/stop drukknop aantoont, gebruik makend van een hardware interrupt


### schema
![schema start/stop-interrupt](schema.svg)

De aansluitingen zijn dezelfde als in het [volledige schema](../../../technische%20tekeningen/elektronisch/LineFollower%20Elektrisch.pdf), zodat deze code ook op de afgewerkte robot draait.

### code
[src/main.cpp](src/main.cpp), een PlatformIO-project. Een dalende flank op GPIO45 start de interruptroutine. Die onthoudt enkel het tijdstip van de flank. Het hoofdprogramma controleert 20 ms later of de knop nog ingedrukt is en wisselt dan tussen gestart en gestopt.

### stappenplan
1. Bouw de schakeling volgens het schema.
2. Open deze map in VS Code met PlatformIO, klik op **Upload** en open de **Serial Monitor** (115200 baud).
3. Druk op de knop: de Busy-LED gaat aan en de monitor toont `druk 1: gestart`.
4. Druk opnieuw: de LED gaat uit en de monitor toont `druk 2: gestopt`.
5. Druk een tiental keer. De teller moet exact het aantal keer drukken volgen.

### aandachtspunten
- Een drukknop dendert: één druk geeft meerdere flanken. Zonder de controle na 20 ms zou één druk meermaals tellen.
- GPIO45 is een strapping-pin. Plaats er geen externe pull-up op, anders kan de ESP32-S3 niet meer opstarten. De interne pull-up wordt pas na het opstarten ingeschakeld.
