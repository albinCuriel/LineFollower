// lf_control.h - de regelaar: lijnpositie -> wielsnelheden -> duty voor de motoren.
//
//   positie (mm) --PID--> snelheidsverschil dv (m/s)
//   snelheidsprofiel (boost/rem) --> basissnelheid v (m/s)
//   v_links = v - dv, v_rechts = v + dv
//   per wiel: duty = voorwaarts (v / (v_per_volt * Vbat)) + PI op de encodersnelheid
//
// Portable C++: wordt 1-op-1 gebruikt door de firmware en door de simulatie.
#pragma once
#include <math.h>
#include "lf_params.h"
#include "lf_sensor.h"
#include "lf_kaart.h"

namespace lf {

inline float begrens(float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }

struct Ingang {
  float refl[N_SENSOR];   // reflectie per sensor (Sensor::reflectie)
  float dt;               // tijd sinds vorige stap (s)
  float vbat;             // batterijspanning (V)
  float v_links, v_rechts;// gemeten wielsnelheid (m/s), 0 als er geen encoders zijn
};

struct Uitgang {
  float duty_links, duty_rechts;  // -1 .. 1
  float positie_mm, v_doel, dv;
  bool lijn;
  bool kruispunt;                 // sensor ziet een dwarslijn (voor de rondetijden)
};

class Regelaar {
 public:
  Params p;
  Sensor sensor;
  Kaart kaart;            // baan leren + snelheid plannen (set leer 1)
  bool rijden = false;

  void reset() {
    integ = 0; vorige_fout = 0; d_gefilterd = 0; v_cmd = 0; t_recht = 0; s_start = 0;
    zz_s = 9; zz_teken = 0; zz_n = 0;
    i_links = i_rechts = 0; eerste = true;
    kaart.start();
  }

  Uitgang stap(const Ingang &in) {
    Uitgang u{};
    SensorUit s = sensor.verwerk(in.refl, p, in.dt);
    u.positie_mm = s.positie_mm;
    u.lijn = s.lijn;
    u.kruispunt = s.kruispunt;
    if (!rijden || in.dt <= 0) { reset(); return u; }

    // --- PID op de lijnpositie
    float fout = s.positie_mm;
    if (eerste) { vorige_fout = fout; eerste = false; }
    float d = (fout - vorige_fout) / in.dt;
    d_gefilterd += p.d_filter * (d - d_gefilterd);
    vorige_fout = fout;
    integ = begrens(integ + fout * in.dt, -50, 50);
    // dode zone: lijn binnen +-2 mm van het midden = rechtdoor (beide wielen even snel, geen gewiebel door ruis)
    float fout_p = fabsf(fout) < 2.0f ? 0 : fout;
    // Zigzag (snelle S-bochten, bv. parcours 2 bovenaan): hij draait telkens na < 35 cm de andere kant op.
    // Dan lichter draaien: binnen 'zigzag' mm minder bijsturen, zodat hij een vlakkere lijn rijdt. De lijn
    // blijft onder de sensorbalk: vanaf 24 mm fout loopt de marge af naar 0 (bij 34 mm = gewoon sturen).
    zz_s += v_cmd * in.dt;
    // draairichting uit de wielen: rechts sneller = naar links draaien. Duidelijk draaien = > 20 % verschil.
    float vgem = fmaxf(0.5f * (in.v_links + in.v_rechts), 0.15f), dw = in.v_rechts - in.v_links;
    int zt = dw > 0.2f * vgem ? 1 : (dw < -0.2f * vgem ? -1 : 0);
    if (zt && zt != zz_teken) {
      zz_n = (zz_teken && zz_s < 0.35f) ? (zz_n < 3 ? zz_n + 1 : 3) : 0;
      zz_teken = zt; zz_s = 0;
    }
    bool zigzag = p.zigzag > 0 && zz_n >= 2 && zz_s < 0.45f && s.lijn;
    if (zigzag && fout_p != 0) {
      float marge = p.zigzag * begrens((34 - fabsf(fout)) / 10, 0, 1);
      fout_p = fout > 0 ? fmaxf(0, fout - marge) : fminf(0, fout + marge);
    }
    float dv = p.kp * fout_p + p.ki * integ + p.kd * d_gefilterd;

    // --- snelheidsprofiel: boost op rechte stukken, meteen remmen bij een bocht
    float af = zigzag ? fabsf(fout_p) : fabsf(fout);
    if (af < p.e_recht) t_recht += in.dt; else t_recht = 0;
    float v_doel = p.v_bocht;
    if (t_recht > p.t_boost) v_doel = p.v_recht;
    if (af > p.e_bocht || fabsf(d_gefilterd) > p.d_rem || !s.lijn) { v_doel = p.v_bocht; t_recht = 0; }
    if (!s.lijn) v_doel *= 0.6f;
    // Startfase: de eerste 40 cm nooit sneller dan vbocht. De startplek kan vlak voor een bocht liggen
    // (parcours 2): vanuit stilstand naar vrecht en dan meteen een bocht = eruit.
    // --- leerstand: snelheid volgens de geleerde kaart; de sensor blijft scheidsrechter
    float vk = p.leer > 0.5f ? kaart.stap(in.dt, in.v_links, in.v_rechts, fout, s.lijn, p) : -1;
    if (vk > 0) {
      v_doel = vk;
      if (af > p.e_bocht + 10 || !s.lijn) v_doel = fminf(vk, p.v_bocht);   // lijn aan de rand: meteen remmen
      if (!s.lijn) v_doel *= 0.6f;
    }
    // startfase geldt ook met leerstand (die mag de start niet overslaan)
    s_start += v_cmd * in.dt;
    if (s_start < 0.4f && v_doel > p.v_bocht) v_doel = p.v_bocht;
    if (v_doel > v_zone) v_doel = v_zone;                                  // plaatsgebonden grens (autotune)
    if (v_doel > v_cmd) v_cmd = fminf(v_doel, v_cmd + p.a_boost * in.dt);   // geleidelijk versnellen
    else v_cmd = v_doel;                                                    // remmen = meteen

    // binnenwiel hoogstens tot stilstand, niet achteruit (kleinste draaistraal = halve spoorbreedte = 5 cm,
    // de baan heeft bochten van minstens 10 cm). Bij (bijna) stilstand toch een beetje kunnen sturen.
    float dv_max = fmaxf(v_cmd, 0.08f);
    dv = begrens(dv, -dv_max, dv_max);
    float vl = v_cmd - dv, vr = v_cmd + dv;

    u.duty_links = wiel(vl, in.v_links, in.vbat, in.dt, i_links);
    u.duty_rechts = wiel(vr, in.v_rechts, in.vbat, in.dt, i_rechts);
    u.v_doel = v_cmd;
    u.dv = dv;
    return u;
  }

  float v_zone = 99;   // snelheidsgrens op deze plek, gezet door de firmware (gevarenzone); 99 = geen

 private:
  float integ = 0, vorige_fout = 0, d_gefilterd = 0, v_cmd = 0, t_recht = 0, s_start = 0;
  float zz_s = 9; int zz_teken = 0, zz_n = 0;   // zigzag-detectie
  float i_links = 0, i_rechts = 0;
  bool eerste = true;

  float wiel(float v_doel, float v_gemeten, float vbat, float dt, float &i_acc) {
    float vmax = p.v_per_volt * (vbat > 1 ? vbat : 7.4f);   // batterijcompensatie
    float duty = v_doel / vmax;                              // voorwaartse sturing
    if (p.encoders > 0.5f) {
      float fout = v_doel - v_gemeten;
      i_acc = begrens(i_acc + p.ki_v * fout * dt, -0.5f, 0.5f);
      duty += p.kp_v * fout + i_acc;
    }
    return begrens(duty, -1, 1);
  }
};

}  // namespace lf
