# Finale code

Sketch: [linefollower/linefollower.ino](linefollower/linefollower.ino). Compileert voor de ESP32-S3 (82 % flash, 34 % RAM). Uploaden: `.\upload.ps1 finaal -Monitor` vanuit de map `code`, of zonder USB: `.\upload.ps1 finaal -Wifi`.

```
arduino-cli compile --fqbn esp32:esp32:esp32s3 --library code/lib/lf_core --library code/lib/lf_esp32 code/finaal/linefollower
arduino-cli upload  --fqbn esp32:esp32:esp32s3 -p COM5 code/finaal/linefollower
```

## Wat zit erin
- **Sensoren** ([lf_sensor.h](../lib/lf_core/src/lf_sensor.h)): elke cyclus meten met IR-leds aan én uit (omgevingslicht weg), kalibratie per sensor, normalisatie 0..1000, **achtergrondfilter** (mediaan van de 8 sensoren = papierkleur, wordt afgetrokken; overgeslagen als bijna alles zwart is), lijndrempel 250. Lijnpositie = zwaartepunt van de zwarte groep die het dichtst bij de vorige positie ligt (±1 mm). Lijn kwijt -> draai naar de laatste kant.
- **Kruispunten**: een zwarte groep van 4 of meer sensoren breed (of 7 van de 8 zwart) is een dwarslijn. Dan houdt hij de vorige positie (rechtdoor), en de eerste 30 ms daarna gelooft hij enkel een lijn binnen 8 mm van de vorige positie.
- **Regeling** ([lf_control.h](../lib/lf_core/src/lf_control.h)): PID op de lijnpositie met een **dode zone van ±2 mm**, boost op rechte stukken, meteen remmen bij een bocht (op fout én afgeleide), het **binnenwiel rijdt nooit achteruit**, PI-snelheidsregeling per wiel met de encoders, batterijcompensatie.
- **Leerstand** ([lf_kaart.h](../lib/lf_core/src/lf_kaart.h), `set leer 1`, standaard uit): baankaart via de encoders, ronde herkennen, positie op de kaart, snelheid per stuk plannen en na elke ronde bijleren. Uitleg: [ontwerpkeuzes](../../ontwerpkeuzes/regelaar-en-leerstand.md) en [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md#leerstand-baankaart).
- **Veiligheid**: stopt als de lijn 0,5 s kwijt is (`STOP: lijn kwijt`), de batterij onder `vbatmin` zakt (`STOP: batterij leeg`) of de rekentijd 3 cycli na elkaar meer dan 2x de cyclustijd is (`STOP: rekentijd 2345 us > 2x cyclustijd 1000 us`; bij START enkel een waarschuwing, START wordt nooit geweigerd). De rekentijd = meten, rekenen en motoren sturen; webserver, commando's en logging tellen niet mee. Elke STOP gaat naar USB, de wifi-terminal en de webpagina. Motoren uit (STBY laag) in stilstand.
- **Reset**: bij het opstarten `RESET: opgestart, reden: <reden>` (aanzetten, resetknop, software, crash, watchdog, brownout). De reden staat ook in `status`, in de welkomstregel van de wifi-terminal en in de status-json (`rst`, `up` = uptime in s): de webpagina toont dan **Robot is herstart (reden: ...)**.
- **Rondetijden** (`set kruisronde`, standaard 2, 0 = uit): elke stijgende flank van `kruispunt` (min. 0,3 s na de vorige) is een doorgang. De eerste doorgang na START start de klok, elke `kruisronde` doorgangen = 1 ronde: `RONDE 3: 12.345 s  5.20 m  0.42 m/s` (lengte via de encoders). De laatste 20 rondes staan in RAM met vbocht, vrecht, kp, ki, kd en vbat. Los van de leerstand.
- **Communicatie**: zelfde commando's via USB, wifi-terminal (netwerk *linefollower*, TCP 192.168.4.1:23) en de [bedieningspagina](../web/readme.md) op http://192.168.4.1.
- **Opslag**: elke `set` en elke kalibratie wordt meteen bewaard in het flashgeheugen (tijdens het rijden: zodra de robot stopt). Bij het opstarten worden de laatste instellingen geladen. `reset` zet de standaardwaarden terug en laat de kalibratie staan.
- **Cyclus**: vaste regelcyclus (`set cycle`, standaard 1000 µs); `debug` toont de cyclustijd en de langste rekentijd.
- **Statusled**: groen = rijden, rood = stil, blauw = kalibreren, oranje = batterij laag.
- Standaardparameters = snelheid 1 van de webpagina (0,30 / 0,40 m/s, getest op de echte robot). De snellere presets staan in de [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md#snelheid-kiezen).

## Commando's
| Commando | Wat |
|---|---|
| `help` | lijst |
| `start` / `stop` | rijden / stoppen (ook met de knop) |
| `get` / `get kp` | parameters tonen |
| `set kp 0.03` | parameter zetten (zie `get` voor alle namen) |
| `save` / `load` / `reset` | bewaren (gebeurt ook automatisch) / terughalen / standaardwaarden (kalibratie blijft) |
| `debug` | cyclustijd + langste rekentijd sinds de vorige `debug` |
| `debug all` | alle waarden en tussenresultaten van de laatste cyclus: kalibratie wit/zwart, ADC aan/uit, reflectie, genormaliseerd, geïnterpoleerde positie, error, PID-output dv, kp/ki/kd, v_doel, wieldoelen, gemeten wielsnelheden, duty L/R, vbat, cyclustijd, rekentijd |
| `debug all on` / `debug all off` | hetzelfde als CSV om de 100 ms (eerst een kopregel en de kalibratie als `#`-regel); `debug off` zet alles uit |
| `rondes` | rondetijden: tabel met nr, tijd, lengte, gem. snelheid, vbocht, vrecht, kp, ki, kd, vbat (laatste 20) en de beste |
| `rondes wis` / `rondes csv` | rondetijden wissen / als CSV (gebruikt door de webpagina) |
| `invert sensor` / `motorl` / `motorr` / `encl` / `encr` | richting omkeren zonder te hersolderen (wordt bewaard); `invert` alleen toont de toestand |
| `cal` ... `cal stop` | kalibreren: robot met de hand over de lijn heen en weer schuiven |
| `calibrate black` / `calibrate white` | kalibreren: alle sensoren op zwart / op wit (gemiddelde van 64 metingen) |
| `calibrate line` | lijn onder het midden: meet hoe donker de lijn is t.o.v. wit (na `calibrate white`) |
| `kaart` | leerstand: fase, positie zeker of niet, rondelengte, rondes, laatste/vorige/beste rondetijd, grip, topsnelheid |
| `kaart wis` | kaart vergeten, volgende rit = verkenning |
| `kaart goed` / `kaart fout` | na een rit met leerstand: geleerde behouden / rit niet laten meetellen (knoppen **Bewaren** / **Hij deed het fout** op de gsm) |
| `sensors` | ruwe waarden (aan/uit), reflectie, genormaliseerd, positie, kruispunt |
| `status` | batterij, positie, wielsnelheden, encodertellers, langste cyclus, rekentijd, uptime, resetreden |
| `motor l 0.3 500` | motortest: links, duty 0,3, 500 ms |
| `set debug on` / `debug on` | elke 20 ms: `t, positie, v_doel, v_links, v_rechts, duty_l, duty_r, vbat` (CSV, ook voor de simulatie) |

Status-json (`/api/status`), nieuw: `lt` laatste rondetijd, `lb` beste, `ln` aantal rondes, `msg` + `mn` laatste STOP-melding en volgnummer, `up` uptime (s), `rst` resetreden.

Parameters van de leerstand: `leer` (0/1), `arem` (remvertraging, m/s²), `leerstap` (sneller per foutloze ronde), `leermax` (plafond, m/s). Alle parameters met grenzen en uitleg: [lf_params.h](../lib/lf_core/src/lf_params.h).

## Testen per bouwstap (zie [instructable](../../instructable/readme.md))
| Stap | Test met deze firmware |
|---|---|
| 7 ESP32 | `status`: vbat klopt met de multimeter (±0,1 V) |
| 8 H-brug | `motor l 0.3 500` en `motor r 0.3 500` |
| 9 motoren + encoders | `motor l 0.3 1000`: het linkerwiel draait vooruit en de encoderteller links stijgt. Fout? `invert motorl` of `invert encl` (rechts: `motorr`, `encr`) |
| 10 sensor | `sensors`: `refl` hoog op wit, laag op zwart, per sensor. Reageert de verkeerde kant? `invert sensor`. Dan `calibrate black`, `calibrate white`, `calibrate line` |
| 11 knop | knop indrukken: `START` / `STOP` en de led wisselt |
| rijden | snelheid 1 op de gsm, 3 toeren; daarna stap voor stap hoger (zie [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md#snelheid-verhogen-stap-voor-stap)) |
