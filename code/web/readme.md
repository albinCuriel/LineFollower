# Bedieningspagina (gsm)

De robot is zelf een wifinetwerk (**linefollower**, wachtwoord `lijnvolger2026`) en toont op **http://192.168.4.1** een bedieningspagina: start/stop, kalibratie, alle parameters, motortest en een terminal. Uitleg voor gebruik: [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md).

| bestand | wat |
|---|---|
| `index.html` | de pagina (HTML/CSS/JS in 1 bestand, geen internet nodig) |
| `maak_header.py` | zet `index.html` om naar `lib/lf_esp32/src/webpagina.h` (de pagina zit in de firmware). **Na elke wijziging draaien en opnieuw compileren.** |
| `nep_robot.py` | nep-robot op de pc: `py -3 nep_robot.py` en open http://localhost:8080 |

Tabbladen:

| tab | wat |
|---|---|
| Rijden | metingen, snelheidspresets 1 tot 5 (`PRESETS` in `index.html`), Trager/Sneller ±10 %, schakelaar leerstand, snelle schuifjes; na een stop met leerstand aan de keuze **Bewaren** (`kaart goed`) of **Hij deed het fout** (`kaart fout`); tabel **Rondetijden** (laatste 8, via `rondes csv`) met **Kopieer** (klembord, tabs + decimale komma) en **Wis** (`rondes wis`); STOP-meldingen (`msg`) en een balk **Robot is herstart** (`up`, `rst`) |
| Kalibratie | zwart meten, wit meten, lijn meten, vegen (`cal`), tabel met de meetwaarden per sensor |
| Parameters | alle parameters uit `lf_params.h` per groep, Standaardwaarden (kalibratie blijft) |
| Test | motortest, richting omdraaien, terminal |

De firmware-kant staat in [web.h](../lib/lf_esp32/src/web.h):

- `GET /api/status`: live meetwaarden (JSON), 4x per seconde
- `GET /api/params`: parameters met min/max/uitleg uit `lf_params.h`
- `GET /api/cmd?c=...`: hetzelfde commando als in de seriële monitor
- `/update`: nieuwe firmware via wifi (`upload.ps1 finaal -Wifi`)

De webserver is niet-blokkerend (`web::loop()` in de hoofdlus) en gebruikt dezelfde commandofunctie als de seriële en TCP-terminal, dus alle bedieningswegen gedragen zich identiek.
