# Spiekbriefje testdag

Alles op de gsm: wifi **linefollower** (wachtwoord `lijnvolger2026`), pagina **http://192.168.4.1**. Meer uitleg: [gebruiksaanwijzing](gebruiksaanwijzing/readme.md).

## Vanavond
- [ ] Beide batterijen volladen (Imax B3, balansstekker, in de LiPo-bag)
- [ ] Robot aan, gsm op wifi **linefollower**, pagina 192.168.4.1 opent, batterij ±8,4 V
- [ ] Laptop, USB-kabel, reservebatterij, lader en zwarte tape mee

## Op de baan: kalibreren (tab Kalibratie)
- [ ] Alle sensoren op zwart: **Zwart meten**
- [ ] Alle sensoren op wit papier: **Wit meten**
- [ ] Lijn onder het midden (sensor 4-5): **Lijn meten**
- [ ] Balkjes bovenaan: op de lijn **1-2 balkjes hoog**, de rest laag. Opzij schuiven: het balkje schuift mee. Naast de lijn: alles laag.

## Rondetijden (automatisch)
- [ ] Kruispunten tellen: hoeveel keer rijdt hij per ronde over een kruispunt? **1 kruispunt (een 8) = 2** (standaard). Parcours 3 heeft er meer: tel ze en zet `kruisronde` op dat aantal (tab Parameters of `set kruisronde 4`).
- Klok start bij het eerste kruispunt na START. Tab Rijden, **Rondetijden**: laatste 8 rondes met snelheid, kp, kd en batterij. **Kopieer** = alles naar het klembord om te noteren, **Wis** (2x tikken) = opnieuw.
- Terminal: `rondes` (tabel), `rondes wis`.
- Bovenaan **Robot is herstart (reden: brownout)**: batterij bijna leeg of los contact, batterij wisselen.

## Eerst 3 toeren (zonder dit telt niks)
- [ ] Tab Rijden: **snelheid 2** (snelheid 1 enkel als 2 twijfelt: in de simulatie neemt 1 op parcours 3 soms een kruispunt verkeerd), schakelaar **Leerstand UIT**
- [ ] START, **3 volle toeren** zonder fout
- [ ] Laten noteren door de docent

## Daarna sneller
- [ ] **Snelheid 3**, 3 toeren, laten noteren
- Een preset zet ALLES (kp, kd, snelheden). Eigen bijstelling houden: gebruik **Sneller +10 %** (verandert enkel de snelheden).
- De eerste 40 cm na START rijdt hij altijd op bochtsnelheid (veilig vertrekken vlak voor een bocht).
- [ ] Daarna enkel nog **Sneller +10 %** per stap (kp/kd blijven staan), telkens 3 toeren
- [ ] Van de baan of lijn kwijt: **1 stap terug** (of Trager −10 %) en dat laten noteren

| Stap | bocht / recht (m/s) | sim parcours 1 |
|---|---|---|
| 1 | 0,30 / 0,40 | 0,34 m/s |
| 2 | 0,45 / 0,65 | 0,51 m/s |
| 3 | 0,55 / 0,90 | 0,62 m/s |

(Simulatie met cyclus 2 ms, zoals de echte robot. Alle stappen, ook 3 x Sneller +10 % vanaf 3 (= ±0,82 m/s): 3 toeren op parcours 1, 2 en 3, ook met een slordig gebouwde robot. De 4e keer +10 % (±0,9 m/s) vloog de slordige robot er soms uit.)

## Sneller worden: Autotune (aanrader)
- [ ] Parameter **baanlengte** = echte lengte uit de pdf: p1 **4.144**, p2 **4.018**, p3 **6.396** (dan kloppen m/s en punten)
- [ ] Schakelaar **Autotune AAN** (leerstand gaat dan vanzelf uit), START en laten rijden
- [ ] Foutloze ronde: +3 % sneller, kp/kd stelt hij mee bij. Uit de bocht gedreven: kp +5 %. Slingert meer: kd +8 %.
- [ ] Lijn kwijt: hij gaat terug naar de laatste goede snelheid + kp/kd en wordt nooit meer zo snel. Gewoon terugzetten en START.
- [ ] "telfout ... niet geteld" = een kruispunt verkeerd gezien; die ronde telt niet mee (ook niet voor autotune).

## Leerstand (enkel parcours 1; op parcours 2 vindt hij de kaart niet en wordt hij niet sneller)
- [ ] Snelste stap kiezen die 3 toeren foutloos haalde
- [ ] Schakelaar **Leerstand AAN**, START, minstens **2 rondes** laten verkennen zonder ingrijpen
- [ ] Na de stop de keuze op de gsm beantwoorden: **Bewaren** (rit was goed) of **Hij deed het fout**
- [ ] Doet hij raar: terminal `kaart wis`, of leerstand weer uit

## Noodplan
| Probleem | Doen |
|---|---|
| vliegt uit de bocht | **Trager −10 %** of 1 stap terug |
| ziet de lijn slecht, stopt met "lijn kwijt" | opnieuw kalibreren (zwart, wit, Lijn meten) |
| rijdt raar na veel wijzigen | tab Parameters: **Standaardwaarden** (= snelheid 1, kalibratie blijft) |
| pagina laadt niet | mobiele data uit, zelf 192.168.4.1 intikken, robot uit en aan |
| firmware kapot | laptop op wifi linefollower, in `code/`: `.\upload.ps1 finaal -Wifi` |
| batterij te laag (led oranje) | reservebatterij |
| "STOP: rekentijd ... > 2x cyclustijd" of "LET OP: rekentijd" bij START | `set cycle 2000` (START wordt nooit geweigerd). Gemeten 7/12: rekentijd ±1900 µs, daarom staat cycle op de robot op 2000. Na `reset` opnieuw `set cycle 2000` doen! |
| geen rondetijden | rijdt hij over een kruispunt, dan toont de pagina kort "kruispunt"; `kruisronde` juist (niet 0)? |

## Punten
- **3 toeren = verplicht**, anders telt niks.
- Snelheid ±0,5 m/s ≈ 1 punt, ±0,8 m/s ≈ 5 punten, ±1,0 m/s ≈ 9 punten (max 20).
- Schoolrecord: **0,97 m/s**.
