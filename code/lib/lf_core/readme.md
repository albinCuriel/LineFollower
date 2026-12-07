# lf_core

De regelkern van de linefollower, in gewone C++ zonder Arduino. Daardoor draait **dezelfde code** op de ESP32 en in de [simulatie](../../../simulatie/readme.md) op de pc.

| Bestand | Inhoud |
|---|---|
| [lf_params.h](src/lf_params.h) | alle instelbare parameters met standaardwaarde, grenzen en uitleg (tabel `PARAM_DEFS`); nieuwe velden altijd achteraan, zodat bewaarde instellingen bruikbaar blijven |
| [lf_sensor.h](src/lf_sensor.h) | reflectie met leds aan/uit, kalibratie (wit/zwart per sensor), normalisatie 0..1000, achtergrondfilter (`trek_achtergrond_af`: mediaan = papier aftrekken), zwarte groepen, zwaartepunt, lijn kwijt, kruispunt |
| [lf_control.h](src/lf_control.h) | regelaar: PID op de lijnpositie (dode zone ±2 mm) -> snelheidsverschil; snelheidsprofiel (boost/remmen) of het plan van de kaart; binnenwiel nooit achteruit; per wiel voorwaartse sturing + PI op de encodersnelheid; batterijcompensatie |
| [lf_kaart.h](src/lf_kaart.h) | leerstand (klasse `Kaart`): baan opmeten met de encoders (kromming per 2 cm), ronde herkennen, positie op de kaart zoeken en bijstellen, snelheid per stuk plannen, leren na elke ronde |
| [lf_cmd.h](src/lf_cmd.h) | commando's `set <naam> <waarde>` / `get [naam]` |
| [lf_core.h](src/lf_core.h) | alles in één include |

## Signaalverloop
```
ADC (leds uit) - ADC (leds aan) = reflectie       -> kalibratie + normalisatie -> zwart 0..1000 per sensor
mediaan van de 8 sensoren (papier) aftrekken      -> enkel de lijn blijft over (achtergrond = 1)
zwarte groep dicht bij de vorige positie          -> zwaartepunt -> lijnpositie (mm, + = links)
groep >= 4 sensoren breed                         -> kruispunt: vorige positie houden
PID(positie), dode zone +-2 mm                    -> snelheidsverschil dv (m/s), begrensd op v
profiel: rechtdoor -> boost, bocht -> remmen      -> basissnelheid v (m/s)
  (leer = 1 en kaart bekend: v = plan van de kaart; lijn aan de rand of kwijt -> toch v_bocht)
v_links = v - dv, v_rechts = v + dv               -> per wiel: duty = v / (v_per_volt * Vbat) + PI(encoder)
```

## Leerstand in het kort (`lf_kaart.h`)
| Functie | Wat |
|---|---|
| `start()` / `wis()` | begin van een rit (kaart blijft, positie opnieuw zoeken) / alles vergeten |
| `stap()` | elke cyclus: dead reckoning met de encoders, nieuwe cel van 2 cm, geplande snelheid teruggeven (-1 = geen plan) |
| `zoek_ronde()` | terug bij de start (positie + richting) én hetzelfde bochtenpatroon (genormaliseerde kruiscorrelatie, venster minstens 1,5× de vermoedelijke ronde) én de route ligt over de vorige |
| `maak_kaart()` / `plan()` | kaart gladstrijken, v = √(grip/κ) per cel, achterwaartse pass voor de remzones (`arem`) |
| `bijstellen()` / `globaal_zoeken()` | positie elke 0,5 m bijstellen met de laatste meter / over de hele kaart zoeken na een start of als hij de weg kwijt is |
| `ronde_klaar()` / `leer()` | rondetijd vergelijken met vorige en beste, trager waar het misging, sneller na een foutloze ronde, terug naar de beste na een slechte |

Getest met [simulatie/test_core.cpp](../../../simulatie/test_core.cpp) (140 testen) en met meerdere rondes in [simulatie/sim_kaart.py](../../../simulatie/sim_kaart.py).
