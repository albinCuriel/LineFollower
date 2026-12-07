# Regelaar en leerstand

Keuzes in de software die na de eerste testritten zijn gemaakt. De code staat in [lf_core](../code/lib/lf_core/readme.md) en draait ook in de [simulatie](../simulatie/readme.md).

## 1. Regelaar

| Keuze | Waarom |
|---|---|
| **Dode zone van ±2 mm** op de P-term | Ligt de lijn mooi in het midden, dan rijden beide wielen even snel. Zonder dode zone stuurde de robot op elke millimeter sensorruis bij en wiebelde hij op rechte stukken. 2 mm is kleiner dan de nauwkeurigheid die we nodig hebben (de lijn is 15 mm breed). |
| **Binnenwiel nooit achteruit**: het stuurverschil wordt begrensd op de rijsnelheid | Achteruit draaien geeft een draaistraal kleiner dan de halve spoorbreedte (5 cm), terwijl de kleinste bocht 10 cm is. Het binnenwiel hoeft dus hoogstens stil te staan. De robot rijdt zo rustiger, schiet minder door in de bocht en de encoders blijven nauwkeurig (geen omkeren van de draairichting). |
| **Geen I-term** (`ki` = 0) | De simulatie gaf een kleine I-term, maar op de echte robot liep de integraal op in lange bochten (windup) en dreef hij daarna weg van de lijn. P + D + snelheidsprofiel volstaan. |
| **Snelheidspresets 1 tot 5** op de gsm | Afstellen op de dag zelf moet snel en veilig gaan. Elke stap zet snelheid, kp en kd samen, gebaseerd op wat robots van vorige jaren haalden (0,3 tot 0,8 m/s, zie [onderdelenkeuze](onderdelenkeuze.md#1-wat-leren-de-resultaten-van-2025-26)). Stap 1 is getest op de echte robot, de rest in de simulatie. |

## 2. Sensor: achtergrond en kruispunten

- **Achtergrondfilter.** Het papier van de baan is niet overal even wit en het licht in het lokaal is ongelijk. De lijn ligt onder hooguit 3 van de 8 sensoren, dus de mediaan van de 8 sensoren is altijd papier. Die waarde wordt afgetrokken, zodat enkel de lijn overblijft. Ziet bijna alles zwart (kruispunt of opgetilde robot), dan wordt het filter overgeslagen. Het kost weinig rekenwerk (8 waarden sorteren) en staat standaard aan.
- **Kruispunten.** De specificaties zeggen: op een kruispunt rechtdoor. De robot zoekt aaneengesloten groepen zwarte sensoren en volgt de groep die het dichtst bij de vorige positie ligt. Een groep van 4 of meer sensoren breed kan geen lijn van 15 mm zijn (die bedekt hoogstens 3 sensoren): dat is een dwarslijn, en dan houdt hij de vorige positie vast. De eerste 30 ms daarna gelooft hij enkel een lijn dicht bij de vorige positie. De oude versie nam het zwaartepunt van alle zwarte sensoren. Bij een schuin genomen kruispunt schoof dat zwaartepunt mee met de dwarslijn, waardoor hij soms 90° afsloeg (in de simulatie 1 op 3 doorgangen op parcours 1).

## 3. Leerstand met baankaart

In [onderdelenkeuze](onderdelenkeuze.md#waarom-1-ms-een-muur-is) staat waarom ±1 m/s een muur is: in de bochten van 10 cm laten de banden los. Sneller rondrijden kan dus enkel door **harder op de rechte stukken en op tijd remmen voor de bochten**. Daarvoor moet de robot weten wat er komt, en dat kan de sensor niet zien (hij kijkt maar 10 cm vooruit). Daarom leert hij de baan.

| Stap | Hoe | Waarom zo |
|---|---|---|
| Baan opmeten | met de encoders: kromming per 2 cm en positie (dead reckoning) | encoders zitten er al in, geen extra onderdelen nodig |
| Ronde herkennen | terug bij de start (positie en richting) én hetzelfde bochtenpatroon (genormaliseerde kruiscorrelatie) én de route ligt over de vorige | positie alleen is te onnauwkeurig door encoderdrift; een patroon alleen kan zich herhalen (S-bochten). Het controlevenster is langer dan de ronde, want parcours 3 is een dubbele lus waar een halve ronde op een volledige lijkt |
| Weten waar hij is | elke 0,5 m het patroon van de laatste meter vergelijken met de kaart; kwijt = opnieuw zoeken over de hele kaart | encoderfouten stapelen anders op |
| Snelheid plannen | per stuk v = √(grip/κ), met een remzone voor elke bocht (achterwaarts berekend met de remvertraging `arem`) | dezelfde formule als de slipgrens in de bocht; remmen vóór de bocht in plaats van erin |
| Leren | foutloze ronde: grip en topsnelheid +`leerstap` tot `leermax`; fout of lijn kwijt op een plek: daar trager; slechtere ronde met fouten: terug naar de beste | voorzichtig opdrijven en nooit verder blijven proberen met instellingen die slechter werken |
| Veiligheid | de sensor blijft baas: lijn aan de rand of kwijt = meteen bochtsnelheid | een fout in de kaart mag de robot niet van de baan sturen |
| Bevestigen | na een stop kiest de gebruiker op de gsm **Bewaren** of **Hij deed het fout** | een rit waarin de robot opgetild of verzet werd, mag niet meetellen |

De leerstand staat **standaard uit** en wordt pas gebruikt nadat de robot met een vaste snelheid 3 toeren gehaald heeft. Zo blijft er altijd een werkend resultaat, ook als het leren op de echte baan tegenvalt.

In de simulatie zakte de rondetijd zo van 12,5 s naar 9,3 s op parcours 1 en van 19,6 s naar 14,2 s op parcours 3. Op de echte baan is dat nog niet gemeten.
