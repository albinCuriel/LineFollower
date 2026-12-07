# H-Bridge proof of concept

minimale hard- & software + stappenplan dat aantoont dat 2 motoren onafhankelijk van elkaar kunnen draaien, en (traploos) regelbaar zijn in snelheid en draairichting.

### hardware
![deelschema](deelschema_hbridge.png)

| TB6612FNG | ESP32-S3 / motor |
|---|---|
| PWMA, AIN1, AIN2 | GPIO12, GPIO13, GPIO14 |
| PWMB, BIN1, BIN2 | GPIO15, GPIO16, GPIO17 |
| STBY | GPIO18 |
| AO1/AO2 · BO1/BO2 | motor links · motor rechts |
| VM / VCC | VBAT (2S lipo) / 3V3 |

Volledige bedrading: [draadlijst stap 8 en 9](../../../technische%20tekeningen/elektronisch/bekabelingsplan_draadlijst.md).

### werking
[poc_hbridge.ino](poc_hbridge/poc_hbridge.ino) stuurt PWM op 20 kHz (niet hoorbaar) met een resolutie van 10 bit (0–1023). Het teken van de snelheid bepaalt de draairichting via AIN1/AIN2. Beide motoren versnellen en vertragen traploos (ramp), eerst links, dan rechts, dan samen.

### gebruiksaanwijzing
1. Zet de robot op een doosje: **wielen in de lucht**.
2. Upload `poc_hbridge`, batterij aan, SW1 aan.

### resultaat
- [x] links vooruit en achteruit, traploos (commando `motor l <duty> <ms>`, -1..1)
- [x] rechts vooruit en achteruit, traploos (`motor r <duty> <ms>`)
- [x] beide samen (rijden op de baan; encoders tellen beide positief bij vooruit)
- motor links bleek op IO14 (PWMA) / IO13 (AIN1) / IO12 (AIN2) gesoldeerd: aangepast in `board.h`

> Getest op 7/12/2026 op de gesoldeerde robot met de **finale firmware** (`code/finaal`), via wifi-upload (OTA): de USB-poort is na het solderen niet meer bereikbaar. De finale firmware gebruikt dezelfde pinnen en dezelfde hardwarelaag (`board.h`, `lf_esp32/hw.h`) als deze proof of concept.
