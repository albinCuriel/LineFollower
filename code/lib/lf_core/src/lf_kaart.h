// lf_kaart.h - baan leren (track mapping) en snelheid per stuk plannen.
//
// Ronde 1 (verkennen): de robot rijdt met de gewone regelaar en tekent met de encoders de baan op als
// bochtigheid kappa (1/m) per cel van 2 cm. Hij houdt ook zijn positie bij (dead reckoning).
// Ronde gevonden: positie en richting zijn terug bij de start EN het bochtenpatroon van het begin herhaalt
// zich (genormaliseerde kruiscorrelatie). Dan kent hij de rondelengte en de kaart.
// Daarna: hij weet waar hij is (cel op de kaart), stelt dat elke 0,5 m bij door het patroon van de laatste
// meter te vergelijken met de kaart, en plant de snelheid: v = sqrt(grip / kappa) per cel, met een
// remzone voor elke bocht (achterwaartse pass: v^2 = v_volgende^2 + 2 * a_rem * afstand).
// Leren na elke ronde: rondetijd vergelijken met de vorige en de beste. Waar de lijn ver van het midden
// kwam of kwijt was: op die plek trager. Een foutloze ronde: overal iets sneller. Slechter dan de beste
// en fouten: terug naar de instellingen van de beste ronde. De sensor blijft scheidsrechter: ligt de lijn
// toch aan de rand, dan remt de regelaar meteen, wat de kaart ook zegt.
//
// Portable C++ (geen Arduino): draait op de ESP32 en in de simulatie (simulatie/sim_kaart.py).
#pragma once
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "lf_params.h"

namespace lf {

class Kaart {
 public:
  static const int NMAX = 1500;            // 1500 cellen x 2 cm = 30 m opname
  static constexpr float DS = 0.02f;       // celgrootte (m)
  static const int W_ZOEK = 75;            // venster voor ronde bevestigen / globaal zoeken (1,5 m)
  static const int W_MAX = 250;            // langste venster om een ronde te bevestigen (5 m)
  static const int W_BIJ = 50;             // venster voor bijstellen tijdens het rijden (1 m)
  static const int HN = 128;               // geschiedenis van gemeten kappa (2,56 m)

  // --- toestand (lezen voor de webpagina)
  int fase = 0;                // 0 = verkennen, 1 = ronde gevonden (bevestigen), 2 = kaart bekend
  bool zeker = false;          // positie op de kaart bekend
  int n_cel = 0;               // rondelengte in cellen
  int pos_cel = 0;             // huidige cel op de kaart
  int ronde = 0;               // aantal geldige rondes (ronde 1 = verkenning)
  float laatste = 0, vorige = 0, beste = 0;   // rondetijden (s)
  float laatste_emax = 0;      // grootste lijnfout in de laatste ronde (mm)
  int laatste_kwijt = 0;       // aantal keer lijn kwijt in de laatste ronde
  float grip = 0, vtop = 0;    // geleerde laterale grip (m/s^2) en topsnelheid (m/s)
  float v_plan_nu = 0;
  float dbg_W = 0, dbg_sd = 0, dbg_c = 0, dbg_cand = 0, dbg_d = 0;   // laatste ronde-bevestiging (diagnose)

  float lengte_m() const { return n_cel * DS; }
  float gereden_m() const { return idx * DS; }   // opgenomen afstand in de verkenning
  float pos_x() const { return x; }
  float pos_y() const { return y; }
  float richting() const { return th; }
  int n_run() const { return idx < NMAX ? idx : NMAX; }
  float run_x(int i) const { return px[i]; }
  float run_y(int i) const { return py[i]; }
  float run_k(int i) const { return kap_run[i]; }

  // Begin van een rit. De kaart blijft bewaard (tot reset), de positie op de kaart moet opnieuw gezocht.
  void start() {
    x = y = th = 0; acc_th = acc_s = 0; idx = 0; n_hist = 0; t_rit = 0;
    best_d = 1e9f; in_zone = false; in_vorm = false; vorm_c = 0; cand = -1; n_kand = 0; missers = 0; tot_bij = 0;
    lap_geldig = false; t_lap = 0; lap_emax = 0; lap_kwijt = 0; was_kwijt = false;
    if (fase == 2) zeker = false; else { fase = 0; zeker = false; }
  }
  void wis() { fase = 0; zeker = false; n_cel = 0; ronde = 0; laatste = vorige = beste = 0; start(); }
  // Keuze na een stop (webpagina): wat hij nu kent was goed -> dit wordt de nieuwe 'beste', hij bouwt daarop verder.
  void bewaar_goed() {
    if (fase != 2 || n_cel <= 0) return;
    grip_b = grip; vtop_b = vtop; memcpy(fac_b, fac, sizeof(float) * n_cel);
  }
  // Keuze na een stop: hij deed het fout -> terug naar de beste ronde en de plek waar hij stopte trager maken.
  // pos_cel is waar hij stilstaat: de fout (en waar hij had moeten remmen) ligt vooral daarvoor, dus 50 cm
  // ervoor tot 20 cm erna. (Na een stop zet start() 'zeker' al op false, pos_cel blijft de laatste plek.)
  void markeer_fout(const Params &p) {
    if (fase != 2 || n_cel <= 0) return;
    grip = grip_b; vtop = vtop_b; memcpy(fac, fac_b, sizeof(float) * n_cel);
    for (int j = -25, k = 0; j <= 10 && k < n_cel; j++, k++) {   // k: korte baan niet dubbel straffen
      int i = ((pos_cel + j) % n_cel + n_cel) % n_cel;
      float v = fac[i] * 0.85f;
      fac[i] = v < 0.5f ? 0.5f : v;
    }
    plan(p);
  }

  // Elke regelcyclus tijdens het rijden. Geeft de geplande snelheid (m/s) of -1 als er (nog) geen plan is.
  float stap(float dt, float vl, float vr, float fout_mm, bool lijn, const Params &p) {
    float v = 0.5f * (vl + vr);
    if (v < 0) v = 0;
    float w = (vr - vl) / SPOOR_M;
    float ds = v * dt;
    th += w * dt;
    x += ds * cosf(th); y += ds * sinf(th);
    acc_th += w * dt; acc_s += ds;
    t_rit += dt; t_lap += dt;

    float af = fabsf(fout_mm);
    if (zeker) {
      if (af > lap_emax) lap_emax = af;
      uint8_t e = (uint8_t)(af > 250 ? 250 : af);
      if (e > emax[pos_cel]) emax[pos_cel] = e;
      if (!lijn) emax[pos_cel] = 255;
    }
    if (!lijn && !was_kwijt) lap_kwijt++;
    was_kwijt = !lijn;

    while (acc_s >= DS) {                         // nieuwe cel van 2 cm
      float k = acc_th / acc_s;
      float rest = (acc_s - DS) / acc_s;
      acc_th *= rest; acc_s -= DS;
      nieuwe_cel(k, p);
    }
    if (fase != 2 || !zeker) { v_plan_nu = -1; return -1; }
    // vooruitkijken: de motoren hebben tijd nodig om te remmen
    int look = 1 + (int)((v * 0.08f + 0.03f) / DS);
    float vp = vplan[pos_cel];
    for (int i = 1; i <= look; i++) { float q = vplan[(pos_cel + i) % n_cel]; if (q < vp) vp = q; }
    v_plan_nu = vp;
    return vp;
  }

 private:
  // rit
  float x = 0, y = 0, th = 0, acc_th = 0, acc_s = 0, t_rit = 0, t_lap = 0, lap_emax = 0;
  int idx = 0, n_hist = 0, cand = -1, missers = 0, tot_bij = 0, lap_kwijt = 0, n_kand = 0;
  static const int NKAND = 8;
  int kand[NKAND];
  float best_d = 1e9f;
  bool in_zone = false, lap_geldig = false, was_kwijt = false, in_vorm = false;
  float vorm_c = 0; int vorm_L = 0;
  float hist[HN];
  // opname ronde 1
  float kap_run[NMAX], px[NMAX], py[NMAX], tt[NMAX];
  // kaart
  float kap[NMAX], fac[NMAX], vplan[NMAX], fac_b[NMAX];
  uint8_t emax[NMAX];
  float grip_b = 0, vtop_b = 0;

  static float wrap(float a) { const float PI_F = 3.14159265f; while (a > PI_F) a -= 2 * PI_F; while (a < -PI_F) a += 2 * PI_F; return a; }

  // genormaliseerde kruiscorrelatie van a[0..n) en b[0..n); sd_a = spreiding van a (te vlak = niet bruikbaar)
  static float ncc(const float *a, const float *b, int n, float *sd_a = nullptr) {
    float ma = 0, mb = 0;
    for (int i = 0; i < n; i++) { ma += a[i]; mb += b[i]; }
    ma /= n; mb /= n;
    float sab = 0, saa = 0, sbb = 0;
    for (int i = 0; i < n; i++) { float da = a[i] - ma, db = b[i] - mb; sab += da * db; saa += da * da; sbb += db * db; }
    if (sd_a) *sd_a = sqrtf(saa / n);
    if (saa < 1e-6f || sbb < 1e-6f) return 0;
    return sab / sqrtf(saa * sbb);
  }
  // laatste n gemeten kappa's (oudste eerst)
  void recent(float *uit, int n) const {
    for (int i = 0; i < n; i++) uit[i] = hist[(n_hist - n + i) % HN];
  }
  // kaartvenster van n cellen dat eindigt op cel 'eind' (inclusief), rond de ronde heen
  void kaartvenster(float *uit, int n, int eind) const {
    for (int i = 0; i < n; i++) uit[i] = kap[((eind - n + 1 + i) % n_cel + n_cel) % n_cel];
  }

  void nieuwe_cel(float k, const Params &p) {
    hist[n_hist % HN] = k; n_hist++;
    if (fase < 2) {
      if (idx < NMAX) { kap_run[idx] = k; px[idx] = x; py[idx] = y; tt[idx] = t_rit; }
      idx++;
      zoek_ronde(p);
      return;
    }
    if (zeker) {
      pos_cel = (pos_cel + 1) % n_cel;
      if (pos_cel == 0) ronde_klaar(p);
      if (++tot_bij >= 25) { tot_bij = 0; bijstellen(); }
    } else if (n_hist >= W_ZOEK && n_hist % 5 == 0) {
      globaal_zoeken();
    }
  }

  // --- ronde 1: terug bij de start?
  void zoek_ronde(const Params &p) {
    if (idx >= NMAX) return;                       // te lang: geen ronde gevonden, gewoon reactief rijden
    int i = idx - 1;
    // 1) terug in de buurt van de start (positie + richting)? Elke doorkomst wordt een kandidaat.
    //    Dit loopt altijd door, ook terwijl oudere kandidaten nog gecontroleerd worden.
    if (i * DS >= 2.0f) {
      float d = hypotf(px[i], py[i]);
      bool dichtbij = d < 0.35f && fabsf(wrap(th)) < 0.6f;
      if (dichtbij) { in_zone = true; if (d < best_d) { best_d = d; cand = i; } }
      else if (in_zone) {
        in_zone = false;
        voeg_kandidaat_toe(cand);
        best_d = 1e9f; cand = -1;
      }
    }
    // 1b) vorm: lijkt het stuk dat nu eindigt op het begin van de rit? Werkt ook als de encoders wat
    //     scheef tellen (2 % verschil in wieldiameter = na één ronde tientallen graden richtingsfout, dan
    //     klopt "terug bij de start" niet meer, maar het bochtenpatroon blijft herkenbaar).
    const int WV = 100, OFFV = 50;
    if (i >= OFFV + WV + 100 && i % 5 == 0) {
      int Lc = i + 1 - WV - OFFV;
      float c = ncc(kap_run + OFFV, kap_run + Lc + OFFV, WV);
      if (c > 0.85f) { if (!in_vorm || c > vorm_c) { vorm_c = c; vorm_L = Lc; } in_vorm = true; }
      else if (in_vorm) { in_vorm = false; voeg_kandidaat_toe(vorm_L); }
    }
    fase = n_kand > 0 ? 1 : 0;
    if (!n_kand) return;
    // 2) oudste kandidaat bevestigen met het bochtenpatroon. Venster vanaf de start: minstens 3 m
    //    (herhalende S-bochten mogen niet volstaan) en lang genoeg om bochten te bevatten (tot 5 m).
    int W = 150;
    float sd = 0;
    const int OFF = 50;                            // eerste meter overslaan: optrekken en op de lijn zetten
    while (W < W_MAX) { ncc(kap_run + OFF, kap_run + OFF, W, &sd); if (sd > 1.5f) break; W += 25; }
    int k0 = kand[0];
    // Het venster moet langer zijn dan de ronde zelf: op een baan die twee keer langs bijna dezelfde
    // bochten komt (dubbele lus, parcours 3) lijkt een halve ronde anders op een volledige.
    if (W < k0 + k0 / 2) W = k0 + k0 / 2;
    if (k0 + OFF + W + 16 > NMAX) W = NMAX - k0 - OFF - 16;
    if (W < 100) { for (int j = 1; j < n_kand; j++) kand[j - 1] = kand[j]; n_kand--; return; }
    if (idx < k0 + OFF + W + 16 && idx < NMAX) return;   // wachten tot er een even lang stuk na de kandidaat ligt
    int L = k0;
    float beste_c = -2;
    for (int s = -15; s <= 15; s++) {
      int Lc = k0 + s;
      if (Lc < 50 || Lc + OFF + W > idx || Lc + OFF + W > NMAX) continue;
      float c = ncc(kap_run + OFF, kap_run + Lc + OFF, W);
      if (c > beste_c) { beste_c = c; L = Lc; }
    }
    dbg_W = W; dbg_sd = sd; dbg_c = beste_c; dbg_cand = k0 * DS;
    for (int j = 1; j < n_kand; j++) kand[j - 1] = kand[j];   // kandidaat afgehandeld
    n_kand--;
    // Valse ronde: volgende kandidaat. Geen controle op positie meer: die drijft af met de encoders,
    // het lange venster (1,5 ronde) is wat een halve ronde of een herhaalde S-bocht uitsluit.
    if (beste_c < 0.9f) return;
    // Is dit eigenlijk 2 (of 3) keer dezelfde ronde? (Op de echte baan werd de eerste kandidaat soms net
    // afgekeurd en dan een kaart van 2 rondes gemaakt: daarop vindt hij zijn plaats nooit terug, want beide
    // helften lijken even goed.) Dan de korte ronde nemen.
    for (int k = 3; k >= 2; k--) {
      int Lk = L / k;
      if (Lk < 100) continue;
      int Wk = Lk + Lk / 2;
      int n_ok = idx < NMAX ? idx : NMAX;
      if (OFF + Lk + 8 + Wk > n_ok) Wk = n_ok - OFF - Lk - 8;
      if (Wk < Lk) continue;
      float bc = -2; int bL = Lk;
      for (int s = -8; s <= 8; s++) {
        float c = ncc(kap_run + OFF, kap_run + OFF + Lk + s, Wk);
        if (c > bc) { bc = c; bL = Lk + s; }
      }
      if (bc > 0.85f) { L = bL; break; }
    }
    maak_kaart(L, p);
  }

  // kandidaat (rondelengte in cellen) in de wachtrij, oplopend gesorteerd, zonder dubbels
  void voeg_kandidaat_toe(int L) {
    if (L < 100) return;                           // ronde korter dan 2 m: geen echte baan
    for (int j = 0; j < n_kand; j++) if (abs(kand[j] - L) < 20) return;
    if (n_kand >= NKAND) return;
    int j = n_kand++;
    while (j > 0 && kand[j - 1] > L) { kand[j] = kand[j - 1]; j--; }
    kand[j] = L;
  }

  void maak_kaart(int L, const Params &p) {
    n_cel = L;
    for (int i = 0; i < L; i++) {                  // licht gladstrijken (encoderruis)
      float s = 0; int n = 0;
      for (int j = -2; j <= 2; j++) { int q = i + j; if (q >= 0 && q < idx && q < NMAX) { s += kap_run[q]; n++; } }
      kap[i] = s / n;
      fac[i] = 1; emax[i] = 0;
    }
    // Encoderdrift eruit: een gesloten ronde draait in totaal precies een veelvoud van 360 graden
    // (1 keer rond, of 0 keer bij een acht). Wat overblijft, is een wielen-die-scheef-tellen-fout,
    // gelijk verdeeld over de ronde: die trekken we van de kromming af.
    {
      const float TWEE_PI = 6.2831853f;
      float som = 0;
      for (int i = 0; i < L; i++) som += kap[i] * DS;
      float bias = (som - TWEE_PI * roundf(som / TWEE_PI)) / (L * DS);
      for (int i = 0; i < L; i++) kap[i] -= bias;
    }
    float kmax = 0.5f;
    for (int i = 0; i < L; i++) if (fabsf(kap[i]) > kmax) kmax = fabsf(kap[i]);
    grip = p.v_bocht * p.v_bocht * kmax;           // scherpste bocht = huidige bochtsnelheid
    vtop = p.v_recht;
    grip_b = grip; vtop_b = vtop; memcpy(fac_b, fac, sizeof(float) * L);
    plan(p);
    fase = 2; zeker = true;
    pos_cel = (idx - 1 - L) % L;                   // waar hij nu is
    // De bevestiging duurt meer dan 1 ronde: tel de volledige verkenningsrondes en start de klok van
    // de ronde waarin hij nu zit (anders telt de eerste geplande ronde de verkenning mee).
    int k = (idx - 1) / L;                         // aantal afgewerkte rondes
    if (k * L > NMAX) k = NMAX / L;
    ronde = k; laatste = tt[k * L - 1] - (k > 1 ? tt[(k - 1) * L - 1] : 0);
    vorige = k > 1 ? tt[(k - 1) * L - 1] - (k > 2 ? tt[(k - 2) * L - 1] : 0) : 0;
    beste = laatste < vorige || vorige <= 0 ? laatste : vorige;
    laatste_emax = lap_emax; laatste_kwijt = lap_kwijt;
    t_lap = t_rit - tt[k * L - 1]; lap_geldig = true; lap_emax = 0; lap_kwijt = 0;
  }

  void plan(const Params &p) {
    int n = n_cel;
    float amax_rem = p.leer_afstand > 0.5f ? p.leer_afstand : 2.0f;   // 'arem' (m/s^2)
    for (int i = 0; i < n; i++) {
      float km = 0;                                // scherpste bocht in een venster van +-8 cm
      for (int j = -4; j <= 4; j++) { float a = fabsf(kap[((i + j) % n + n) % n]); if (a > km) km = a; }
      float v = sqrtf(grip / (km > 0.05f ? km : 0.05f));
      if (v > vtop) v = vtop;
      v *= fac[i];
      vplan[i] = v < 0.15f ? 0.15f : v;
    }
    for (int k = 2 * n - 1; k >= 0; k--) {        // remzones voor de bochten (2x rond: sluit de lus)
      int i = k % n, j = (i + 1) % n;
      float vm = sqrtf(vplan[j] * vplan[j] + 2 * amax_rem * DS);
      if (vplan[i] > vm) vplan[i] = vm;
    }
  }

  // --- tijdens het rijden: positie op de kaart bijstellen met de laatste meter
  void bijstellen() {
    if (n_hist < W_BIJ) return;
    float a[W_BIJ], b[W_BIJ], sd = 0;
    recent(a, W_BIJ);
    kaartvenster(b, W_BIJ, pos_cel);
    float c0 = ncc(a, b, W_BIJ, &sd);
    if (sd < 1.0f) return;                         // recht stuk: niets om op te lijnen
    float beste_c = c0; int beste_s = 0;
    for (int s = -8; s <= 8; s++) {
      if (!s) continue;
      kaartvenster(b, W_BIJ, pos_cel + s);
      float c = ncc(a, b, W_BIJ);
      if (c > beste_c) { beste_c = c; beste_s = s; }
    }
    if (beste_c > 0.7f) { pos_cel = ((pos_cel + beste_s) % n_cel + n_cel) % n_cel; missers = 0; }
    else if (++missers >= 3) { zeker = false; lap_geldig = false; }   // kwijt op de kaart: opnieuw zoeken
  }

  // --- positie zoeken over de hele kaart (na start of na kwijt)
  void globaal_zoeken() {
    float a[W_ZOEK], b[W_ZOEK], sd = 0;
    recent(a, W_ZOEK);
    ncc(a, a, W_ZOEK, &sd);
    if (sd < 1.0f) return;
    float c1 = -2, c2 = -2; int p1 = -1;
    for (int c = 0; c < n_cel; c++) {
      kaartvenster(b, W_ZOEK, c);
      float q = ncc(a, b, W_ZOEK);
      if (q > c1) { if (p1 >= 0 && (c - p1 > 25 || p1 - c > 25)) c2 = c1; c1 = q; p1 = c; }
      else if (q > c2 && (c - p1 > 25 || p1 - c > 25)) c2 = q;
    }
    if (c1 > 0.8f && c1 - c2 > 0.15f) { pos_cel = p1; zeker = true; missers = 0; tot_bij = 0; lap_geldig = false; }
  }

  // --- ronde klaar: tijd vergelijken en leren
  void ronde_klaar(const Params &p) {
    if (lap_geldig) {
      vorige = laatste; laatste = t_lap; ronde++;
      laatste_emax = lap_emax; laatste_kwijt = lap_kwijt;
      leer(p);
    }
    lap_geldig = true; t_lap = 0; lap_emax = 0; lap_kwijt = 0;
  }

  void leer(const Params &p) {
    int n = n_cel;
    // lijn kwijt bij ±40 mm: onder 20 mm = schone ronde (overal sneller), vanaf 22 mm = die plek trager
    const float E_GOED = 20, E_SLECHT = 22;
    bool schoon = laatste_kwijt == 0 && laatste_emax < E_GOED;
    if (laatste < beste || beste <= 0) {           // nieuwe beste ronde: onthouden
      beste = laatste; grip_b = grip; vtop_b = vtop; memcpy(fac_b, fac, sizeof(float) * n);
    } else if (!schoon && laatste > beste * 1.03f) {   // slechter en met fouten: terug naar de beste
      grip = grip_b; vtop = vtop_b; memcpy(fac, fac_b, sizeof(float) * n);
    }
    // waar het misging: daar (en net ervoor, waar hij had moeten remmen) trager
    // (per cel hoogstens 1 keer per ronde: de ergste fout in het venster 40 cm ervoor tot 10 cm erna telt)
    for (int i = 0; i < n; i++) {
      uint8_t erg = 0;
      for (int j = -5; j <= 20; j++) { uint8_t e = emax[((i + j) % n + n) % n]; if (e > erg) erg = e; }
      if (erg < E_SLECHT) continue;
      float v = fac[i] * (erg == 255 ? 0.85f : 0.93f);
      fac[i] = v < 0.5f ? 0.5f : v;
    }
    float stap = p.leer_stap;
    if (schoon) { grip *= 1 + stap; vtop = fminf(vtop * (1 + stap), p.leer_max); }
    else if (laatste_kwijt > 0) grip *= 1 - stap;
    memset(emax, 0, n);
    plan(p);
  }
};

}  // namespace lf
