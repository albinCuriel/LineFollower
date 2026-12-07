// lf_sensor.h - van ruwe ADC-waarden naar lijnpositie (mm).
// Stappen (cursus): kalibratie -> normalisatie -> interpolatie.
//
// QTR-8A analoog: veel reflectie (wit) = LAGE spanning, weinig reflectie (zwart) = HOGE spanning.
// Met de IR-leds UIT ziet de sensor enkel omgevingslicht. Reflectie = ADC(leds uit) - ADC(leds aan):
// groot op wit, klein op zwart, en omgevingslicht valt weg.
#pragma once
#include <math.h>
#include "lf_params.h"

namespace lf {

struct SensorUit {
  float norm[N_SENSOR];   // 0 = wit .. 1000 = zwart
  float positie_mm;       // + = lijn links van het midden, bereik ongeveer +-33 mm
  bool lijn;              // false = lijn kwijt
  bool kruispunt;         // (bijna) alle sensoren zwart
};

// Achtergrond aftrekken (0..1000-waarden, ter plaatse). Op ongelijk papier of als de robot kantelt
// worden alle sensoren samen donkerder. De lijn ligt onder hooguit 3 van de 8 sensoren, dus de
// mediaan is het papier. Bij een kruispunt of opgetilde robot (bijna alles donker) niets doen.
inline void trek_achtergrond_af(float n[N_SENSOR]) {
  float s[N_SENSOR];
  for (int i = 0; i < N_SENSOR; i++) s[i] = n[i];
  for (int i = 1; i < N_SENSOR; i++)                        // insertion sort (8 waarden)
    for (int j = i; j > 0 && s[j - 1] > s[j]; j--) { float t = s[j]; s[j] = s[j - 1]; s[j - 1] = t; }
  float achtergrond = 0.5f * (s[N_SENSOR / 2 - 1] + s[N_SENSOR / 2]);
  if (achtergrond >= 850) return;
  float schaal = 1000.0f / (1000.0f - achtergrond);
  for (int i = 0; i < N_SENSOR; i++) {
    float v = (n[i] - achtergrond) * schaal;
    n[i] = v < 0 ? 0 : (v > 1000 ? 1000 : v);
  }
}

class Sensor {
 public:
  Kalibratie kal;
  float laatste_pos = 0;
  float kal_gem[N_SENSOR] = {0};   // uitgemiddelde reflectie tijdens het kalibreren

  Sensor() { kal.standaard(); }

  // Ruwe metingen -> reflectie (hoog = wit)
  static float reflectie(float adc_aan, float adc_uit, bool led_diff) {
    float r = led_diff ? (adc_uit - adc_aan) : (4095.0f - adc_aan);
    return r < 0 ? 0 : r;
  }

  // Kalibratie: hou het maximum (wit) en minimum (zwart) per sensor bij.
  // Elke meting eerst uitmiddelen (±10 metingen): een losse uitschieter (bv. 0 door een wifi-onderbreking)
  // mag het minimum of maximum niet bepalen, anders is de hele kalibratie fout.
  void kal_start() {
    for (int i = 0; i < N_SENSOR; i++) { kal.wit[i] = 0; kal.zwart[i] = 1e9f; kal_gem[i] = -1; }
  }
  void kal_stap(const float refl[N_SENSOR]) {
    for (int i = 0; i < N_SENSOR; i++) {
      kal_gem[i] = kal_gem[i] < 0 ? refl[i] : kal_gem[i] + 0.1f * (refl[i] - kal_gem[i]);
      if (kal_gem[i] > kal.wit[i]) kal.wit[i] = kal_gem[i];
      if (kal_gem[i] < kal.zwart[i]) kal.zwart[i] = kal_gem[i];
    }
  }
  void kal_wit(const float refl[N_SENSOR])   { for (int i = 0; i < N_SENSOR; i++) kal.wit[i] = refl[i]; }
  void kal_zwart(const float refl[N_SENSOR]) { for (int i = 0; i < N_SENSOR; i++) kal.zwart[i] = refl[i]; }

  float na_kruis = 0;               // resterende tijd (s) na een kruispunt
  float breedte = 16;               // geleerde breedte van de lijn (mm)

  SensorUit verwerk(const float refl[N_SENSOR], const Params &p, float dt = 0.001f) {
    SensorUit u;
    int imax = 0, n_zwart = 0;
    for (int i = 0; i < N_SENSOR; i++) {
      float bereik = kal.wit[i] - kal.zwart[i];
      if (bereik < 1) bereik = 1;
      float n = 1000.0f * (kal.wit[i] - refl[i]) / bereik;      // normalisatie: zwart = 1000
      u.norm[i] = n < 0 ? 0 : (n > 1000 ? 1000 : n);
    }
    if (p.achtergrond > 0.5f) trek_achtergrond_af(u.norm);
    for (int i = 0; i < N_SENSOR; i++) {
      if (u.norm[i] > u.norm[imax]) imax = i;
      if (u.norm[i] > p.lijn_drempel) n_zwart++;
    }
    u.lijn = u.norm[imax] > p.lijn_drempel;
    if (!u.lijn) {                       // lijn kwijt: onthoud aan welke kant hij verdween
      u.kruispunt = false;
      u.positie_mm = laatste_pos > 0 ? 40.0f : -40.0f;
      return u;
    }
    // Zwarte groepen = aaneengesloten sensoren boven de drempel. We volgen de groep die het dichtst bij
    // de vorige lijnpositie ligt (een tweede lijn verderop, bv. een ander stuk baan, telt niet mee).
    const float ref = 3.5f - laatste_pos / SENSOR_PITCH_MM;
    // Vlak na een kruispunt verdwijnt de staart van de dwarslijn over de rand van de balk, terwijl de echte
    // lijn (als de robot wat scheef stond) intussen een stuk verschoven kan zijn: dan telt een groep tegen
    // de rand pas als er geen andere is.
    int n_groep = 0;
    for (int i = 0; i < N_SENSOR; i++) if (u.norm[i] > p.lijn_drempel && (i == 0 || u.norm[i - 1] <= p.lijn_drempel)) n_groep++;
    int g0 = imax, g1 = imax;
    float gbest = 1e9f;
    for (int i = 0; i < N_SENSOR;) {
      if (u.norm[i] <= p.lijn_drempel) { i++; continue; }
      int a = i;
      while (i < N_SENSOR && u.norm[i] > p.lijn_drempel) i++;
      float d = fabsf(0.5f * (a + i - 1) - ref);
      if (na_kruis > 0 && n_groep > 1 && (a == 0 || i == N_SENSOR)) d += 4;
      if (d < gbest) { gbest = d; g0 = a; g1 = i - 1; }
    }
    // Een lijn bedekt 2-3 sensoren (15-19 mm, sensoren 9,5 mm uit elkaar); schuin genomen in een scherpe
    // bocht (15 mm / cos 60 graden = 30 mm) soms 4. Pas vanaf 5 breed is het zeker een dwarslijn (kruispunt):
    // dan rechtdoor met de vorige positie, en nog even daarna. Het tussengebied vangt de randlogica op.
    // (Een vals kruispunt bevriest de besturing midden in een bocht: dat is erger dan een gemist kruispunt.)
    u.kruispunt = (g1 - g0 + 1) >= 5 || n_zwart >= N_SENSOR - 1;
    if (u.kruispunt) {
      u.positie_mm = laatste_pos;
      na_kruis = 0.15f;
      return u;
    }
    // Zwaartepunt van de groep plus de buren (deels zwart). De lijn (15 mm) is breder dan de
    // sensorafstand: vaak zijn 2 sensoren volledig zwart. Een parabool past daar slecht op, een zwaartepunt niet.
    float som = 0, gewogen = 0;
    for (int i = g0 - 1; i <= g1 + 1; i++) {
      if (i < 0 || i >= N_SENSOR) continue;
      float n = u.norm[i] - 50;                 // ruisvloer
      if (n <= 0) continue;
      som += n; gewogen += n * i;
    }
    float idx = som > 0 ? gewogen / som : 0.5f * (g0 + g1);
    // sensor 1 (index 0) = uiterst links = +33,3 mm
    u.positie_mm = (3.5f - idx) * SENSOR_PITCH_MM;
    // Breedte van de zwarte vlek (mm). Een gewone lijn heeft een vaste breedte (15 mm stift, 19 mm tape:
    // die leert hij zelf). Is de vlek duidelijk breder, dan schuift er aan één kant een dwarslijn binnen
    // of buiten (schuin genomen kruispunt). Het zwaartepunt schuift dan mee, maar de rand aan de andere
    // kant blijft liggen: die rand bepaalt de positie.
    float w = 0;
    for (int i = g0 - 1; i <= g1 + 1; i++) {
      if (i < 0 || i >= N_SENSOR) continue;
      w += (u.norm[i] > 1000 ? 1000 : u.norm[i]) * (SENSOR_PITCH_MM / 1000.0f);
    }
    if (w > breedte * 1.35f + 3.0f) {
      float rl = u.positie_mm + 0.5f * w, rr = u.positie_mm - 0.5f * w;            // linker- en rechterrand
      float vl = laatste_pos + 0.5f * breedte, vr = laatste_pos - 0.5f * breedte;  // waar ze net lagen
      u.positie_mm = fabsf(rl - vl) < fabsf(rr - vr) ? rl - 0.5f * breedte : rr + 0.5f * breedte;
    } else if (w > 6.0f && w < 30.0f) {
      breedte += 0.01f * (w - breedte);
    }
    if (na_kruis > 0) na_kruis -= dt;
    laatste_pos = u.positie_mm;
    return u;
  }
};

}  // namespace lf
