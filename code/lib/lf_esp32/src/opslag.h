// opslag.h - parameters en kalibratie bewaren in het flashgeheugen (NVS = de "EEPROM" van de ESP32).
#pragma once
#include <Preferences.h>
#include "lf_core.h"

namespace opslag {

static const uint32_t VERSIE = 3;   // verhogen als struct Params verandert -> oude data wordt genegeerd

inline bool laad(lf::Params &p, lf::Kalibratie &k) {
  Preferences pref;
  pref.begin("lf", true);
  // Nieuwe parameters komen altijd achteraan in struct Params. Oudere (kortere) bewaarde data blijft
  // bruikbaar: de nieuwe velden houden hun standaardwaarde en de kalibratie blijft behouden.
  size_t n = pref.getBytesLength("params");
  bool ok = pref.getUInt("versie", 0) == VERSIE && n > 0 && n <= sizeof(lf::Params) &&
            n % sizeof(float) == 0 && pref.getBytesLength("kal") == sizeof(lf::Kalibratie);
  if (ok) {
    pref.getBytes("params", &p, n);
    pref.getBytes("kal", &k, sizeof(k));
  }
  pref.end();
  return ok;
}

inline void bewaar(const lf::Params &p, const lf::Kalibratie &k) {
  Preferences pref;
  pref.begin("lf", false);
  pref.putUInt("versie", VERSIE);
  pref.putBytes("params", &p, sizeof(p));
  pref.putBytes("kal", &k, sizeof(k));
  pref.end();
}

// Omkeer-instellingen van de hardware (hw::omkeer): apart bewaard, los van de regelparameters.
inline void laad_omkeer(uint8_t *omkeer, int n) {
  Preferences pref;
  pref.begin("lf", true);
  if (pref.getBytesLength("omkeer") == (size_t)n) pref.getBytes("omkeer", omkeer, n);
  pref.end();
}

inline void bewaar_omkeer(const uint8_t *omkeer, int n) {
  Preferences pref;
  pref.begin("lf", false);
  pref.putBytes("omkeer", omkeer, n);
  pref.end();
}

}  // namespace opslag
