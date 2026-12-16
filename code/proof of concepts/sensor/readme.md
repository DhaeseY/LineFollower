# Sensoren proof of concept

minimale hard- en software die aantoont dat minimaal 6 sensoren onafhankelijk van elkaar kunnen uitgelezen worden (geen calibratie, normalisatie of interpolatie). Hierbij moet een zo groot mogelijk bereik van de AD converter benut worden (indien van toepassing)


### schema
![schema sensoren](schema.svg)

De aansluitingen zijn dezelfde als in het [volledige schema](../../../technische%20tekeningen/elektronisch/LineFollower%20Elektrisch.pdf), zodat deze code ook op de afgewerkte robot draait.

### code
[src/main.cpp](src/main.cpp), een PlatformIO-project. De code leest alle 8 sensoren van de QTR-8A apart uit en toont elke 250 ms de ruwe waarden. De regel `bereik` toont per sensor de laagste en hoogste waarde sinds het opstarten.

Om het bereik van de AD-converter zo goed mogelijk te benutten, werkt hij met 12 bit (0 tot 4095) en met de hoogste verzwakking (11 dB). Dat geeft het grootste ingangsbereik.

### stappenplan
1. Bouw de schakeling volgens het schema.
2. Open deze map in VS Code met PlatformIO, klik op **Upload** en open de **Serial Monitor** (115200 baud).
3. Houd de sensor ongeveer 3 mm boven een wit blad. Alle waarden zijn laag.
4. Schuif een zwarte lijn onder de sensor door. Telkens stijgt enkel de waarde van de sensor(en) boven de lijn.
5. Bekijk de regel `bereik`: hoe groter het verschil tussen laagste en hoogste, hoe beter de lijn te onderscheiden is.

### aandachtspunten
- Voed de QTR-8A met 3,3 V en niet met 5 V. De uitgangen gaan tot aan de voedingsspanning.
- Met 11 dB verzwakking meet de ESP32-S3 tot ongeveer 3,1 V. Een spanning daarboven geeft de maximumwaarde 4095.
- GPIO15 tot GPIO18 horen bij ADC2. Die is niet betrouwbaar te gebruiken als wifi actief is.
