# Ontwerpkeuzes

Waarom de robot er zo uitziet en welke onderdelen gekozen zijn.

| Bestand | Inhoud |
|---|---|
| [onderdelenkeuze.md](onderdelenkeuze.md) | analyse van vorige jaren, snelheidsberekening en simulatie, keuze per onderdeel met motivatie, pinverdeling, budget, backupplan |
| [microcontroller-vergelijking.md](microcontroller-vergelijking.md) | vergelijking van de mogelijke microcontrollers |
| [regelaar-en-leerstand.md](regelaar-en-leerstand.md) | regelaar (dode zone, binnenwiel niet achteruit, geen I-term, presets), achtergrondfilter, kruispunten en de leerstand met baankaart |

Samengevat: de ESP32-S3 is gekozen omdat debuggen en fijnafstellen via wifi veel sneller gaan: live meetwaarden, instellingen en een rondelog. De backup is de ATmega32U4. Dankzij [code/board.h](../code/board.h) verandert dan enkel de hardwarelaag.

In de software rijdt de robot met een rustige regelaar en vaste snelheidsstappen. Een leerstand die de baan onthoudt en per stuk de snelheid plant, is de weg voorbij ±1 m/s, maar staat standaard uit zodat er altijd een werkend resultaat is.
