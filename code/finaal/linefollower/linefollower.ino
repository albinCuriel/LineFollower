// linefollower.ino - finale firmware (ESP32-S3, plan B).
//
// Opbouw:  lf_esp32 (hardware: hw.h, comms.h, opslag.h, board.h)
//          lf_core  (sensorverwerking + regeling, ook gebruikt door de simulatie)
// Compileren:
//   arduino-cli compile --fqbn esp32:esp32:esp32s3 --library ../../lib/lf_core --library ../../lib/lf_esp32 .
// Arduino IDE: Schets > Bibliotheek gebruiken > .ZIP-bibliotheek toevoegen > kies de map code/lib/lf_core,
// en daarna hetzelfde voor code/lib/lf_esp32.
//
// Bediening: gsm verbinden met wifi "linefollower" en http://192.168.4.1 openen (pagina: code/web/index.html).
// Of typ "help" in de seriële monitor (115200) of in een TCP-terminal naar 192.168.4.1:23.
#include "board.h"
#include "lf_core.h"
#include "hw.h"
#include "comms.h"
#include "opslag.h"
#include "web.h"
#include "esp_system.h"   // esp_reset_reason()

enum Toestand { STIL, RIJDEN, KALIBREREN };
static Toestand toestand = STIL;
static lf::Regelaar regelaar;
static float refl[lf::N_SENSOR];
static lf::Uitgang laatste{};
static float vbat = 7.4f, v_links = 0, v_rechts = 0;
static uint32_t t_vorige = 0, cyclus_max_us = 0, n_cycli = 0;
static float t_kwijt = 0, t_laagbat = 0;
static char tekst[2048];
static uint32_t cyclus_max_web = 0;   // langste rekentijd sinds de vorige /api/status
static bool te_bewaren = false;   // parameter gewijzigd tijdens het rijden: bewaren zodra de robot stopt
// leerstand: waarom stopte hij (0 geen, 1 gebruiker: knop/commando, 2 lijn kwijt) en wacht er een keuze
// op de webpagina (bewaren / hij deed het fout)? stop_nr telt de stops, zodat de pagina dezelfde stop herkent.
static int stop_reden = 0;
static bool beslissing = false;
static uint32_t stop_nr = 0;
// rekentijd van de regeling zelf (meten -> rekenen -> motoren), ZONDER webserver/commando's/logging.
// 3 cycli na elkaar langer dan de cyclustijd = stoppen (een losse uitschieter telt niet).
static uint32_t reken_us = 0;
static uint8_t n_te_traag = 0;
// debug all on: alle waarden en tussenresultaten als CSV, om de 100 ms (niet elke cyclus: de regeling blijft snel)
static bool debug_alles = false;
static uint32_t t_debug_alles = 0;
// laatste melding (STOP: ...) voor de webpagina, met volgnummer zodat de pagina ze 1x toont
static char melding[96] = "";
static uint32_t melding_nr = 0;
static const char *reset_reden = "onbekend";

// ---- rondetijden via kruispunten: een kruispunt passeren = 1 doorgang, kruisronde doorgangen = 1 ronde.
// De eerste doorgang na START start de klok (ronde 0). Werkt los van de leerstand.
struct Ronde { uint16_t nr; float t, lengte, kp, ki, kd, vbo, vre, vbat; };
static const int N_RONDES = 20;                 // de laatste 20 rondes in RAM (ringbuffer)
static const uint32_t KRUIS_DENDER_US = 300000; // min. 0,3 s tussen 2 doorgangen: 1 kruispunt telt nooit dubbel
static Ronde rondes[N_RONDES];
static uint16_t n_rondes = 0;                   // gemeten rondes sinds 'rondes wis' (ook de overschreven)
static uint16_t ronde_nr = 0;                   // rondenummer, telt ook de geweigerde (telfout): zo zie je een gat
static float ronde_beste = 0;
static int kruis_n = -1;                        // doorgangen in de huidige ronde; -1 = klok loopt nog niet
static bool kruis_vorig = false;
static uint32_t t_ronde_start = 0, t_doorgang = 0;
static float ronde_afstand = 0;                 // gereden afstand in deze ronde (encoders, m)
// autosnel (set autosnel 0.03, leerstand uit): na elke foutloze ronde wat sneller; lijn kwijt = terug naar
// de laatste goede snelheid, en daarna nooit meer tot aan de snelheid waar het misging.
static float ronde_maxfout = 0;                 // grootste |positie| in deze ronde (mm)
static bool ronde_kwijt = false;                // lijn kwijt geweest in deze ronde
static float as_vb = 0, as_vr = 0;              // laatste snelheden die een foutloze ronde gaven
static float as_plafond = 0;                    // vbocht waarbij hij de lijn verloor (0 = nog geen)
static float as_kp = 0, as_kd = 0;              // kp/kd van de laatste foutloze ronde
static float as_kp0 = 0, as_kd0 = 0;            // kp/kd bij de eerste start (grenzen voor autotune)
static int ronde_wissels = 0, ronde_teken = 0;  // slingeren: tekenwissels van de positie (hysterese 4 mm)
static float vorige_w = 0;                      // wissels per meter van de vorige foutloze ronde
static int as_proef = 0;                        // welk kp/kd-recept hij aan het plafond als volgende probeert
// ---- plaatsbewust (autotune): de kruispuntdoorgangen verdelen de ronde in stukken. Hij leert hoe lang elk
// stuk is en weet zo waar hij zit (stuk k, d meter na het kruispunt). Waar hij uit de baan ging wordt een
// gevarenzone: daar rijdt hij voortaan trager, elders niet. Na elke foutloze ronde mag elke zone 2 % sneller.
static const int N_STUK = 4, N_ZONE = 10;
static int stuk_k = -1;                         // huidig stuk (-1 = onbekend: nog geen kruispunt sinds START)
static float stuk_d = 0;                        // gereden sinds de laatste doorgang (m)
static float stuk_len[N_STUK] = {0, 0, 0, 0};   // geleerde lengte per stuk (m), 0 = nog onbekend
struct Zone { int k; float van, tot, vmax; };
static Zone zones[N_ZONE];
static int n_zones = 0;
static bool zone_maak(int sr);

static const char *HELP =
  "commando's:\n"
  "  start | stop             rijden / stoppen (ook met de knop)\n"
  "  get [naam]               parameters tonen\n"
  "  set <naam> <waarde>      parameter zetten (bv. set kp 0.03, set debug on)\n"
  "  save | load | reset      bewaren in flash / terughalen / standaardwaarden\n"
  "                           (elke 'set' wordt ook automatisch bewaard)\n"
  "  cal | cal stop           kalibreren: robot over de lijn heen en weer schuiven\n"
  "  calibrate white|black|line  kalibreren: alles op wit / alles op zwart / lijn onder het midden\n"
  "  sensors                  ruwe en genormaliseerde sensorwaarden\n"
  "  status                   batterij, positie, snelheden, cyclustijd\n"
  "  motor <l|r> <duty> [ms]  motortest (duty -1..1, standaard 500 ms)\n"
  "  invert <wat>             richting omkeren zonder solderen: sensor | motorl | motorr | encl | encr\n"
  "  debug                    cyclustijd + langste rekentijd; debug on|off = meetwaarden (CSV)\n"
  "  debug all                alle waarden en tussenresultaten 1x; debug all on|off = als CSV om de 100 ms\n"
  "  rondes [wis|csv]         rondetijden (automatisch via kruispunten, set kruisronde) / wissen / als CSV\n"
  "  zones [wis]              gevarenzones van de autotune (waar hij uit de baan ging) / wissen\n"
  "  klaar                    definitief stoppen (autotune past niets aan; STOP = uit de baan)\n"
  "  kaart [wis]              leerstand: geleerde baan tonen / wissen\n"
  "  kaart goed | kaart fout  na een stop: huidige stand bewaren / terug naar beste en die plek trager\n";

static void start() {
  if (vbat < regelaar.p.vbat_min) { comms::schrijf("batterij te laag\n"); return; }
  if (n_te_traag >= 3) {
    snprintf(melding, sizeof(melding), "LET OP: rekentijd %lu us > 2x cyclustijd %lu us (verhoog 'set cycle')",
             (unsigned long)reken_us, (unsigned long)regelaar.p.cyclus_us);
    melding_nr++;                        // ook zichtbaar op de webpagina (bv. bij starten met de knop)
    snprintf(tekst, sizeof(tekst), "%s\n", melding);
    comms::schrijf(tekst);             // enkel waarschuwen: START nooit blokkeren
  }
  regelaar.reset();
  regelaar.rijden = true;
  t_kwijt = 0;
  kruis_n = -1; kruis_vorig = true;      // klok start bij de eerste doorgang (niet als hij op het kruispunt vertrekt)
  ronde_maxfout = 0; ronde_kwijt = false; ronde_wissels = 0;
  as_vb = regelaar.p.v_bocht; as_vr = regelaar.p.v_recht;   // vertreksnelheid = laatste goede
  as_kp = regelaar.p.kp; as_kd = regelaar.p.kd; vorige_w = 0;
  stuk_k = -1; stuk_d = 0; regelaar.v_zone = 99;
  as_kp0 = 0.027f; as_kd0 = 0.002f;   // grenzen vast rond preset 2: kp 0,019-0,041, kd 0,001-0,004 (geen opdrijven over herstarts)
  t_doorgang = micros() - KRUIS_DENDER_US;
  stop_reden = 0; beslissing = false;   // niet gekozen na de vorige stop: die keuze vervalt
  toestand = RIJDEN;
  comms::overal("START\n");
}

// sr: 0 = gewoon (o.a. 'klaar' = definitief stoppen), 1 = STOP-knop / knop op de robot, 2 = lijn kwijt.
// Met autotune betekent STOP (1) net als lijn kwijt (2): hij ging uit de baan -> terug naar de laatste goede set.
static void stop(const char *reden, int sr = 0) {
  bool reed = toestand == RIJDEN;
  if (reed) {             // enkel een stop na het rijden telt voor de leerstand
    snprintf(melding, sizeof(melding), "STOP: %s", reden);   // ook voor de webpagina
    melding_nr++;
    stop_reden = sr; stop_nr++;
    beslissing = sr != 0 && regelaar.p.leer > 0.5f && regelaar.kaart.fase == 2;
  }
  regelaar.rijden = false;
  toestand = STIL;
  hw::motoren(0, 0, false);
  snprintf(tekst, sizeof(tekst), "STOP: %s\n", reden);
  comms::overal(tekst);
  regelaar.v_zone = 99;
  if (reed && (sr == 1 || sr == 2) && regelaar.p.autosnel > 0 && regelaar.p.leer < 0.5f && as_vb > 0 && zone_maak(sr)) {
    as_proef++;
    if (as_kp > 0) { regelaar.p.kp = as_kp; regelaar.p.kd = as_kd; }   // proef-kp/kd die faalde terugdraaien
    te_bewaren = true;
  } else
  if (reed && (sr == 1 || sr == 2) && regelaar.p.autosnel > 0 && regelaar.p.leer < 0.5f && as_vb > 0) {   // plek onbekend: overal terug
    as_proef++;   // het recept dat hier faalde niet meteen opnieuw proberen
    as_plafond = regelaar.p.v_bocht;
    // nog geen foutloze ronde op deze snelheid (vertreksnelheid was al te snel): 10 % trager
    if (as_vb >= regelaar.p.v_bocht - 0.001f) { as_vb = fmaxf(0.3f, as_vb * 0.9f); as_vr = fmaxf(as_vb, as_vr * 0.9f); }
    regelaar.p.v_bocht = as_vb; regelaar.p.v_recht = as_vr;
    if (as_kp > 0) { regelaar.p.kp = as_kp; regelaar.p.kd = as_kd; }
    te_bewaren = true;
    snprintf(tekst, sizeof(tekst), "AUTOTUNE: %s = uit de baan, terug naar laatste goede: bocht %.2f recht %.2f kp %.4f kd %.5f (plafond %.2f)\n",
             sr == 2 ? "lijn kwijt" : "gestopt", as_vb, as_vr, regelaar.p.kp, regelaar.p.kd, as_plafond * 0.95f);
    comms::overal(tekst);
  }
  if (te_bewaren) { opslag::bewaar(regelaar.p, regelaar.sensor.kal); te_bewaren = false; }
}

// Genormaliseerde waarden (0 wit .. 1000 zwart) zoals de regelaar ze ziet, zonder de sensortoestand te wijzigen.
static void normaliseer(float norm[lf::N_SENSOR]) {
  const lf::Kalibratie &k = regelaar.sensor.kal;
  for (int i = 0; i < lf::N_SENSOR; i++) {
    float bereik = k.wit[i] - k.zwart[i];
    float v = 1000.0f * (k.wit[i] - refl[i]) / (bereik < 1 ? 1 : bereik);
    norm[i] = v < 0 ? 0 : (v > 1000 ? 1000 : v);
  }
  if (regelaar.p.achtergrond > 0.5f) lf::trek_achtergrond_af(norm);
}

// Rij van 8 waarden achter een label in 'tekst' zetten (geeft de nieuwe positie).
static int rij8(int n, const char *label, const float *v) {
  n += snprintf(tekst + n, sizeof(tekst) - n, "%-9s", label);
  for (int i = 0; i < lf::N_SENSOR; i++) n += snprintf(tekst + n, sizeof(tekst) - n, "%6.0f", v[i]);
  return n + snprintf(tekst + n, sizeof(tekst) - n, "\n");
}

// debug all: alle waarden en tussenresultaten van de laatste regelcyclus, leesbaar (1x).
static void debug_alles_toon() {
  float aan[lf::N_SENSOR], uit[lf::N_SENSOR], norm[lf::N_SENSOR];
  for (int i = 0; i < lf::N_SENSOR; i++) { aan[i] = hw::adc_aan[i]; uit[i] = hw::adc_uit[i]; }
  normaliseer(norm);
  const lf::Params &p = regelaar.p;
  int n = snprintf(tekst, sizeof(tekst), "--- debug all (laatste regelcyclus) ---\n"
                   "toestand %d | cyclustijd %lu us | rekentijd %lu us (max %lu us)\n",
                   toestand, (unsigned long)p.cyclus_us, (unsigned long)reken_us, (unsigned long)cyclus_max_us);
  n = rij8(n, "kal wit", regelaar.sensor.kal.wit);
  n = rij8(n, "kal zwart", regelaar.sensor.kal.zwart);
  n = rij8(n, "adc aan", aan);
  n = rij8(n, "adc uit", uit);
  n = rij8(n, "refl", refl);
  n = rij8(n, "norm", norm);
  n += snprintf(tekst + n, sizeof(tekst) - n,
                "positie (geinterpoleerd) %.1f mm | lijn %s | kruispunt %s | error %.1f mm\n"
                "PID kp %.4f ki %.4f kd %.4f -> output dv %.3f m/s\n"
                "snelheid v_doel %.2f | wiel doel L %.2f R %.2f | gemeten L %.2f R %.2f m/s\n"
                "motor duty L %.3f R %.3f | vbat %.2f V\n",
                laatste.positie_mm, laatste.lijn ? "ja" : "NEE", laatste.kruispunt ? "ja" : "nee", laatste.positie_mm,
                p.kp, p.ki, p.kd, laatste.dv, laatste.v_doel, laatste.v_doel - laatste.dv, laatste.v_doel + laatste.dv,
                v_links, v_rechts, laatste.duty_links, laatste.duty_rechts, vbat);
  comms::schrijf(tekst);
}

// debug all on: kop van de CSV (1x bij het aanzetten), met de kalibratie als commentaarregel.
static void debug_alles_kop() {
  int n = snprintf(tekst, sizeof(tekst), "# kal wit");
  for (int i = 0; i < lf::N_SENSOR; i++) n += snprintf(tekst + n, sizeof(tekst) - n, " %.0f", regelaar.sensor.kal.wit[i]);
  n += snprintf(tekst + n, sizeof(tekst) - n, " | kal zwart");
  for (int i = 0; i < lf::N_SENSOR; i++) n += snprintf(tekst + n, sizeof(tekst) - n, " %.0f", regelaar.sensor.kal.zwart[i]);
  n += snprintf(tekst + n, sizeof(tekst) - n, "\nt_ms,toestand");
  const char *grp[4] = {"aan", "uit", "refl", "norm"};
  for (int g = 0; g < 4; g++)
    for (int i = 0; i < lf::N_SENSOR; i++) n += snprintf(tekst + n, sizeof(tekst) - n, ",%s%d", grp[g], i + 1);
  snprintf(tekst + n, sizeof(tekst) - n, ",pos_mm,lijn,kruis,error_mm,dv,kp,ki,kd,v_doel,vl_doel,vr_doel,vl,vr,"
           "duty_l,duty_r,vbat,cyclus_us,reken_us\n");
  comms::overal(tekst);
}

// debug all on: 1 CSV-regel met alles (aangeroepen na de regeling, buiten de gemeten rekentijd).
static void debug_alles_regel() {
  float norm[lf::N_SENSOR];
  normaliseer(norm);
  const lf::Params &p = regelaar.p;
  int n = snprintf(tekst, sizeof(tekst), "%lu,%d", (unsigned long)millis(), toestand);
  for (int i = 0; i < lf::N_SENSOR; i++) n += snprintf(tekst + n, sizeof(tekst) - n, ",%u", hw::adc_aan[i]);
  for (int i = 0; i < lf::N_SENSOR; i++) n += snprintf(tekst + n, sizeof(tekst) - n, ",%u", hw::adc_uit[i]);
  for (int i = 0; i < lf::N_SENSOR; i++) n += snprintf(tekst + n, sizeof(tekst) - n, ",%d", (int)refl[i]);
  for (int i = 0; i < lf::N_SENSOR; i++) n += snprintf(tekst + n, sizeof(tekst) - n, ",%d", (int)norm[i]);
  snprintf(tekst + n, sizeof(tekst) - n, ",%.1f,%d,%d,%.1f,%.3f,%.4f,%.4f,%.4f,%.2f,%.2f,%.2f,%.2f,%.2f,%.3f,%.3f,%.2f,%lu,%lu\n",
           laatste.positie_mm, laatste.lijn, laatste.kruispunt, laatste.positie_mm, laatste.dv, p.kp, p.ki, p.kd,
           laatste.v_doel, laatste.v_doel - laatste.dv, laatste.v_doel + laatste.dv, v_links, v_rechts,
           laatste.duty_links, laatste.duty_rechts, vbat, (unsigned long)p.cyclus_us, (unsigned long)reken_us);
  comms::overal(tekst);
}

// Gemiddelde snelheid van een ronde = echte parcourslengte (uit de pdf, set baanlengte) / tijd.
// De encoderlengte wijkt af (wielslip, schuin rijden, bochten afsnijden): die dient enkel om telfouten te zien.
static float ronde_v(const Ronde &r) {
  if (r.t <= 0) return 0;
  return (regelaar.p.baanlengte > 0.5f ? regelaar.p.baanlengte : r.lengte) / r.t;
}

// Autotune na elke ronde (autosnel > 0, leerstand uit). Past snelheid EN regelaar aan:
//  - uit de bocht gedreven (> 35 mm of even kwijt): stuurt te zwak -> kp +5 %, snelheid blijft
//  - foutloos maar meer slingeren dan de vorige foutloze ronde (+30 % wissels per meter): kd +8 % (demping)
//  - foutloos: snelheid +autosnel, kp iets mee omhoog en kd iets omlaag (zelfde trend als presets 1 -> 3)
//  - lijn kwijt of STOP gedrukt = uit de baan: terug naar de laatste goede snelheid + kp/kd (zie stop()),
//    plafond 5 % onder die snelheid. 'klaar' = definitief stoppen, dan past hij niets aan.
//  - aan het plafond: om de beurt kd +15 %, kp +8 %, kd -13 %, kp -7 % proberen en 3 % hoger mikken.
// kp blijft tussen 0,7x en 1,5x, kd tussen 0,5x en 2x van preset 2 (kp 0,027, kd 0,002).
static void autosnel_na_ronde(float lengte) {
  lf::Params &p = regelaar.p;
  if (p.autosnel <= 0 || p.leer > 0.5f) return;
  float w = lengte > 0.5f ? ronde_wissels / lengte : 0;   // slingeren: tekenwissels per meter
  if (ronde_kwijt || ronde_maxfout > 35) {
    if (p.kp < as_kp0 * 1.5f) {
      p.kp = fminf(p.kp * 1.05f, as_kp0 * 1.5f);
      te_bewaren = true;
      snprintf(tekst, sizeof(tekst), "AUTOTUNE: uit de bocht (max %.0f mm%s): kp -> %.4f, snelheid blijft\n",
               ronde_maxfout, ronde_kwijt ? ", even kwijt" : "", p.kp);
    } else {
      snprintf(tekst, sizeof(tekst), "AUTOTUNE: uit de bocht (max %.0f mm), kp al op max: snelheid blijft\n", ronde_maxfout);
    }
    comms::overal(tekst);
    return;
  }
  // foutloos: dit is een goede set
  zones_ontspan();
  as_vb = p.v_bocht; as_vr = p.v_recht; as_kp = p.kp; as_kd = p.kd;
  if (vorige_w > 0 && w > 1.3f * vorige_w && p.kd < as_kd0 * 1.6f) {
    p.kd = fminf(p.kd * 1.08f, as_kd0 * 1.6f);
    te_bewaren = true;
    snprintf(tekst, sizeof(tekst), "AUTOTUNE: slingert meer (%.1f -> %.1f /m): kd -> %.5f, snelheid blijft\n", vorige_w, w, p.kd);
    comms::overal(tekst);
    vorige_w = w;
    return;
  }
  vorige_w = w;
  float f = 1 + p.autosnel;
  float vb = p.v_bocht * f, vr = p.v_recht * f;
  if (as_plafond > 0 && vb > as_plafond * 0.95f) { vr *= as_plafond * 0.95f / vb; vb = as_plafond * 0.95f; }
  if (vr > p.leer_max) vr = p.leer_max;
  if (vb > vr) vb = vr;
  if (vb <= p.v_bocht + 0.001f) {
    // Aan het plafond (net onder waar hij eruit vloog): een ander regelaar-recept proberen en dan weer
    // 3 % hoger mikken. Vliegt hij eruit, dan gaat hij terug naar de laatste goede set (zie stop())
    // en probeert hij de volgende keer het volgende recept.
    const char *wat;
    switch (as_proef % 4) {
      case 0:  p.kd = fminf(p.kd * 1.15f, as_kd0 * 2.0f); wat = "kd +15 %"; break;
      case 1:  p.kp = fminf(p.kp * 1.08f, as_kp0 * 1.5f); wat = "kp +8 %"; break;
      case 2:  p.kd = fmaxf(p.kd * 0.87f, as_kd0 * 0.5f); wat = "kd -13 %"; break;
      default: p.kp = fmaxf(p.kp * 0.93f, as_kp0 * 0.7f); wat = "kp -7 %"; break;
    }
    as_proef++;
    as_plafond *= 1.03f;
    te_bewaren = true;
    snprintf(tekst, sizeof(tekst), "AUTOTUNE: aan het plafond: probeer %s (kp %.4f kd %.5f), mag nu tot %.2f\n",
             wat, p.kp, p.kd, as_plafond * 0.95f);
    comms::overal(tekst);
    return;
  }
  float g = vb / p.v_bocht - 1;                     // werkelijke stap
  p.v_bocht = vb; p.v_recht = vr;
  p.kp = fminf(p.kp * (1 + 0.15f * g), as_kp0 * 1.5f);
  p.kd = fmaxf(p.kd * (1 - 0.25f * g), as_kd0 * 0.7f);
  te_bewaren = true;   // bewaren bij de volgende stop (flash schrijven duurt te lang tijdens het rijden)
  snprintf(tekst, sizeof(tekst), "AUTOTUNE: foutloos (max %.0f mm, %.1f wissels/m): bocht %.2f recht %.2f kp %.4f kd %.5f\n",
           ronde_maxfout, w, vb, vr, p.kp, p.kd);
  comms::overal(tekst);
}

// Uit de baan op een gekende plek: gevarenzone maken (of een bestaande strenger maken). false = plek onbekend.
static bool zone_maak(int sr) {
  int per = (int)lroundf(regelaar.p.kruisronde);
  if (stuk_k < 0 || per <= 0 || per > N_STUK) return false;
  for (int j = 0; j < per; j++) if (stuk_len[j] <= 0) return false;   // nog niet alle stukken gekend
  // een STOP-knop komt later dan het probleem (reactietijd), lijn kwijt is pas na 0,5 s: zone ervoor leggen
  float d = stuk_d, van = fmaxf(0, d - (sr == 1 ? 0.8f : 0.6f)), tot = fminf(stuk_len[stuk_k], d + 0.1f);
  float vmax = fmaxf(0.25f, regelaar.p.v_bocht * 0.9f);
  for (int i = 0; i < n_zones; i++) {
    Zone &z = zones[i];
    if (z.k == stuk_k && van < z.tot + 0.2f && tot > z.van - 0.2f) {   // zelfde plek: strenger + breder
      z.van = fminf(z.van, van); z.tot = fmaxf(z.tot, tot); z.vmax = fmaxf(0.25f, fminf(z.vmax, vmax) * 0.92f);
      snprintf(tekst, sizeof(tekst), "AUTOTUNE: weer uit de baan in zone %d (stuk %d, %.2f-%.2f m): daar nu max %.2f m/s, elders blijft de snelheid\n",
               i + 1, z.k + 1, z.van, z.tot, z.vmax);
      comms::overal(tekst);
      return true;
    }
  }
  if (n_zones >= N_ZONE) return false;
  zones[n_zones++] = Zone{stuk_k, van, tot, vmax};
  snprintf(tekst, sizeof(tekst), "AUTOTUNE: uit de baan op stuk %d, %.2f m na het kruispunt: nieuwe zone %d (%.2f-%.2f m) max %.2f m/s, elders blijft de snelheid\n",
           stuk_k + 1, d, n_zones, van, tot, vmax);
  comms::overal(tekst);
  return true;
}

// Kruispuntdoorgang: welk stuk was dit echt (lengte vergelijken), lengte bijleren, volgend stuk.
static void stuk_doorgang(int per) {
  if (per <= 0 || per > N_STUK) { stuk_k = -1; return; }
  if (stuk_k >= 0 && stuk_d > 0.3f) {
    int k = stuk_k;
    if (stuk_len[k] > 0 && fabsf(stuk_d / stuk_len[k] - 1) > 0.12f) {   // klopt niet: ander stuk?
      int kb = -1; float best = 0.12f;
      for (int j = 0; j < per; j++)
        if (stuk_len[j] > 0 && fabsf(stuk_d / stuk_len[j] - 1) < best) { best = fabsf(stuk_d / stuk_len[j] - 1); kb = j; }
      if (kb >= 0) k = kb;
      else { stuk_k = 0; stuk_d = 0; return; }                         // telfout/afgesneden: niet bijleren
    }
    stuk_len[k] = stuk_len[k] > 0 ? 0.8f * stuk_len[k] + 0.2f * stuk_d : stuk_d;
    stuk_k = (k + 1) % per;
  } else stuk_k = 0;                                                  // eerste doorgang na START
  stuk_d = 0;
}

// Na een foutloze ronde: elke zone mag weer 2 % sneller (tot ze niets meer beperkt en verdwijnt).
static void zones_ontspan() {
  for (int i = 0; i < n_zones; i++) {
    zones[i].vmax *= 1.02f;
    if (zones[i].vmax >= regelaar.p.v_recht) { zones[i] = zones[--n_zones]; i--; }
  }
}

// Rondetijden: elke regelcyclus tijdens het rijden. Telt een doorgang op de stijgende flank van 'kruispunt'.
static void rondetijd(uint32_t nu, float dt) {
  ronde_afstand += 0.5f * (v_links + v_rechts) * dt;
  stuk_d += 0.5f * (v_links + v_rechts) * dt;
  float vz = 99;
  if (stuk_k >= 0 && regelaar.p.autosnel > 0 && regelaar.p.leer < 0.5f)
    for (int i = 0; i < n_zones; i++)
      if (zones[i].k == stuk_k && stuk_d >= zones[i].van && stuk_d <= zones[i].tot && zones[i].vmax < vz) vz = zones[i].vmax;
  regelaar.v_zone = vz;
  if (!laatste.lijn) ronde_kwijt = true;
  else if (fabsf(laatste.positie_mm) > ronde_maxfout) ronde_maxfout = fabsf(laatste.positie_mm);
  if (laatste.lijn) {
    int s = laatste.positie_mm > 4 ? 1 : (laatste.positie_mm < -4 ? -1 : 0);
    if (s && s != ronde_teken) { if (ronde_teken) ronde_wissels++; ronde_teken = s; }
  }
  bool flank = laatste.kruispunt && !kruis_vorig;
  kruis_vorig = laatste.kruispunt;
  int per = (int)lroundf(regelaar.p.kruisronde);
  if (per <= 0 || !flank || nu - t_doorgang < KRUIS_DENDER_US) return;
  t_doorgang = nu;
  stuk_doorgang(per);
  if (kruis_n < 0) {                     // eerste doorgang na START: klok start (ronde 0)
    kruis_n = 0; t_ronde_start = nu; ronde_afstand = 0; ronde_maxfout = 0; ronde_kwijt = false; ronde_wissels = 0;
    comms::overal("RONDE 0: klok gestart\n");
    return;
  }
  if (++kruis_n < per) return;
  kruis_n = 0;
  const lf::Params &p = regelaar.p;
  ronde_nr++;
  // Telfout: een kruispunt te veel gezien (halve ronde) of gemist (dubbele ronde). De encoderlengte hangt
  // niet af van de snelheid: ligt ze ver naast de echte baanlengte, dan is het geen ronde. Niet bewaren,
  // geen beste, en autosnel past niets aan. (Encoders meten +-10 % naast de echte lengte: ruime marge.)
  if (p.baanlengte > 0.5f && (ronde_afstand < 0.6f * p.baanlengte || ronde_afstand > 1.5f * p.baanlengte)) {
    snprintf(tekst, sizeof(tekst), "RONDE %u: telfout (%.2f m gereden, baan %.2f m): niet geteld\n",
             ronde_nr, ronde_afstand, p.baanlengte);
    comms::overal(tekst);
    t_ronde_start = nu; ronde_afstand = 0; ronde_maxfout = 0; ronde_kwijt = false; ronde_wissels = 0;
    return;
  }
  Ronde &r = rondes[n_rondes % N_RONDES];
  r = Ronde{ronde_nr, (nu - t_ronde_start) * 1e-6f, ronde_afstand, p.kp, p.ki, p.kd, p.v_bocht, p.v_recht, vbat};
  n_rondes++;
  t_ronde_start = nu; ronde_afstand = 0;
  bool beste = ronde_beste <= 0 || r.t < ronde_beste;
  if (beste) ronde_beste = r.t;
  snprintf(tekst, sizeof(tekst), "RONDE %u: %.3f s  %.2f m  %.2f m/s%s\n", r.nr, r.t, r.lengte,
           ronde_v(r), beste ? "  (beste)" : "");
  comms::overal(tekst);
  autosnel_na_ronde(r.lengte);
  ronde_maxfout = 0; ronde_kwijt = false; ronde_wissels = 0;
}

// rondes: tabel (seriele monitor / telnet / terminal op de gsm); rondes csv: zelfde data voor de webpagina.
static void toon_rondes(bool csv) {
  int eerste = n_rondes > N_RONDES ? n_rondes - N_RONDES : 0;
  int n;
  if (csv) n = snprintf(tekst, sizeof(tekst), "nr,tijd_s,lengte_m,v_ms,vbocht,vrecht,kp,ki,kd,vbat\n");
  else n = snprintf(tekst, sizeof(tekst), "rondetijden (kruisronde %d, laatste %d bewaard)\n"
                    "  nr   tijd s lengte m  v m/s vbocht vrecht      kp      ki      kd  vbat\n",
                    (int)lroundf(regelaar.p.kruisronde), N_RONDES);
  for (int i = eerste; i < n_rondes && n < (int)sizeof(tekst) - 100; i++) {
    const Ronde &r = rondes[i % N_RONDES];
    float v = ronde_v(r);
    n += snprintf(tekst + n, sizeof(tekst) - n,
                  csv ? "%u,%.3f,%.2f,%.2f,%.2f,%.2f,%.4f,%.4f,%.4f,%.2f\n"
                      : "%4u %8.3f %8.2f %6.2f %6.2f %6.2f %7.4f %7.4f %7.4f %5.2f\n",
                  r.nr, r.t, r.lengte, v, r.vbo, r.vre, r.kp, r.ki, r.kd, r.vbat);
  }
  if (!csv) {
    if (n_rondes == 0) snprintf(tekst + n, sizeof(tekst) - n, "  (nog geen rondes%s)\n",
                                regelaar.p.kruisronde < 0.5f ? ": kruisronde staat op 0 = uit" : "");
    else snprintf(tekst + n, sizeof(tekst) - n, "beste %.3f s\n", ronde_beste);
  }
  comms::schrijf(tekst);
}

static void toon_sensoren() {
  lf::SensorUit s = regelaar.sensor.verwerk(refl, regelaar.p);
  int n = snprintf(tekst, sizeof(tekst), "aan  ");
  for (int i = 0; i < 8; i++) n += snprintf(tekst + n, sizeof(tekst) - n, "%5u", hw::adc_aan[i]);
  n += snprintf(tekst + n, sizeof(tekst) - n, "\nuit  ");
  for (int i = 0; i < 8; i++) n += snprintf(tekst + n, sizeof(tekst) - n, "%5u", hw::adc_uit[i]);
  n += snprintf(tekst + n, sizeof(tekst) - n, "\nrefl ");
  for (int i = 0; i < 8; i++) n += snprintf(tekst + n, sizeof(tekst) - n, "%5.0f", refl[i]);
  n += snprintf(tekst + n, sizeof(tekst) - n, "\nnorm ");
  for (int i = 0; i < 8; i++) n += snprintf(tekst + n, sizeof(tekst) - n, "%5.0f", s.norm[i]);
  snprintf(tekst + n, sizeof(tekst) - n, "\npositie %.1f mm  lijn %s%s\n", s.positie_mm, s.lijn ? "ja" : "NEE",
           s.kruispunt ? "  (kruispunt)" : "");
  comms::schrijf(tekst);
}

static void commando(char *regel) {
  char *w[6];
  int n = lf::splits(regel, w, 6);
  if (n == 0) return;
  if (lf::param_commando(regelaar.p, n, w, tekst, sizeof(tekst))) {
    comms::schrijf(tekst);
    if (!strcmp(w[0], "set")) {            // EEPROM: elke wijziging meteen bewaren (tijdens het rijden: bij het stoppen)
      if (toestand == RIJDEN) te_bewaren = true;
      else opslag::bewaar(regelaar.p, regelaar.sensor.kal);
    }
    return;
  }
  if (!strcmp(w[0], "help")) comms::schrijf(HELP);
  else if (!strcmp(w[0], "start")) start();
  else if (!strcmp(w[0], "stop")) stop("commando", 1);
  else if (!strcmp(w[0], "klaar")) stop("klaar (definitief, autotune past niets aan)", 0);
  else if (!strcmp(w[0], "debug") && n > 1 && !strcmp(w[1], "all")) {
    if (n == 2) debug_alles_toon();
    else { debug_alles = !strcmp(w[2], "on"); if (debug_alles) debug_alles_kop(); else comms::schrijf("ok\n"); }
  }
  else if (!strcmp(w[0], "debug") && n > 1) {
    regelaar.p.debug = !strcmp(w[1], "on");
    if (regelaar.p.debug < 0.5f) debug_alles = false;   // debug off zet alles uit
    comms::schrijf("ok\n");
  }
  else if (!strcmp(w[0], "debug")) {       // zoals in de cursus: cyclustijd + langste rekentijd sinds de vorige 'debug'
    snprintf(tekst, sizeof(tekst), "cycle time: %lu us | calculation time (max): %lu us\n",
             (unsigned long)regelaar.p.cyclus_us, (unsigned long)cyclus_max_us);
    cyclus_max_us = 0;
    comms::schrijf(tekst);
  }
  else if (!strcmp(w[0], "invert")) {
    int k = -1;
    for (int i = 0; i < hw::N_OMK; i++) if (n > 1 && !strcmp(w[1], hw::OMK_NAAM[i])) k = i;
    if (k >= 0) { hw::omkeer[k] = !hw::omkeer[k]; opslag::bewaar_omkeer(hw::omkeer, hw::N_OMK); }
    int pos = snprintf(tekst, sizeof(tekst), "omgekeerd:");
    for (int i = 0; i < hw::N_OMK; i++) pos += snprintf(tekst + pos, sizeof(tekst) - pos, " %s=%d", hw::OMK_NAAM[i], hw::omkeer[i]);
    snprintf(tekst + pos, sizeof(tekst) - pos, "%s\n", k < 0 ? "  (gebruik: invert sensor|motorl|motorr|encl|encr)" : "  (bewaard)");
    comms::schrijf(tekst);
  }
  else if (!strcmp(w[0], "save")) { opslag::bewaar(regelaar.p, regelaar.sensor.kal); comms::schrijf("bewaard\n"); }
  else if (!strcmp(w[0], "load")) comms::schrijf(opslag::laad(regelaar.p, regelaar.sensor.kal) ? "geladen\n" : "niets bewaard\n");
  else if (!strcmp(w[0], "reset")) { regelaar.p = lf::Params(); comms::schrijf("standaardwaarden (kalibratie behouden, nog niet bewaard)\n"); }
  else if (!strcmp(w[0], "kaart")) {   // kaart: toon wat hij geleerd heeft; kaart wis: opnieuw verkennen
    lf::Kaart &kt = regelaar.kaart;
    if (n > 1 && !strcmp(w[1], "wis")) { kt.wis(); beslissing = false; comms::schrijf("kaart gewist: volgende rit is weer een verkenningsronde\n"); }
    else if (n > 1 && (!strcmp(w[1], "goed") || !strcmp(w[1], "fout"))) {
      beslissing = false;
      if (kt.fase != 2) comms::schrijf("nog geen kaart: eerst een volledige ronde rijden met leer aan\n");
      else if (w[1][0] == 'g') { kt.bewaar_goed(); comms::schrijf("kaart: huidige stand bewaard als nieuwe beste\n"); }
      else { kt.markeer_fout(regelaar.p); comms::schrijf("kaart: terug naar de beste ronde, waar hij stopte nu trager\n"); }
    }
    else {
      snprintf(tekst, sizeof(tekst), "fase %d (0 verkennen, 2 kaart bekend), positie %s, ronde %.2f m, rondes %d\n"
               "laatste %.2f s, vorige %.2f s, beste %.2f s, grip %.2f m/s2, top %.2f m/s\n",
               kt.fase, kt.zeker ? "zeker" : "zoeken", kt.lengte_m(), kt.ronde, kt.laatste, kt.vorige, kt.beste, kt.grip, kt.vtop);
      comms::schrijf(tekst);
    }
  }
  else if (!strcmp(w[0], "cal") && n > 1 && !strcmp(w[1], "stop")) {
    toestand = STIL;
    opslag::bewaar(regelaar.p, regelaar.sensor.kal);
    comms::schrijf("kalibratie klaar en bewaard\n");
  }
  else if (!strcmp(w[0], "cal")) { stop("kalibreren"); regelaar.sensor.kal_start(); toestand = KALIBREREN;
                                   comms::schrijf("schuif de robot over de lijn, daarna 'cal stop'\n"); }
  else if (!strcmp(w[0], "calibrate") && n > 1) {
    // gemiddelde van 64 metingen: een losse uitschieter mag de kalibratie niet bepalen
    float gem[lf::N_SENSOR] = {0}, r[lf::N_SENSOR];
    for (int k = 0; k < 64; k++) {
      hw::sensoren_lees(r, regelaar.p.led_diff > 0.5f, (uint32_t)regelaar.p.led_wacht_us);
      for (int i = 0; i < lf::N_SENSOR; i++) gem[i] += r[i] / 64.0f;
    }
    lf::Kalibratie &k = regelaar.sensor.kal;
    int pos = 0;
    if (!strcmp(w[1], "white") || !strcmp(w[1], "black")) {
      bool wit = w[1][0] == 'w';
      if (wit) regelaar.sensor.kal_wit(gem); else regelaar.sensor.kal_zwart(gem);
      pos = snprintf(tekst, sizeof(tekst), "%s ok (bewaard):", wit ? "wit" : "zwart");
      for (int i = 0; i < lf::N_SENSOR; i++) pos += snprintf(tekst + pos, sizeof(tekst) - pos, " %.0f", gem[i]);
    } else if (!strcmp(w[1], "line")) {
      // robot stil met de lijn onder het midden: de donkerste sensor bepaalt hoe zwart de lijn is
      // t.o.v. wit; die verhouding geldt voor alle sensoren (eerst 'calibrate white' op wit papier)
      int d = 0;
      for (int i = 1; i < lf::N_SENSOR; i++) if (gem[i] / k.wit[i] < gem[d] / k.wit[d]) d = i;
      float verh = gem[d] / k.wit[d];
      for (int i = 0; i < lf::N_SENSOR; i++) k.zwart[i] = k.wit[i] * verh;
      pos = snprintf(tekst, sizeof(tekst), "lijn ok (bewaard): sensor %d ziet %.0f %% van wit", d + 1, verh * 100);
    } else {
      comms::schrijf("gebruik: calibrate white | black | line\n");
      return;
    }
    opslag::bewaar(regelaar.p, k);
    snprintf(tekst + pos, sizeof(tekst) - pos, "\n");
    comms::schrijf(tekst);
  }
  else if (!strcmp(w[0], "sensors")) toon_sensoren();
  else if (!strcmp(w[0], "rondes") && n > 1 && !strcmp(w[1], "wis")) {
    n_rondes = 0; ronde_nr = 0; ronde_beste = 0;
    comms::schrijf("rondes gewist\n");
  }
  else if (!strcmp(w[0], "rondes")) toon_rondes(n > 1 && !strcmp(w[1], "csv"));
  else if (!strcmp(w[0], "zones") && n > 1 && !strcmp(w[1], "wis")) {
    n_zones = 0; for (int j = 0; j < N_STUK; j++) stuk_len[j] = 0;
    comms::schrijf("zones + stuklengtes gewist\n");
  }
  else if (!strcmp(w[0], "zones")) {
    int m = snprintf(tekst, sizeof(tekst), "stukken (m): %.2f %.2f %.2f %.2f | nu stuk %d op %.2f m\n",
                     stuk_len[0], stuk_len[1], stuk_len[2], stuk_len[3], stuk_k + 1, stuk_d);
    for (int i = 0; i < n_zones && m < (int)sizeof(tekst) - 80; i++)
      m += snprintf(tekst + m, sizeof(tekst) - m, "zone %d: stuk %d, %.2f-%.2f m, max %.2f m/s\n",
                    i + 1, zones[i].k + 1, zones[i].van, zones[i].tot, zones[i].vmax);
    if (!n_zones) snprintf(tekst + m, sizeof(tekst) - m, "(nog geen gevarenzones)\n");
    comms::schrijf(tekst);
  }
  else if (!strcmp(w[0], "status")) {
    snprintf(tekst, sizeof(tekst), "vbat %.2f V | positie %.1f mm | v_links %.2f v_rechts %.2f m/s | "
             "encoders %d %d | cyclus max %lu us | rekentijd %lu us | toestand %d | uptime %lu s | reset: %s\n",
             vbat, laatste.positie_mm, v_links, v_rechts, hw::encoder_tellen(0), hw::encoder_tellen(1),
             (unsigned long)cyclus_max_us, (unsigned long)reken_us, toestand, (unsigned long)(millis() / 1000), reset_reden);
    cyclus_max_us = 0;
    comms::schrijf(tekst);
  }
  else if (!strcmp(w[0], "motor") && n >= 3) {
    if (toestand == RIJDEN) stop("motortest");
    float duty = atof(w[2]);
    int ms = n > 3 ? atoi(w[3]) : 500;
    bool links = w[1][0] == 'l';
    hw::motoren(links ? duty : 0, links ? 0 : duty, true);
    delay(constrain(ms, 0, 3000));
    hw::motoren(0, 0, false);
    snprintf(tekst, sizeof(tekst), "encoders na test: %d %d\n", hw::encoder_tellen(0), hw::encoder_tellen(1));
    comms::schrijf(tekst);
  }
  else { comms::schrijf("onbekend commando, typ 'help'\n"); }
}

// Live meetwaarden voor de webpagina (JSON). Rekent de normalisatie zelf uit, zonder de sensortoestand te wijzigen.
static int status_json(char *buf, int len) {
  const lf::Kalibratie &k = regelaar.sensor.kal;
  float norm[lf::N_SENSOR];
  int n_zwart = 0;
  normaliseer(norm);   // toon wat de regelaar ziet
  for (int i = 0; i < lf::N_SENSOR; i++) if (norm[i] > regelaar.p.lijn_drempel) n_zwart++;
  int p = snprintf(buf, len, "{\"t\":%d,\"vbat\":%.2f,\"vmin\":%.2f,\"pos\":%.1f,\"lijn\":%s,\"kruis\":%s,"
                   "\"vl\":%.2f,\"vr\":%.2f,\"encl\":%d,\"encr\":%d,\"cyc\":%lu,\"cycmax\":%lu",
                   (int)toestand, vbat, regelaar.p.vbat_min, laatste.positie_mm, laatste.lijn ? "true" : "false",
                   n_zwart >= lf::N_SENSOR - 1 ? "true" : "false", v_links, v_rechts, hw::encoder_tellen(0),
                   hw::encoder_tellen(1), (unsigned long)regelaar.p.cyclus_us, (unsigned long)cyclus_max_web);
  cyclus_max_web = 0;
  p += snprintf(buf + p, len - p, ",\"vbo\":%.2f,\"vre\":%.2f,\"leer\":%d", regelaar.p.v_bocht, regelaar.p.v_recht,
                regelaar.p.leer > 0.5f ? 1 : 0);
  const lf::Kaart &kt = regelaar.kaart;
  p += snprintf(buf + p, len - p, ",\"mf\":%d,\"mz\":%d,\"ml\":%.2f,\"mp\":%.2f,\"mr\":%d,\"mt\":%.2f,\"mv\":%.2f,\"mb\":%.2f,\"me\":%.0f,\"mk\":%d,\"mg\":%.2f,\"mvt\":%.2f,\"mvp\":%.2f",
                kt.fase, kt.zeker ? 1 : 0, kt.lengte_m(), kt.pos_cel * lf::Kaart::DS, kt.ronde, kt.laatste, kt.vorige, kt.beste,
                kt.laatste_emax, kt.laatste_kwijt, kt.grip, kt.vtop, kt.v_plan_nu);
  bool sv = beslissing && toestand == STIL && regelaar.p.leer > 0.5f && kt.fase == 2;
  p += snprintf(buf + p, len - p, ",\"sr\":%d,\"sv\":%d,\"sn\":%lu", stop_reden, sv ? 1 : 0, (unsigned long)stop_nr);
  // rondetijden (lt laatste, lb beste, ln aantal), laatste melding (mn volgnummer), uptime (s) en resetreden
  float lt = n_rondes ? rondes[(n_rondes - 1) % N_RONDES].t : 0;
  p += snprintf(buf + p, len - p, ",\"lt\":%.3f,\"lb\":%.3f,\"ln\":%u,\"mn\":%lu,\"msg\":\"%s\",\"up\":%lu,\"rst\":\"%s\"",
                lt, ronde_beste, n_rondes, (unsigned long)melding_nr, melding, (unsigned long)(millis() / 1000), reset_reden);
  const float *rij[4] = {norm, refl, k.wit, k.zwart};
  const char *naam[4] = {"norm", "refl", "kw", "kz"};
  for (int r = 0; r < 4; r++) {
    p += snprintf(buf + p, len - p, ",\"%s\":[", naam[r]);
    for (int i = 0; i < lf::N_SENSOR; i++) p += snprintf(buf + p, len - p, "%s%.0f", i ? "," : "", rij[r][i]);
    p += snprintf(buf + p, len - p, "]");
  }
  p += snprintf(buf + p, len - p, ",\"inv\":{");
  for (int i = 0; i < hw::N_OMK; i++) p += snprintf(buf + p, len - p, "%s\"%s\":%d", i ? "," : "", hw::OMK_NAAM[i], hw::omkeer[i]);
  p += snprintf(buf + p, len - p, "}}");
  return p;
}

// Waarom startte de ESP32 (opnieuw) op? Brownout = spanning zakte weg (batterij bijna leeg of storing van de motoren).
static const char *reden_tekst(esp_reset_reason_t r) {
  switch (r) {
    case ESP_RST_POWERON:   return "aanzetten";
    case ESP_RST_EXT:       return "resetknop";
    case ESP_RST_SW:        return "software";      // ESP.restart(), nieuwe firmware via wifi
    case ESP_RST_PANIC:     return "crash";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:       return "watchdog";
    case ESP_RST_DEEPSLEEP: return "deepsleep";
    case ESP_RST_BROWNOUT:  return "brownout";
    default:                return "onbekend";
  }
}

void setup() {
  comms::init();
  reset_reden = reden_tekst(esp_reset_reason());
  snprintf(comms::welkom, sizeof(comms::welkom), "laatste RESET: reden %s\n", reset_reden);
  snprintf(tekst, sizeof(tekst), "\nRESET: opgestart, reden: %s%s\n", reset_reden,
           !strcmp(reset_reden, "brownout") ? " (spanning zakte weg: batterij of storing)" : "");
  Serial.print(tekst);
  hw::sensoren_init();
  hw::motoren_init();
  hw::encoders_init();
  hw::knop_init();
  if (!opslag::laad(regelaar.p, regelaar.sensor.kal)) Serial.println("geen bewaarde instellingen: standaardwaarden");
  opslag::laad_omkeer(hw::omkeer, hw::N_OMK);
  hw::led(20, 0, 0);
  t_vorige = micros();
  web::init(commando, status_json, regelaar.p);
  Serial.println("linefollower klaar. Gsm: wifi 'linefollower', dan http://192.168.4.1  |  of typ 'help'.");
}

void loop() {
  if (char *regel = comms::lees_regel()) commando(regel);
  web::loop();                                         // bedieningspagina (niet-blokkerend)
  if (hw::knop()) { if (toestand == RIJDEN) stop("knop", 1); else start(); }

  uint32_t nu = micros();
  if (nu - t_vorige < (uint32_t)regelaar.p.cyclus_us) return;
  float dt = (nu - t_vorige) * 1e-6f;
  t_vorige = nu;

  // --- elke cyclus: meten, regelen, sturen
  hw::sensoren_lees(refl, regelaar.p.led_diff > 0.5f, (uint32_t)regelaar.p.led_wacht_us);
  hw::encoders_snelheid(dt, v_links, v_rechts);
  if (++n_cycli % 20 == 0) vbat = hw::vbat_lees();

  if (toestand == KALIBREREN) { regelaar.sensor.kal_stap(refl); hw::led(0, 0, 30); }

  lf::Ingang in;
  memcpy(in.refl, refl, sizeof(refl));
  in.dt = dt; in.vbat = vbat; in.v_links = v_links; in.v_rechts = v_rechts;
  laatste = regelaar.stap(in);
  if (toestand == RIJDEN) hw::motoren(laatste.duty_links, laatste.duty_rechts, true);
  // rekentijd van de regeling zelf: meten -> rekenen -> motoren. Webserver en commando's (voor de cyclus)
  // en meldingen/logging/led (hieronder) tellen niet mee. Ook in stilstand gemeten: dan weigert START al.
  reken_us = micros() - nu;
  // Stoppen pas boven 2x de cyclustijd: iets erboven is veilig (de PID rekent met de gemeten dt).
  if (reken_us <= 2 * (uint32_t)regelaar.p.cyclus_us) n_te_traag = 0;
  else if (n_te_traag < 255) n_te_traag++;

  if (toestand == RIJDEN) {
    rondetijd(nu, dt);
    t_kwijt = laatste.lijn ? 0 : t_kwijt + dt;
    t_laagbat = vbat < regelaar.p.vbat_min ? t_laagbat + dt : 0;
    if (t_kwijt > 0.5f) stop("lijn kwijt", 2);
    else if (t_laagbat > 1.0f) stop("batterij leeg");
    else if (n_te_traag >= 3) {          // 3 cycli na elkaar te traag: geen losse uitschieter
      char r[80];
      snprintf(r, sizeof(r), "rekentijd %lu us > 2x cyclustijd %lu us (verhoog 'set cycle')",
               (unsigned long)reken_us, (unsigned long)regelaar.p.cyclus_us);
      stop(r);
    }
    else hw::led(0, 30, 0);
  } else if (toestand == STIL) {
    hw::motoren(0, 0, false);
    hw::led(vbat < regelaar.p.vbat_min ? 40 : 20, vbat < regelaar.p.vbat_min ? 20 : 0, 0);
  }

  // --- meetwaarden voor afstellen (elke 20 ms): t, positie, v_doel, v_links, v_rechts, duty L, duty R, vbat
  if (regelaar.p.debug > 0.5f && n_cycli % 20 == 0) {
    snprintf(tekst, sizeof(tekst), "%lu,%.1f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n", (unsigned long)millis(),
             laatste.positie_mm, laatste.v_doel, v_links, v_rechts, laatste.duty_links, laatste.duty_rechts, vbat);
    comms::overal(tekst);
  }
  // --- debug all on: alle waarden en tussenresultaten (om de 100 ms, na de regeling)
  if (debug_alles && millis() - t_debug_alles >= 100) { t_debug_alles = millis(); debug_alles_regel(); }
  uint32_t duur = micros() - nu;
  if (duur > cyclus_max_us) cyclus_max_us = duur;
  if (duur > cyclus_max_web) cyclus_max_web = duur;
}
