# H-Bridge proof of concept

minimale hard- & software + stappenplan dat aantoont dat 2 motoren onafhankelijk van elkaar kunnen draaien, en (traploos) regelbaar zijn in snelheid en draairichting.


### schema
![schema H-brug](schema.svg)

De aansluitingen zijn dezelfde als in het [volledige schema](../../../technische%20tekeningen/elektronisch/LineFollower%20Elektrisch.pdf), zodat deze code ook op de afgewerkte robot draait.

### code
[src/main.cpp](src/main.cpp), een PlatformIO-project. Elke ingang van de DRV8833 krijgt een eigen PWM-kanaal (20 kHz, 8 bit). Daardoor zijn de snelheid en de draairichting van elke motor apart regelbaar.

### stappenplan
1. Bouw de schakeling volgens het schema en houd de wielen vrij van de tafel.
2. Open deze map in VS Code met PlatformIO en klik op **Upload**.
3. Zet de schakelaar SW1 aan en open de **Serial Monitor** (115200 baud).
4. Typ een commando en druk op Enter:

| Commando | Verwacht resultaat |
|---|---|
| `a 120` | enkel motor A (links) draait vooruit |
| `a -120` | motor A draait achteruit |
| `b 200` | motor B (rechts) draait vooruit, motor A blijft draaien zoals hij draaide |
| `demo` | beide motoren versnellen en vertragen traploos, in tegengestelde richting |
| `stop` | beide motoren stoppen |

### aandachtspunten
- De snelheid gaat van -255 tot 255. Bij een lage waarde overwint de motor zijn wrijving niet en blijft hij stilstaan.
- nSLEEP (GPIO42) moet hoog zijn, anders is de driver uitgeschakeld.
- Verbind de GND van de batterij, de DRV8833 en de ESP32-S3 met elkaar.
- De motoren zijn 6 V-motoren op een batterij van 7,4 V. Laat ze niet langdurig op volle snelheid draaien.
- Meldt de monitor een fout (nFAULT laag)? Controleer dan op kortsluiting, een geblokkeerde motor of een te lage batterijspanning.
