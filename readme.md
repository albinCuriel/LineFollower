# LineFollower

Syntheseproject HOGENT Elektromechanica: een snelle linefollower (doel ≥ 1 m/s) met een ESP32-S3. De robot is gebouwd op een gaatjesprint die tegelijk het chassis is (plan B). De eigen print (plan A) wordt enkel ontworpen.

[![compileer firmware](https://github.com/albinCuriel/LineFollower/actions/workflows/compile.yml/badge.svg)](https://github.com/albinCuriel/LineFollower/actions/workflows/compile.yml)

![3D-model linefollower](technische%20tekeningen/mechanisch/3d_iso_voor_links.png)

## specifications

| | |
|---|---|
| microcontroller | ESP32-S3 devkit N16R8 (dual USB-C), backup ATmega32U4 ([waarom](ontwerpkeuzes/onderdelenkeuze.md)) |
| motors | 2× GA12-N20 6V 10:1 (±1500 rpm) met Hall-encoder 7 PPR |
| h-bridge | TB6612FNG (1 module voor beide motoren) |
| sensors | Pololu QTR-8A (8 analoge reflectiesensoren, LEDON) |
| batteries | LiPo 2S 450 mAh 100C (XT30), 3,3 V via een CN3903-buck |
| wireless communication | wifi: eigen netwerk + TCP-terminal (gsm of laptop) |
| distance sensor - motors | 98,7 mm |
| weight | ±123 g (berekend uit de onderdelen, wordt gewogen na de bouw) |
| speed | gemeten op de finale: 3 toeren in 16,99 s op parcours 2 (±0,71 m/s gemiddeld) |
| afmetingen | 150 × 106 × 48 mm (L × B × H, met spoiler) |

## resultaat (finale 7/12/2026)

**20/20** voor de rit: 3 toeren na elkaar in **16,99 s** (parcours 2, 4,018 m per toer = ±0,71 m/s gemiddeld).

| Onderdeel | Status |
|---|---|
| ontwerp, BOM, schema, bekabelingsplan, 3D-model | klaar |
| proof of concepts (H-brug, sensor, interrupt, wifi) | klaar |
| finale code | klaar: 141 unit tests op de regelkern, compileert in de GitHub Action |
| simulatie + PID-afstelling | klaar, zelfde regelcode als de robot |
| bouw op de gaatjesprint (plan B) | klaar, gereden op de finale |
| autotune (sneller worden + gevarenzones) | klaar, gebruikt op de finale |
| plan A (eigen print) | ontworpen: schema, BOM, gerouteerde print als chassis (DRC 0 fouten), gerbers ([kicad_planA](technische%20tekeningen/elektronisch/kicad_planA/readme.md)); niet besteld |

## voor volgende studenten

Deze repo is open zodat je er iets aan hebt. Neem gerust code, simulatie of ideeën over (vermeld waar het vandaan komt). Wat wij zouden doen als we opnieuw begonnen:

**Wat het verschil maakte**
1. **Eén regelkern voor robot én simulatie.** [lf_core](code/lib/lf_core/) is header-only C++ zonder Arduino-code. De firmware en de [simulatie](simulatie/readme.md) gebruiken exact dezelfde bestanden, dus wat in de simulatie werkt, werkt (bijna) op de robot. Zo vind je bugs thuis in plaats van op de testdag.
2. **Bedienen met de gsm, uploaden via wifi.** De robot maakt zijn eigen wifi; op `192.168.4.1` staat een bedieningspagina (start/stop, presets, parameters, rondetijden). Nieuwe firmware gaat er draadloos op (`.\upload.ps1 finaal -Wifi`). Geen USB-kabel nodig op de baan.
3. **Weinig presets, dan +10 %.** Drie snelheden (1, 2, 3) en daarna telkens "Sneller +10 %" is overzichtelijker dan tien presets.
4. **Automatische rondetijden** met de kruispunten (geen stopwatch nodig) en de snelheid van "3 toeren na elkaar" op de gsm, zoals de docent meet.
5. **Autotune met gevarenzones.** Na elke foutloze ronde 3 % sneller; gaat hij uit de baan, dan onthoudt hij *waar* (via de kruispunten en de encoders) en rijdt hij enkel daar trager. Zie [gebruiksaanwijzing](gebruiksaanwijzing/readme.md#autotune-sneller-worden-aanrader).

**Valkuilen waar wij in liepen**
- **Rekentijd meten.** Sensoren lezen met LED aan/uit kost tijd (de fototransistors moeten uitzwingen). Onze cyclus haalde nooit 1 ms maar ±1,9 ms: daarom `set cycle 2000`. Meet het (`status` toont `rekentijd`) in plaats van het te veronderstellen.
- **Snelheid rekenen met de echte baanlengte** (staat in de pdf van het parcours), niet met de encoders: die zaten bij ons 4 tot 10 % ernaast door wielslip en bochten afsnijden. Gebruik de encoderlengte wel om fout getelde rondes te herkennen.
- **Laptop niet op de robot-wifi** terwijl je met de gsm bedient: de gsm werd er traag door.
- **Batterij.** Onder ±7,6 V (2S, in rust) verlies je merkbaar snelheid. Rij je officiële poging met een volle batterij.
- **Start vlak voor een bocht** (parcours 2): de eerste 40 cm rijdt de robot daarom altijd op bochtsnelheid.
- **Leerstand met een baankaart** werkte bij ons op parcours 1, maar herkende parcours 2 niet. De eenvoudigere autotune met gevarenzones was robuuster.
- **Kabelplan.** Een stap-voor-stap kabelplan met gatcoördinaten vond de docent een goed idee, maar onze bedrading was slordig. Plan de draden in een vaste volgorde: kort, evenwijdig, per groep (voeding, motoren, sensoren), met een kleurcode, en zonder kruisingen. Een mooi kabelplan is pas af als de print er ook zo uitziet.

**Snel starten met deze code**
- Pinnen aanpassen in [board.h](code/lib/lf_esp32/src/board.h), compileren en uploaden: zie [code](code/readme.md).
- Eerst kalibreren op de echte baan, dan snelheid 1 en 3 toeren zonder fout: zie [SPIEKBRIEFJE.md](SPIEKBRIEFJE.md).
- Iets aan de regelaar veranderen? Test het eerst in de [simulatie](simulatie/readme.md) (ook met een "slordig gebouwde" robot: `--ruw`) en draai de unit tests.

## inhoud van deze repository

| Map | Inhoud |
|---|---|
| [bill of materials](bill%20of%20materials/readme.md) | onderdelenlijst met prijzen en bestelling |
| [ontwerpkeuzes](ontwerpkeuzes/readme.md) | waarom deze onderdelen, vergelijking van microcontrollers, snelheidsberekening, regelaar en leerstand |
| [technische tekeningen](technische%20tekeningen/readme.md) | elektrisch schema, bekabelingsplan, boormal, 3D-model, samenstellingstekening |
| [instructable](instructable/readme.md) | stappenplan om de robot te bouwen |
| [code](code/readme.md) | proof of concepts, basisprogramma en finale code |
| [simulatie](simulatie/readme.md) | de robot virtueel op parcours 1 en 3, met dezelfde regelcode: PID, snelheidsstappen en leerstand getest |
| [gebruiksaanwijzing](gebruiksaanwijzing/readme.md) | opladen, verbinden, kalibreren, snelheid kiezen, leerstand, problemen oplossen |
| [SPIEKBRIEFJE.md](SPIEKBRIEFJE.md) | afvinklijst voor een testdag op de baan (1 pagina, afdrukbaar) |
| [datasheets](datasheets/readme.md) | datasheets van alle onderdelen |
| [parcours](parcours/readme.md) | testparcours |
| [images](images/readme.md) | foto's |
