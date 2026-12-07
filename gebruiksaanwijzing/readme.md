# Gebruiksaanwijzing

Haast? Het [spiekbriefje](../SPIEKBRIEFJE.md) zet de stappen voor een testdag op 1 pagina.

### opladen / vervangen batterijen
- De robot rijdt op een **LiPo 2S 450 mAh** met XT30-stekker, vast met klittenband boven de wielas.
- Wisselen: robot uit (SW1), XT30 lostrekken (aan de stekker, niet aan de draden), andere batterij aansluiten. Er is een reservebatterij.
- Opladen met de **Imax B3**: steek **enkel de witte balansstekker** (JST-XH, 3 pinnen) in de 2S-aansluiting van de lader. De lader balanceert zelf (±1 A, ±30 min vanaf leeg).
- Laad op in de **LiPo-bag**, op een onbrandbare ondergrond, en nooit zonder toezicht.
- Spanning: vol = 8,4 V, nominaal 7,4 V. **Stop met rijden onder 6,6 V** (de robot meet dit zelf via GPIO9). Onder 6,0 V raakt de batterij beschadigd.
- Een opgezwollen of beschadigde batterij niet meer gebruiken of laden.

### USB en batterij: nooit tegelijk
De buck voedt de ESP32 via de 3V3-pin. Zit de USB-kabel erin terwijl de robot aan staat (SW1), dan voeden twee bronnen dezelfde 3,3 V-lijn en kan het devkit of de buck stuk gaan.
- Code uploaden of de seriële monitor gebruiken via USB: **SW1 uit**.
- Testen met de motoren aan: gebruik de wifi-terminal (hieronder), of een USB-kabel waarvan de rode draad (5 V) doorgeknipt is.

### draadloze communicatie
#### verbinding maken
1. Zet de robot aan (SW1).
2. Verbind je gsm of laptop met het wifinetwerk **linefollower**. Wachtwoord: **lijnvolger2026** (staat in [comms.h](../code/lib/lf_esp32/src/comms.h) als `WIFI_WACHTWOORD`; verander het daar als je wil).
3. Open een raw-TCP-terminal naar **192.168.4.1**, poort **23**:
   - Android: app "Serial WiFi Terminal"
   - laptop: PuTTY, verbindingstype "Raw"
4. Typ een commando en druk op enter. Het antwoord verschijnt in de terminal.

#### bedienen met de gsm (aanrader)
1. Robot aan (SW1), gsm verbinden met wifi **linefollower** (wachtwoord **lijnvolger2026**).
2. De bedieningspagina opent vanzelf. Zo niet: surf naar **http://192.168.4.1** (of http://linefollower.local). Laadt de pagina niet, zet dan de mobiele data van de gsm uit: sommige gsm's sturen alles naar 4G zolang het wifinetwerk geen internet heeft.
3. Bovenaan staan altijd 8 balkjes: wat elke sensor nu ziet (leeg = wit, vol = zwart), met daaronder "lijn gezien", "geen lijn" of "kruispunt".
4. Tabbladen:
   - **Rijden**: START/STOP, batterijspanning, wielsnelheden, **snelheid 1 tot 5**, knoppen **Trager −10 %** en **Sneller +10 %**, de schakelaar **Leerstand**, de tabel **Rondetijden** (met **Kopieer** en **Wis**, zie [rondetijden](#rondetijden-automatisch)) en snelle schuifjes voor `vbocht`, `vrecht`, `kp`, `kd`.
5. Herstart de robot vanzelf (bv. brownout: de spanning zakte weg door een bijna lege batterij of storing), dan toont de pagina bovenaan **Robot is herstart (reden: ...)**. Stopt hij vanzelf, dan verschijnt de reden onderaan, bv. **STOP: lijn kwijt**.
   - **Kalibratie**: zwart meten, wit meten, lijn meten, of vegen over de lijn. Met een tabel van de meetwaarden per sensor. Alles wordt meteen bewaard.
   - **Parameters**: alle parameters met schuif + invulveld, min/max en uitleg. Elke wijziging wordt meteen bewaard. Onderaan **Standaardwaarden** (= snelheid 1, de kalibratie blijft).
   - **Test**: motoren apart laten draaien, sensor/motor/encoder omkeren, terminal voor alle commando's.
- Testen op de pc zonder robot: `py -3 code/web/nep_robot.py` en open http://localhost:8080.

#### nieuwe firmware uploaden zonder USB (wifi)
De USB-poort is na het monteren van de sensor moeilijk bereikbaar. De firmware kan daarom via wifi:
1. Robot aan, **pc** verbonden met wifi **linefollower**.
2. In `code/`: `.\upload.ps1 finaal -Wifi` (compileert en stuurt de firmware naar http://192.168.4.1/update; de robot herstart vanzelf).
3. Of met de browser: http://192.168.4.1/update, gebruiker `lf`, wachtwoord = wifi-wachtwoord, kies `linefollower.ino.bin`.
- Mislukt een wifi-upload, dan blijft de vorige firmware gewoon werken (2 app-partities).
- Parameters en kalibratie blijven bewaard na een nieuwe upload.
- Noodweg als de firmware niet meer opstart: USB-poort, of een USB-serieeladapter op GPIO43/44 met GPIO0 aan GND bij reset.

#### commando's
debug [on/off] (meetwaarden doorsturen); `debug` alleen = cyclustijd + rekentijd  
debug all (alle waarden en tussenresultaten 1x); debug all on/off (als CSV om de 100 ms)  
rondes / rondes wis (rondetijden tonen / wissen, zie [rondetijden](#rondetijden-automatisch))  
set kruisronde [0-10] (kruispuntdoorgangen per ronde, 0 = rondetijden uit)  
start  
stop  
set cycle [µs]  
set kp / ki / kd [waarde]  
set vbocht / vrecht [m/s]  
set leer 1 / 0 (leerstand aan / uit)  
get (alle parameters met uitleg)  
save / load / reset (elke `set` wordt ook automatisch bewaard; `reset` zet de standaardwaarden terug maar laat de kalibratie staan)  
cal ... cal stop  
calibrate black  
calibrate white  
calibrate line  
kaart / kaart wis / kaart goed / kaart fout (leerstand, zie verder)  
sensors / status  
motor l|r [duty] [ms]  
invert sensor|motorl|motorr|encl|encr (richting omkeren zonder solderen)  
help  

Volledige lijst met uitleg: [code/finaal](../code/finaal/readme.md). Alle parameters: typ `get`.

### kalibratie
Kalibreer op elke nieuwe baan en bij ander licht. Het duurt een halve minuut. Doe het op de gsm, tab **Kalibratie**:
1. Zet de robot plat met **alle 8 sensoren op zwart** (zwarte tape of het zwarte startvak) en tik **Zwart meten**.
2. Zet hem met **alle sensoren op het witte papier** van de baan en tik **Wit meten**.
3. Zet hem met de **lijn onder het midden** (onder sensor 4 en 5) en tik **Lijn meten**. Hij meet hoe donker de echte tape is ten opzichte van het papier.
4. Controleer de balkjes bovenaan: op de lijn staan **1 of 2 balkjes hoog**, de rest laag. Schuif de robot met de hand opzij: het hoge balkje moet meeschuiven en de status blijft "lijn gezien". Naast de lijn moeten alle balkjes laag zijn.

Robot niet optillen tijdens een meting. Elke meting is het gemiddelde van 64 metingen en wordt meteen bewaard. `reset` en **Standaardwaarden** wissen de kalibratie niet meer.

Optioneel, als de balkjes onrustig blijven: **vegen**. Tik **Kalibratie starten**, schuif de robot een paar keer langzaam dwars over de lijn tot elke sensor wit en zwart gezien heeft, en tik **Kalibratie klaar**. Dat vervangt de vorige meting. Met commando's: `cal`, schuiven, `cal stop`. De led brandt blauw tijdens het vegen.

Zonder gsm (terminal): `calibrate black`, `calibrate white` en `calibrate line`, met de robot telkens zoals hierboven.

**Achtergrondfilter.** De parameter `achtergrond` (standaard aan) trekt de kleur van het papier af. Dat is de mediaan van de 8 sensoren: de lijn ligt onder hooguit 3 sensoren, dus de middelste waarde is altijd papier. Daardoor stoort ongelijk papier, een vlek of een schaduw de lijn niet. Ziet bijna elke sensor zwart (kruispunt), dan wordt het filter overgeslagen. Een sensor telt als "zwart" boven 250 op 1000 (`drempel`). Rijdt hij op een strakke tapebaan slechter met het filter, zet het dan uit: `set achtergrond 0`.

### snelheid kiezen
Op de gsm, tab **Rijden**, staan 5 knoppen. Elke knop zet in één keer de snelheid en de bijpassende regelaar en bewaart ze. De waarden zijn gebaseerd op wat de robots van vorige studenten haalden.

| Snelheid | bocht (`vbocht`) | recht (`vrecht`) | kp | kd | simulatie parcours 1 | simulatie parcours 3 |
|---|---|---|---|---|---|---|
| 1 | 0,30 m/s | 0,40 m/s | 0,025 | 0,0020 | 0,34 m/s | 0,34 m/s |
| 2 | 0,45 m/s | 0,65 m/s | 0,027 | 0,0020 | 0,51 m/s | 0,50 m/s |
| 3 | 0,55 m/s | 0,90 m/s | 0,028 | 0,0018 | 0,62 m/s | 0,61 m/s |
| 4 | 0,65 m/s | 1,20 m/s | 0,028 | 0,0016 | 0,73 m/s | |
| 5 | 0,74 m/s | 1,60 m/s | 0,027 | 0,00145 | 0,84 m/s | |

De laatste twee kolommen zijn de gemiddelde snelheid over 3 rondes in de [simulatie](../simulatie/readme.md), zonder leerstand. Dat is een schatting: de echte robot kan trager zijn of zich anders gedragen (grip van de banden, verschil tussen de motoren). Op de echte robot is enkel snelheid 1 al getest.

`ki` staat bij elke stap op 0: een I-term liet de robot op de echte baan wegdrijven (windup). Snelheid 1 is ook de standaardwaarde na `reset`.

**Trager −10 %** en **Sneller +10 %** schalen `vbocht` en `vrecht` samen, de regelaar blijft dezelfde. Handig om tussen twee stappen in te zitten.

#### snelheid verhogen, stap voor stap
1. Begin altijd bij **snelheid 1** met de leerstand **uit**, en rij **3 volle toeren** zonder fout. Dat is het minimum.
2. Ga dan één stap hoger (snelheid 2, 3, ...) of tik **Sneller +10 %**, en rij weer een paar toeren.
3. Vliegt hij uit een bocht of verliest hij de lijn: **één stap terug** (of **Trager −10 %**). Die snelheid is je grens op deze baan.
4. Wiebelt hij op rechte stukken: `kd` een beetje omhoog of `kp` een beetje omlaag (schuifjes onder "Snel bijstellen"). Snijdt hij de bochten aan de buitenkant af: `kp` iets omhoog.

Elke wijziging wordt meteen bewaard. Tijdens het rijden gebeurt dat zodra hij stopt.

### rondetijden (automatisch)
De robot meet zelf zijn rondetijden met de kruispunten: elke keer dat de sensor een dwarslijn ziet, telt dat als een doorgang (een kruispunt telt nooit dubbel: minstens 0,3 s tussen 2 doorgangen). De eerste doorgang na START zet de klok aan (ronde 0); elke `kruisronde` doorgangen later is er een ronde. Dat werkt ook zonder leerstand.
- **`kruisronde` = 2** (standaard) voor een parcours met **1 kruispunt** (een 8: hij rijdt er 2 keer per ronde over).
- **Parcours 3** heeft meer kruispunten: tel hoeveel keer hij per ronde over een kruispunt rijdt en zet `kruisronde` op dat aantal (tab Parameters, groep Rondetijden, of `set kruisronde 4`). `0` = rondetijden uit.
- Bij elke ronde stuurt hij `RONDE 3: 12.345 s  4.05 m  0.34 m/s` naar de seriële monitor en de wifi-terminal. De lengte komt van de encoders; de gemiddelde snelheid rekent hij met de **echte** lengte van het parcours (parameter `baanlengte`, uit de pdf: parcours 1 = 4.144, parcours 2 = 4.018, parcours 3 = 6.396 m).
- **Telfout:** wijkt de encoderlengte ver af van `baanlengte` (minder dan 60 % of meer dan 150 %), dan zag hij een kruispunt te veel of te weinig. Hij meldt `telfout ... niet geteld` en die ronde telt niet mee.
- Op de gsm staan ook **laatste 3 toeren** en **beste 3 na elkaar**: totale tijd, gemiddelde snelheid en de punten volgens de formule van de cursus.
- Hij onthoudt de laatste 20 rondes (met vbocht, vrecht, kp, ki, kd en batterijspanning). Na een reset of uitzetten zijn ze weg.
- Gsm, tab **Rijden**, **Rondetijden**: de laatste 8 rondes, de beste in het groen. **Kopieer** zet alle rondes op het klembord (kolommen met tabs, decimale komma: plakken in Excel, Sheets of een notitie). **Wis** (2x tikken) begint opnieuw.
- Terminal: `rondes` toont de tabel, `rondes wis` wist ze.

### autotune (sneller worden, aanrader)
Zet de schakelaar **Autotune** aan (tab Rijden). De leerstand gaat dan vanzelf uit. Laat hem gewoon rondjes rijden:
- **Foutloze ronde** (lijn nooit kwijt, altijd binnen 35 mm): 3 % sneller, `kp` iets omhoog en `kd` iets omlaag.
- **Uit de bocht gedreven** maar niet kwijt: `kp` +5 %, de snelheid blijft.
- **Slingert meer** dan de vorige ronde: `kd` +8 %.
- **Uit de baan** (lijn kwijt, of jij drukt **STOP**): hij kijkt waar hij was. De kruispunten verdelen de baan in stukken en hij leert hoe lang elk stuk is. Op die plek maakt hij een **gevarenzone** waar hij voortaan trager rijdt; de rest van de baan houdt de snelheid. Na elke foutloze ronde mag elke zone weer 2 % sneller. Weet hij nog niet waar hij is (vóór het eerste kruispunt), dan gaat hij overal terug naar de laatste goede snelheid.
- **Aan het plafond** (net onder een snelheid waar hij eruit vloog): hij probeert om de beurt `kd` +15 %, `kp` +8 %, `kd` −13 %, `kp` −7 % en mikt daarna weer 3 % hoger.
- **KLAAR** (grijze knop naast STOP) = definitief stoppen: dan past hij niets aan.
- Terminal: `zones` toont de stuklengtes en gevarenzones, `zones wis` wist ze. Ze staan in het werkgeheugen: na uitzetten leert hij ze opnieuw.
- `kp` blijft tussen 0,7× en 1,5×, `kd` tussen 0,5× en 2× van snelheid 2, zodat hij nooit wegdrijft.

### leerstand (baankaart)
Let op: op parcours 2 herkende hij de kaart niet (geen verbetering na 20+ rondes). Gebruik daar de autotune.

Met de leerstand onthoudt de robot hoe de baan eruitziet en plant hij zelf zijn snelheid: hard op de rechte stukken, op tijd remmen voor elke bocht. Hij staat **standaard uit**. Zet hem **pas aan als de robot 3 toeren zonder fout gehaald heeft** met een gewone snelheid.

Wat hij doet:
- **Verkennen.** Hij rijdt eerst met de gekozen snelheid en tekent met de encoders de baan op: per 2 cm hoe sterk hij draait. Is hij terug bij de start en herhaalt het bochtenpatroon zich, dan kent hij de lengte van een ronde. Dat duurt ongeveer 2 tot 3 rondes.
- **Plannen.** Daarna weet hij waar hij op de baan zit en kiest hij per stuk de snelheid: trager in scherpe bochten, sneller op rechte stukken, met een remzone voor elke bocht (`arem` = hoe hard hij mag remmen).
- **Leren per ronde.** Na elke ronde vergelijkt hij de rondetijd met de vorige en de beste. Waar de lijn ver van het midden kwam of kwijt was, rijdt hij de volgende keer trager. Was de ronde foutloos, dan wordt hij overal `leerstap` sneller (standaard 3 %), tot hoogstens `leermax` (standaard 1,5 m/s). Was een ronde trager én met fouten, dan gaat hij terug naar de instellingen van de beste ronde.
- **De sensor blijft baas.** Ligt de lijn toch aan de rand of is ze kwijt, dan remt hij meteen naar de bochtsnelheid, wat de kaart ook zegt.

In de simulatie, vertrekkend van snelheid 1, zakte de rondetijd zo van 12,5 s naar 9,3 s op parcours 1 en van 19,6 s naar 14,2 s op parcours 3, met de lijn nooit verder dan 31 mm van het midden. Op de echte baan is dat nog niet getest.

Gebruiken:
1. Kies de snelheid waarmee hij 3 toeren foutloos reed.
2. Zet de schakelaar **Leerstand** aan (tab Rijden) en tik START. Laat hem rondes rijden zonder in te grijpen.
3. Na een stop toont de gsm de keuze **Bewaren** of **Hij deed het fout**:
   - **Bewaren** (`kaart goed`): de rit was goed, hij houdt wat hij geleerd heeft.
   - **Hij deed het fout** (`kaart fout`): de rit telt niet, bv. omdat hij van de baan ging, je hem moest oppakken of hij een stuk afsneed.
4. Wordt hij niet sneller of doet hij vreemd: `kaart wis` en opnieuw laten verkennen, of de leerstand uit zetten.

Commando's:
| Commando | Wat |
|---|---|
| `kaart` | toont de fase (0 = verkennen, 2 = kaart bekend), of hij weet waar hij zit, de rondelengte, het aantal rondes, de laatste/vorige/beste rondetijd, de geleerde grip en topsnelheid |
| `kaart wis` | kaart vergeten: de volgende rit is weer een verkenning |
| `kaart goed` / `kaart fout` | hetzelfde als de knoppen **Bewaren** / **Hij deed het fout** |
| `set leer 1` / `set leer 0` | leerstand aan / uit |
| `set arem 2` | remvertraging voor de bochten (m/s²); lager = vroeger remmen |
| `set leerstap 0.03` | hoeveel sneller na een foutloze ronde (0,03 = 3 %) |
| `set leermax 1.5` | nooit sneller dan dit (m/s) |

Na een nieuwe START houdt hij de kaart, maar moet hij eerst opnieuw vinden waar hij zit. Dat lukt na ongeveer 1,5 m met bochten. Tot dan rijdt hij gewoon met de gekozen snelheid.

### settings
De standaardwaarden zijn snelheid 1 (veilig, getest op de echte robot op 7/12/2026). Snellere instellingen: zie [snelheid kiezen](#snelheid-kiezen).

| Parameter | Commando | Standaard | Betekenis |
|---|---|---|---|
| cyclustijd | `set cycle` | 1000 µs | regelcyclus 1 kHz |
| P | `set kp` | 0.025 | m/s stuurcorrectie per mm afwijking |
| I | `set ki` | 0 | uit laten: gaf windup op de echte robot |
| D | `set kd` | 0.002 | demping (m/s per mm/s) |
| snelheid bocht | `set vbocht` | 0.30 m/s | |
| snelheid rechtdoor | `set vrecht` | 0.40 m/s | boost op rechte stukken |
| P wielsnelheid | `set kpv` | 0.6 | snelheidsregeling per wiel (encoders) |
| I wielsnelheid | `set kiv` | 8.0 | |
| lijndrempel | `set drempel` | 250 | boven deze waarde (0..1000) ziet een sensor zwart |
| achtergrondfilter | `set achtergrond` | 1 (aan) | papierkleur aftrekken |
| leerstand | `set leer` | 0 (uit) | baan leren en snelheid plannen |
| rondetijden | `set kruisronde` | 2 | kruispuntdoorgangen per ronde (0 = uit) |

De [simulatie](../simulatie/resultaat_tune.md) vond nog snellere instellingen (tot 2,1 m/s op rechte stukken), maar die zijn niet getest op de echte robot. Typ `save` om te bewaren (gebeurt ook automatisch).

### wat te doen bij problemen
| Probleem | Oplossing |
|---|---|
| Gsm vindt de pagina niet | Wifi **linefollower** gekozen? Mobiele data uit, en surf zelf naar http://192.168.4.1. Robot even uit en aan. |
| Balkjes kloppen niet (alles vol, alles leeg, of het verkeerde balkje reageert) | Opnieuw kalibreren: zwart, wit, Lijn meten. Reageert de verkeerde kant: schakelaar "Sensorvolgorde omdraaien" (tab Kalibratie). Sensorhoogte ±3 mm boven het papier. |
| Stopt met "lijn kwijt" | Lijn langer dan 0,5 s weg. Kalibreer opnieuw en kies **Trager**. Gebeurt het altijd op dezelfde plek, kijk dan of daar een onderbreking, vlek of kruispunt ligt. |
| Stopt met "STOP: rekentijd ... > 2x cyclustijd ..." (of "LET OP: rekentijd" bij START) | De regeling is 3 keer na elkaar meer dan 2x te traag. START wordt nooit geweigerd, enkel gewaarschuwd. Zet de cyclustijd hoger, bv. `set cycle 1500`. |
| "Robot is herstart (reden: brownout)" of `RESET: opgestart, reden: brownout` | De spanning zakte weg: batterij bijna leeg, los contact of storing van de motoren. Batterij wisselen, stekkers nakijken. Andere redenen: `crash`/`watchdog` = firmwarefout, `software` = nieuwe firmware. |
| Geen rondetijden | Rijdt hij over een kruispunt, dan moet bovenaan kort "kruispunt" verschijnen. Staat `kruisronde` op 0? Tel de doorgangen per ronde en zet `kruisronde` juist. |
| Slaat af op een kruispunt | Zet de robot met de dwarslijn onder de sensoren: de status bovenaan moet "kruispunt" tonen. Zo niet, opnieuw kalibreren. Helpt dat niet, rij het kruispunt trager (**Trager −10 %**). |
| Vliegt uit de bocht | Eén stap terug of **Trager −10 %**. |
| Wiebelt op rechte stukken | `kd` iets omhoog of `kp` iets omlaag. |
| Drijft langzaam weg van de lijn | `ki` op 0 laten (`set ki 0`). |
| Rijdt vreemd na het spelen met parameters | **Standaardwaarden** (tab Parameters) of `reset` en `save`: terug naar snelheid 1, de kalibratie blijft. |
| Leerstand doet raar of wordt trager | `kaart wis`, of de leerstand uit zetten. |
| Start niet, led oranje, "batterij te laag" | Batterij wisselen of opladen (onder 6,6 V weigert hij te starten). |
| Wiel draait verkeerd of encoder telt achteruit | Tab Test: motor of encoder omdraaien. |
| Firmware kapot of oud | Nieuwe firmware via wifi: in `code/` `.\upload.ps1 finaal -Wifi`. |

### start/stop button
- De start/stop-knop zit aan de **linkerrand**, ter hoogte van de ESP32.
- Eén druk = start, nog een druk = stop. De ingebouwde RGB-led toont de toestand: **groen = rijden, rood = stil**, blauw = kalibreren, oranje = batterij laag.
- De aan/uit-schakelaar **SW1** zit links achteraan, naast de batterijstekker. De power-led brandt als de robot aan staat.
