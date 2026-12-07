// web.h - bedieningspagina voor de gsm: http://192.168.4.1 (of http://linefollower.local).
//
// De robot is zelf het wifinetwerk (comms.h). Een kleine webserver toont de pagina uit webpagina.h
// en geeft een JSON-API die dezelfde commando's gebruikt als de seriele monitor en de TCP-terminal:
//   GET /                 de pagina (code/web/index.html)
//   GET /api/status       live meetwaarden (JSON), wordt door de pagina 4x per seconde opgevraagd
//   GET /api/params       alle parameters met min, max en uitleg (uit lf_params.h)
//   GET /api/cmd?c=...    voert een commando uit ("set kp 0.03", "start", "cal", ...) en geeft het antwoord
// Een DNS-server stuurt elke naam naar de robot (captive portal): de gsm opent de pagina vanzelf.
//
// Niet-blokkerend: web::loop() handelt hoogstens 1 verzoek af en keert meteen terug als er niets is.
#pragma once
#include <Arduino.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <HTTPUpdateServer.h>   // wifi-upload: http://192.168.4.1/update (gebruiker lf, wachtwoord = wifi-wachtwoord)
#include "lf_core.h"
#include "comms.h"
#include "webpagina.h"

namespace web {

typedef void (*CommandoFn)(char *regel);
typedef int (*StatusFn)(char *buf, int len);

static WebServer server(80);
static DNSServer dns;
static HTTPUpdateServer updater;
static CommandoFn commando_fn = nullptr;
static StatusFn status_fn = nullptr;
static const lf::Params *params = nullptr;
static char json[4096];

// Vangt de uitvoer van een commando op (comms::schrijf) om ze als antwoord terug te sturen.
class Opvang : public Print {
 public:
  char buf[2100];          // groot genoeg voor 'get' en 'rondes' (tekstbuffer firmware = 2048)
  size_t n = 0;
  size_t write(uint8_t c) override {
    if (n < sizeof(buf) - 1) buf[n++] = (char)c;
    return 1;
  }
  const char *tekst() { buf[n] = 0; return buf; }
};

inline void stuur_pagina() {
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html; charset=utf-8", WEBPAGINA);
}

inline void stuur_status() {
  int n = status_fn ? status_fn(json, sizeof(json)) : snprintf(json, sizeof(json), "{}");
  if (n <= 0 || n >= (int)sizeof(json)) { server.send(500, "text/plain", "status te groot"); return; }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

inline void stuur_params() {
  int pos = snprintf(json, sizeof(json), "{\"p\":[");
  for (int i = 0; i < lf::N_PARAMS && pos < (int)sizeof(json) - 160; i++) {
    const lf::ParamDef &d = lf::PARAM_DEFS[i];
    pos += snprintf(json + pos, sizeof(json) - pos, "%s{\"n\":\"%s\",\"v\":%.6g,\"min\":%.6g,\"max\":%.6g,\"u\":\"%s\"}",
                    i ? "," : "", d.naam, (double)(params->*(d.veld)), (double)d.min, (double)d.max, d.uitleg);
  }
  snprintf(json + pos, sizeof(json) - pos, "]}");
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

inline void stuur_commando() {
  static char regel[96];
  strncpy(regel, server.arg("c").c_str(), sizeof(regel) - 1);
  regel[sizeof(regel) - 1] = 0;
  static Opvang opvang;
  opvang.n = 0;
  Print *vorig = comms::antwoord;
  comms::antwoord = &opvang;            // antwoorden van het commando gaan naar de webpagina
  if (commando_fn && regel[0]) commando_fn(regel);
  comms::antwoord = vorig;
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain; charset=utf-8", opvang.tekst());
}

inline void naar_pagina() {               // captive portal: elke onbekende url -> de pagina
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

// Start na comms::init() (wifi moet al aan staan).
inline void init(CommandoFn cmd, StatusFn status, const lf::Params &p) {
  commando_fn = cmd;
  status_fn = status;
  params = &p;
  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", WiFi.softAPIP());
  MDNS.begin("linefollower");
  server.on("/", HTTP_GET, stuur_pagina);
  server.on("/api/status", HTTP_GET, stuur_status);
  server.on("/api/params", HTTP_GET, stuur_params);
  server.on("/api/cmd", HTTP_GET, stuur_commando);
  updater.setup(&server, "/update", "lf", comms::WIFI_WACHTWOORD);   // nieuwe firmware zonder USB (upload.ps1 -Wifi)
  server.onNotFound(naar_pagina);
  server.begin();
  MDNS.addService("http", "tcp", 80);
}

inline void loop() {
  dns.processNextRequest();
  server.handleClient();
}

}  // namespace web
