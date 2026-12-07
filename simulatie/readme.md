# Simulatie

De robot rijdt virtueel op **parcours 1** of **parcours 3**, met **exact dezelfde regelcode als de ESP32** (`code/lib/lf_core`).
Zo kunnen we PID, snelheidsprofiel en de leerstand afstellen en ontwerpkeuzes testen voordat de robot op de echte baan staat.

![simulatie](resultaat_tune.png)

## Hoe het werkt (software-in-the-loop)

| Deel | Wat | Bestand |
|---|---|---|
| Baan | parcours1.svg of parcours3.svg -> zwart/wit-raster van 0,5 mm (gecachet in `baan_<naam>.npz`) | [baan.py](baan.py) |
| Sensoren | 8 x QRE1113, 9,525 mm uit elkaar, 98,7 mm voor de as, meetvlek r = 2 mm, ruis, elke sensor andere gevoeligheid | [sim.py](sim.py) |
| Regelaar | de firmwarecode zelf, gecompileerd tot `lf_sim.dll` en aangeroepen via ctypes (ook de leerstand: `lf_kaart_info`, `lf_kaart_run`) | [lf_sim_api.cpp](lf_sim_api.cpp) |
| Robot | 2 DC-motoren (2,51 m/s onbelast @ 6 V, 0,8 N blokkeerkracht), massa + gewichtsverdeling uit de [tekening](../technische%20tekeningen/mechanisch/readme.md), grip mu = 0,9, zijdelings slippen | [sim.py](sim.py) |
| Encoders | 280 tellen per wieltoer, snelheid over 10 ms (zoals de firmware) | [sim.py](sim.py) |
| Tuner | 700 willekeurige parametersets + verfijnen, parallel; robuust: 3 runs met ruis en -6/0/+6 % motorverschil | [sim.py](sim.py) |
| Meerdere rondes + leerstand | rijdt rondes na elkaar met de echte kaartcode: verkennen, plannen, leren; toont per ronde de tijd (door de simulatie gemeten én door de robot zelf), de grootste afwijking en de geleerde grip/topsnelheid | [sim_kaart.py](sim_kaart.py) |
| Presets | de 5 snelheidsstappen van de webpagina, zonder leerstand, 3 rondes op parcours 1 en 3 | [sim_presets.py](sim_presets.py) |
| Unit tests | 140 testen op sensorverwerking (ook schuine dwarslijnen, test 4b), parameters en regelaar | [test_core.cpp](test_core.cpp) |

De parcoursen komen uit de PDF's van de docent. [parcours/pdf_naar_svg.py](../parcours/pdf_naar_svg.py) zet een PDF om naar de SVG die de simulatie inleest (zie [parcours](../parcours/readme.md)).

## Gebruiken
Vereist: [uv](https://docs.astral.sh/uv/) (installeert zelf numpy, scipy, matplotlib, svgpathtools en de C++-compiler `ziglang`).
```
cd simulatie
uv run --no-project --with numpy,scipy,matplotlib,svgpathtools,ziglang python sim.py                 # 1 ronde (parcours 3)
uv run --no-project --with numpy,scipy,matplotlib,svgpathtools,ziglang python sim.py set kp=0.03 vrecht=1.5
uv run --no-project --with numpy,scipy,matplotlib,svgpathtools,ziglang python sim.py tune            # ±5 min
uv run --no-project --with numpy,scipy,matplotlib,svgpathtools,ziglang python sim_kaart.py 8 0 parcours1   # [rondes] [seed] [parcours1|parcours3]
uv run --no-project --with numpy,scipy,matplotlib,svgpathtools,ziglang python sim_presets.py
uv run --no-project --with ziglang python -m ziglang c++ -std=c++17 -w -o test_core.exe test_core.cpp -I ../code/lib/lf_core/src
test_core.exe
```
Resultaat van de tuner: [resultaat_tune.md](resultaat_tune.md) - die `set`-commando's kan je zo op de robot typen (niet getest op de echte robot; die rijdt veiliger met de presets).

## Resultaten (simulatie, niet gemeten)
Gemiddelde snelheid over 3 rondes per snelheidsstap van de webpagina, zonder leerstand:

| Stap | parcours 1 | parcours 3 |
|---|---|---|
| 1 | 0,34 m/s | 0,34 m/s |
| 2 | 0,51 m/s | 0,50 m/s |
| 3 | 0,62 m/s | 0,61 m/s |
| 4 | 0,73 m/s | |
| 5 | 0,84 m/s | |

Leerstand, vertrekkend van stap 1: parcours 1 van 12,5 s naar 9,3 s per ronde, parcours 3 van 19,6 s naar 14,2 s, met de lijn nooit verder dan 31 mm van het midden. De rondetijd die de robot zelf meet, komt overeen met die van de simulatie (9,59 s tegenover 9,58 s).

De echte robot kan trager zijn of zich anders gedragen: de grip van de banden en het verschil tussen de motoren zijn geschat.

## Wat de simulatie ons al leerde
1. **Bochten bepalen de rondetijd, niet de topsnelheid.** Parcours 3 is ±7,0 m (twee metingen: afgelegde weg van de sensor 6,97 m, lijnoppervlak/15 mm zonder startvak 6,7 m; de eerdere schatting van 7,8 m was te hoog) en zit vol bochten van r ≈ 100 mm. Daar is de grens √(mu·g·r) ≈ 0,94 m/s. Sneller kan enkel met meer grip (zachtere banden, zuigventilator) of door bochten te kennen (leerstand, zie onder).
2. **Een P-regeling alleen haalt de bochten niet**: aan 1 m/s in r = 100 mm moeten de wielen 0,5 m/s verschillen. Met enkel P vraagt dat ±47 mm fout, meer dan de sensorbalk (±33 mm). Daarom zit er een D-term in en een remlogica op de afgeleide van de fout. De I-term uit de tuner staat op de echte robot op 0: die gaf windup (wegdrijven).
3. **Lijnpositie: zwaartepunt i.p.v. parabool.** De lijn (15 mm) is breder dan de sensorafstand (9,5 mm). Een parabool gaf tot 5,3 mm fout, het zwaartepunt 1,1 mm (unit test).
4. **Gewichtsverdeling**: met de caster op 34 mm stond maar 37 % van het gewicht op de aandrijfwielen (±3 m/s² grip). Caster naar 84 mm -> 73 %.
5. **Encodersnelheid** moet over meerdere cycli gemeten worden: 1 tel = 0,36 mm, bij 1 ms cyclus is dat 0,36 m/s per tel. De firmware middelt over 10 ms.
6. **Kruispunten schuin nemen.** Op parcours 1 sloeg de robot in 1 op 3 doorgangen 90° af op een kruispunt. Bij een schuin genomen dwarslijn groeide de zwarte vlek eerst naar één kant, het zwaartepunt schoof mee, en die foute positie werd net voor de kruispuntherkenning onthouden. Nu volgt de sensorcode de zwarte groep die het dichtst bij de vorige positie ligt en herkent hij een dwarslijn aan de breedte van de groep.
7. **Rondes herkennen.** Parcours 3 is een dubbele lus: een halve ronde lijkt op een volledige. Het bochtenpatroon wordt daarom vergeleken over een venster van minstens 1,5 keer de vermoedelijke ronde.

## Volgende stap
- Model ijken met echte metingen: `set debug on` geeft elke 20 ms positie, snelheden en duty. Motorconstante en grip aanpassen tot de simulatie de rit nadoet.
- De leerstand op de echte baan proberen (zie de [gebruiksaanwijzing](../gebruiksaanwijzing/readme.md#leerstand-baankaart)) en de rondetijden vergelijken met de simulatie.
