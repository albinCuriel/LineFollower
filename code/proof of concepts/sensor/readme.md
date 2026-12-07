# Sensoren proof of concept

minimale hard- en software die aantoont dat minimaal 6 sensoren onafhankelijk van elkaar kunnen uitgelezen worden (geen calibratie, normalisatie of interpolatie). Hierbij moet een zo groot mogelijk bereik van de AD converter benut worden (indien van toepassing)

### hardware
![deelschema](deelschema_sensor.png)

| QTR-8A | ESP32-S3 |
|---|---|
| OUT1 … OUT8 | GPIO1 … GPIO8 (ADC1) |
| LEDON | GPIO11 |
| VCC / GND | 3V3 / GND |

Soldeer de jumper **3.3V BYPASS** op de QTR-8A dicht. Volledige bedrading: [draadlijst stap 10](../../../technische%20tekeningen/elektronisch/bekabelingsplan_draadlijst.md).

### werking
Elke cyclus meet [poc_sensor.ino](poc_sensor/poc_sensor.ino) alle 8 sensoren twee keer: één keer met de IR-leds aan en één keer met de leds uit. Het verschil is de echte reflectie, zonder zonlicht of tl-licht.
De ADC staat op 12 bit en 11 dB demping (0 tot ±3,1 V). Zo gebruikt de meting het volledige bereik, omdat de QTR ook op 3,3 V werkt.

### gebruiksaanwijzing
1. Upload `poc_sensor` en open de seriële monitor op 115200 baud.
2. Schuif een stuk zwarte tape onder de sensoren.

### resultaat
- [x] elke sensor reageert apart (vinger onder elke sensor: telkens 1 balkje op de gsm)
- [x] wit: lage ADC-waarde met leds aan, zwart: hoge (in de firmware omgerekend naar reflectie = leds uit − leds aan: hoog op wit)

Verwacht volgens de [QTR-8A-handleiding](../../../datasheets/QTR-8A_gebruikershandleiding.pdf) bij 3 mm hoogte (12 bit, verschil leds aan − uit): wit ±100–400, zwart ±2500–3500. Gemeten (3 mm hoogte, reflectie = ADC leds uit − leds aan): wit 2500–3600, zwarte stift ±1600 (59 % van wit).

Lessen uit de test:
- De **3.3V BYPASS-jumper** op de QTR-8A moet dicht: open branden de IR-leds op 3,3 V veel te zwak.
- De fototransistoren zijn traag: na leds aan/uit **400 µs wachten** (80 µs was te kort: sensor 1 las 0). Instelbaar met `set ledwacht`.
- **Inkjet-inkt is onzichtbaar voor IR**: een geprinte zwarte lijn ziet de sensor als wit. Zwarte stift of zwarte tape werkt wel, gekleurde tape niet.
- Op ongelijk papier worden alle sensoren samen donkerder: de firmware trekt daarom de papierkleur (mediaan van de 8 sensoren) af (`set achtergrond 1`).

> Getest op 7/12/2026 op de gesoldeerde robot met de **finale firmware** (`code/finaal`), via wifi-upload (OTA): de USB-poort is na het solderen niet meer bereikbaar. De finale firmware gebruikt dezelfde pinnen en dezelfde hardwarelaag (`board.h`, `lf_esp32/hw.h`) als deze proof of concept.

