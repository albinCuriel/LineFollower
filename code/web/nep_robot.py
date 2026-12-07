"""Nep-robot: test de bedieningspagina op de pc, zonder hardware.

  py -3 nep_robot.py          en open http://localhost:8080

Bootst de API van de firmware na (/api/status, /api/params, /api/cmd) met dezelfde parameters als
lf_params.h. De lijn schuift heen en weer onder de sensoren.
"""
import json
import math
import os
import re
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse

HIER = os.path.dirname(os.path.abspath(__file__))
HEADER = os.path.join(HIER, "..", "lib", "lf_core", "src", "lf_params.h")


def lees_params():
    """Leest PARAM_DEFS en de standaardwaarden uit lf_params.h (zelfde bron als de firmware)."""
    tekst = open(HEADER, encoding="utf-8").read()
    std = dict(re.findall(r"float\s+(\w+)\s*=\s*([-\d.e]+)f?;", tekst))
    lijst = []
    for naam, veld, lo, hi, uitleg in re.findall(
            r'\{"(\w+)",\s*&Params::(\w+),\s*([-\d.e]+)f?,\s*([-\d.e]+)f?,\s*"([^"]*)"\}', tekst):
        lijst.append(dict(n=naam, v=float(std[veld]), min=float(lo), max=float(hi), u=uitleg))
    return lijst


PARAMS = lees_params()
STAAT = dict(t=0, inv=dict(sensor=0, motorl=0, motorr=0, encl=0, encr=0), encl=0, encr=0,
             kw=[3000.0] * 8, kz=[300.0] * 8, rondes=[], t_ronde=0.0, mn=0, msg="")
START = time.time()


def nep_ronde(nu):
    """Rijdt hij: om de 6 s een rondetijd (zoals de kruispuntdetectie in de firmware)."""
    if STAAT["t"] != 1 or nu - STAAT["t_ronde"] < 6:
        return
    p = {d["n"]: d["v"] for d in PARAMS}
    t = 11.5 + 1.2 * math.sin(nu)
    STAAT["rondes"].append(dict(nr=len(STAAT["rondes"]) + 1, t=t, len=5.2, v=5.2 / t, vbo=p["vbocht"],
                                vre=p["vrecht"], kp=p["kp"], ki=p["ki"], kd=p["kd"], vbat=7.6))
    STAAT["t_ronde"] = nu


def status():
    nu = time.time()
    pos = 30 * math.sin(nu * 0.8)
    lijn = abs(pos) < 36
    refl = []
    for i in range(8):
        x = (3.5 - i) * 9.525
        zwart = max(0.0, 1 - max(0.0, abs(x - pos) - 4) / 9)
        refl.append(3000 - 2700 * zwart + 40 * math.sin(nu * 7 + i))
    norm = [max(0, min(1000, 1000 * (STAAT["kw"][i] - refl[i]) / (STAAT["kw"][i] - STAAT["kz"][i]))) for i in range(8)]
    v = 0.8 if STAAT["t"] == 1 else 0.0
    if STAAT["t"] == 1:
        STAAT["encl"] += 35
        STAAT["encr"] += 33
    p = {d["n"]: d["v"] for d in PARAMS}
    nep_ronde(nu)
    r = STAAT["rondes"]
    extra = dict(lt=r[-1]["t"] if r else 0, lb=min(x["t"] for x in r) if r else 0, ln=len(r), mn=STAAT["mn"],
                 msg=STAAT["msg"], up=int(nu - START), rst="brownout")
    return dict(**extra, t=STAAT["t"], vbat=7.62 + 0.05 * math.sin(nu / 5), vmin=p["vbatmin"], pos=round(pos, 1),
                lijn=lijn, kruis=False, vl=v * 1.02, vr=v * 0.98, encl=STAAT["encl"], encr=STAAT["encr"],
                cyc=int(p["cycle"]), cycmax=412, norm=[round(n) for n in norm], refl=[round(r) for r in refl],
                kw=STAAT["kw"], kz=STAAT["kz"], inv=STAAT["inv"])


def commando(tekst):
    w = tekst.split()
    if not w:
        return ""
    if w[0] == "set" and len(w) == 3:
        for d in PARAMS:
            if d["n"] == w[1]:
                v = 1.0 if w[2] == "on" else 0.0 if w[2] == "off" else float(w[2])
                d["v"] = min(d["max"], max(d["min"], v))
                return f"{w[1]} = {d['v']:g}\n"
        return f"onbekende parameter: {w[1]} (typ 'get' voor de lijst)\n"
    if w[0] == "get":
        return "".join(f"{d['n']:<9} {d['v']:>10.5g}   {d['u']}\n" for d in PARAMS if len(w) < 2 or d["n"] == w[1])
    if w[0] == "start":
        STAAT["t"] = 1
        return "START\n"
    if w[0] == "stop":
        STAAT["t"] = 0
        STAAT["mn"] += 1
        STAAT["msg"] = "STOP: commando"
        return "STOP: commando\n"
    if w[0] == "rondes" and len(w) > 1 and w[1] == "wis":
        STAAT["rondes"] = []
        return "rondes gewist\n"
    if w[0] == "rondes":
        r = STAAT["rondes"][-20:]
        return "nr,tijd_s,lengte_m,v_ms,vbocht,vrecht,kp,ki,kd,vbat\n" + "".join(
            f"{x['nr']},{x['t']:.3f},{x['len']:.2f},{x['v']:.2f},{x['vbo']:.2f},{x['vre']:.2f},{x['kp']:.4f},"
            f"{x['ki']:.4f},{x['kd']:.4f},{x['vbat']:.2f}\n" for x in r)
    if w[0] == "cal" and len(w) > 1:
        STAAT["t"] = 0
        return "kalibratie klaar en bewaard\n"
    if w[0] == "cal":
        STAAT["t"] = 2
        return "schuif de robot over de lijn, daarna 'cal stop'\n"
    if w[0] == "invert" and len(w) > 1 and w[1] in STAAT["inv"]:
        STAAT["inv"][w[1]] ^= 1
        return "omgekeerd: " + " ".join(f"{k}={v}" for k, v in STAAT["inv"].items()) + "  (bewaard)\n"
    if w[0] == "motor":
        return "encoders na test: 140 0\n"
    if w[0] in ("calibrate", "save", "load", "reset", "help", "status", "debug", "sensors"):
        return {"calibrate": "ok (bewaard)\n", "save": "bewaard\n", "load": "geladen\n",
                "reset": "standaardwaarden (nog niet bewaard)\n"}.get(w[0], f"(nep-robot) {tekst}\n")
    return "onbekend commando, typ 'help'\n"


class Handler(BaseHTTPRequestHandler):
    def stuur(self, code, body, soort):
        data = body.encode("utf-8")
        self.send_response(code)
        self.send_header("Content-Type", soort)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        u = urlparse(self.path)
        if u.path == "/":
            self.stuur(200, open(os.path.join(HIER, "index.html"), encoding="utf-8").read(), "text/html; charset=utf-8")
        elif u.path == "/api/status":
            self.stuur(200, json.dumps(status()), "application/json")
        elif u.path == "/api/params":
            self.stuur(200, json.dumps(dict(p=PARAMS)), "application/json")
        elif u.path == "/api/cmd":
            self.stuur(200, commando(parse_qs(u.query).get("c", [""])[0]), "text/plain; charset=utf-8")
        else:
            self.stuur(404, "niet gevonden", "text/plain")

    def log_message(self, *a):
        pass


if __name__ == "__main__":
    print("nep-robot op http://localhost:8080  (Ctrl+C om te stoppen)")
    ThreadingHTTPServer(("0.0.0.0", 8080), Handler).serve_forever()
