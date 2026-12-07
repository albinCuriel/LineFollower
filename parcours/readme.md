# Parcours

Testparcours van de docent. De PDF's zijn op ware grootte: afdrukken en aan elkaar plakken om thuis te testen.

| Bestand | Inhoud |
|---|---|
| [parcours1.pdf](parcours1.pdf) | parcours 1 |
| [parcours2.pdf](parcours2.pdf) | parcours 2 |
| [parcours3.pdf](parcours3.pdf) | parcours 3 |
| [parcours1.svg](parcours1.svg) | parcours 1 als vectorbestand voor de [simulatie](../simulatie/readme.md) (gemaakt met `pdf_naar_svg.py`) |
| [parcours3.svg](parcours3.svg) | parcours 3 als vectorbestand, gebruikt voor de snelheidssimulatie in [onderdelenkeuze.md](../ontwerpkeuzes/onderdelenkeuze.md) en de [simulatie](../simulatie/readme.md) |
| [testbaan.pdf](testbaan.pdf) | korte testbaan voor sensor- en PID-testen |
| [pdf_naar_svg.py](pdf_naar_svg.py) | zet een parcours-PDF om naar SVG voor de simulatie: `uv run --no-project --with pymupdf python pdf_naar_svg.py parcours1` |
| [maak_a4.py](maak_a4.py) | verdeelt de A0-parcoursen over A4-bladen op ware grootte, met kleefrand (`py -3 maak_a4.py` -> map `a4/`) |

Parcours 3 is ±7,0 m lang (gemeten in de [simulatie](../simulatie/readme.md)) en bestaat grotendeels uit rechte stukken. Alle bochten hebben een straal van ±10 cm.
Volgens de specificaties is de lijn 15 mm breed, rijdt de robot op kruispunten rechtdoor en zijn onderbrekingen korter dan 10 mm.
