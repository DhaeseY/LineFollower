# LineFollower

<img src="images/MainReadMePicture.png" alt="LineFollower" width="500"/>

## specificaties

microcontroller: ESP32-S3-WROOM-1 N16R8 op een breakout board

motoren: GA12-N20 6 V, 1000 RPM

H-brug: DRV8833 H-Bridge Module

sensor: Pololu QTR-8A (8 analoge IR-sensoren)

batterijen: 2× LiPo 3,7 V CS-CWE700SL in serie (7,4 V)

draadloze communicatie: Bluetooth LE (ingebouwd in de ESP32-S3)

afstand sensor - motoren: _nog te meten_

gewicht: _nog te meten_

snelheid: _nog te meten_

## documentatie

- [Instructable](instructable/readme.md): de robot bouwen
- [Gebruiksaanwijzing](gebruiksaanwijzing/readme.md): bediening, kalibratie en Bluetooth-commando's
- [Bill of materials](bill%20of%20materials/readme.md): onderdelen en prijzen
- [Technische tekeningen](technische%20tekeningen): elektrisch schema, assemblage en 3D-printbestanden
- [Finale code](code/finaal/readme.md): firmware (PlatformIO)
- [Basisprogramma](code/basis/readme.md): parameters, EEPROM, interrupt en Bluetooth
- [Proofs of concept](code/proof%20of%20concepts/readme.md): [H-brug](code/proof%20of%20concepts/hbridge/readme.md), [sensoren](code/proof%20of%20concepts/sensor/readme.md), [interrupt](code/proof%20of%20concepts/interrupt/readme.md) en [draadloze communicatie](code/proof%20of%20concepts/wireless%20communication/readme.md)

## foto en video

- [foto van de robot](images/PictureOfRobot.png)
- [video parcours 1](images/ParcoursLineFolower.mp4)
- [video parcours 2](images/ParcoursLineFolower2.mp4)
