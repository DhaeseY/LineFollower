# draadloze communicatie proof of concept
minimale hard- en software waarmee aangetoond wordt dat duplex kan gecommuniceerd worden tussen de microcontroller en een smartphone, gebruik makend van de app Serial Bluetooth Terminal

### schema
![schema draadloze communicatie](schema.svg)

### code
[src/main.cpp](src/main.cpp), een PlatformIO-project. De ESP32-S3 biedt de Nordic UART Service (NUS) aan. Die werkt als een seriële verbinding over Bluetooth LE.

### configuratie
| Instelling | Waarde |
|---|---|
| naam | `LineFollower` |
| type | Bluetooth Low Energy (BLE) |
| service | `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` (Nordic UART Service) |
| smartphone → ESP32 | `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` (write) |
| ESP32 → smartphone | `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` (notify) |
| seriële monitor | 115200 baud |

### opmerkingen
- De ESP32-S3 ondersteunt enkel Bluetooth LE. Een programma dat klassieke Bluetooth via een COM-poort nodig heeft (bv. PuTTY) werkt dus niet.
- Koppelen via de Bluetooth-instellingen van de smartphone is niet nodig. Verbind rechtstreeks vanuit de app.
- Een BLE-pakket bevat standaard maximaal 20 bytes tekst. De code splitst langere berichten op.
- Er kan maar één toestel tegelijk verbonden zijn. Zolang er een verbinding is, is `LineFollower` niet zichtbaar voor andere toestellen.

### gebruiksaanwijzing
1. Open deze map in VS Code met PlatformIO, klik op **Upload** en open de **Serial Monitor** (115200 baud). Er verschijnt `Bluetooth LE actief als 'LineFollower'`.
2. Open **Serial Bluetooth Terminal** (Android), zoek bij **Bluetooth LE** naar `LineFollower` en verbind. De monitor toont `smartphone verbonden`.
3. Verstuur een tekst vanuit de app. Hij verschijnt in de seriële monitor en de app krijgt `ontvangen: ...` terug.
4. Typ een tekst in de seriële monitor en druk op Enter. Hij verschijnt in de app.

Werken stap 3 en 4 allebei, dan is de communicatie duplex.
