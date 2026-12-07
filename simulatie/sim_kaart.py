"""sim_kaart.py - test van de leerstand (lf_kaart.h): meerdere rondes na elkaar op parcours 1, 2 of 3.

  uv run --no-project --with numpy,scipy,matplotlib,svgpathtools,ziglang python sim_kaart.py [rondes] [seed] [parcours1|parcours2|parcours3] [--ruw]

Rijdt met de ECHTE firmwarekern: ronde 1 verkennen, daarna plant de robot zijn snelheid per stuk en leert
na elke ronde. Toont per ronde de tijd (gemeten door de simulatie zelf, los van de robot), de rondetijd die
de robot zelf meet, de grootste afwijking van de lijn en het geleerde grip/topsnelheid.
"""
import ctypes
import math
import sys

import numpy as np

import sim
from sim import (CYCLUS, F_STALL_6V, F_WRIJVING, G, J, MASSA, MU, AANDEEL_WIELEN, PITCH, SENSOR_AFSTAND,
                 SPOOR, SUBSTAP, TELLEN, V_NL_6V, VBAT, WIEL_OMTREK)


MIN_RONDE = {"parcours3": 6.0, "parcours1": 3.5, "parcours2": 3.3}   # m sensorpad voor de simulatie zelf een ronde telt


# "ruw": een slordig gebouwde robot. Alles wat in het echt nooit perfect is, tegelijk een beetje fout:
#   motoren 12 % verschillend, encoderwielen 2 % verschillend (dead reckoning drijft af), sensorbalk 3 mm
#   uit het midden en 2,5 graden scheef, 6 mm verder naar voor dan gedacht, 3x zoveel sensorruis,
#   sensoren onderling 15 % verschillend, en minder grip (stoffige baan).
RUW = dict(mismatch=0.12, enc=(1.02, 0.98), s_off=3.0, s_rot=0.044, s_dx=6.0, ruis=75, spreiding=0.15, grip=0.8)


def rij_rondes(n_rondes=8, seed=0, params=None, mismatch=0.04, leer=True, log=False, naam="parcours3", ruw=False):
    rng = np.random.default_rng(seed)
    b = sim.Baan(naam)
    fw = sim.Firmware()
    fw.lib.lf_kaart_info.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_float)]
    info = (ctypes.c_float * 22)()
    # snelheid 1 van de webpagina (veilig) + leerstand
    p = dict(kp=0.025, ki=0, kd=0.002, vbocht=0.30, vrecht=0.40, ebocht=15, aboost=2, drempel=250,
             leer=1 if leer else 0, arem=2.0, leerstap=0.05, leermax=2.0)
    p.update(params or {})
    fw.zet(**p)
    wit = 2700 + rng.normal(0, 150, 8)
    zwart = 250 + rng.normal(0, 40, 8)
    fw.kalibreer(wit * (1 + rng.normal(0, 0.03, 8)), zwart * (1 + rng.normal(0, 0.05, 8)))
    R = dict(RUW) if ruw else dict(mismatch=mismatch, enc=(1.0, 1.0), s_off=0.0, s_rot=0.0, s_dx=0.0, ruis=25, spreiding=0.0, grip=1.0)
    mismatch = R["mismatch"]
    wit = wit * (1 + rng.normal(0, R["spreiding"], 8))
    sens_y = (3.5 - np.arange(8)) * PITCH
    lx = SENSOR_AFSTAND + R["s_dx"] - sens_y * math.sin(R["s_rot"])
    ly = R["s_off"] + sens_y * math.cos(R["s_rot"])
    mot = np.array([1 - mismatch / 2, 1 + mismatch / 2])
    x, y, th = sim.STARTS[naam]
    v = w = 0.0
    afst = [0.0, 0.0]; hist = [[0.0] * 11, [0.0] * 11]
    t = 0.0
    fw.start(True)
    start_s = (x + SENSOR_AFSTAND * math.cos(th), y + SENSOR_AFSTAND * math.sin(th))
    vorig = start_s; afgelegd = 0.0; t_ronde_start = 0.0; buiten = 0.0
    rondes = []; max_fout = 0.0; ronde_robot_vorig = 0; odo = 0.0; waar = 0.0
    L = {"x": [], "y": [], "v": [], "ronde": []} if log else None
    while len(rondes) < n_rondes and t < 120:
        c, s = math.cos(th), math.sin(th)
        sx = x + lx * c - ly * s
        sy = y + lx * s + ly * c
        refl = wit - (wit - zwart) * b.dekking_op(sx, sy) + rng.normal(0, R["ruis"], 8)
        vmeet = []
        for i in range(2):
            tellen = math.floor(afst[i] * R["enc"][i] / (WIEL_OMTREK / TELLEN))
            hist[i] = hist[i][1:] + [tellen]
            vmeet.append((hist[i][-1] - hist[i][0]) * (WIEL_OMTREK / TELLEN) / (10 * CYCLUS))
        dl, dr, pos, vdoel, dv, lijn = fw.stap(refl, CYCLUS, VBAT, vmeet[0], vmeet[1])
        odo += 0.5 * (vmeet[0] + vmeet[1]) * CYCLUS; waar += v * CYCLUS
        h = CYCLUS / SUBSTAP
        for _ in range(SUBSTAP):
            vl, vr = v - w * SPOOR / 2, v + w * SPOOR / 2
            F = []
            for i, (duty, vw) in enumerate(((dl, vl), (dr, vr))):
                f = F_STALL_6V * mot[i] * (duty * VBAT / 6.0 - vw / (V_NL_6V * mot[i]))
                f -= F_WRIJVING * math.copysign(1, vw) if abs(vw) > 1e-3 else 0
                fmax = MU * R["grip"] * AANDEEL_WIELEN * MASSA * G / 2
                F.append(max(-fmax, min(fmax, f)))
                afst[i] += abs(vw) * h
            v += (F[0] + F[1]) / MASSA * h
            w += (F[1] - F[0]) * SPOOR / 2 / J * h
            w_eff = w
            if abs(v * w) > MU * R["grip"] * G:
                w_eff = math.copysign(MU * R["grip"] * G / max(abs(v), 1e-3), w)
            th += w_eff * h
            x += v * math.cos(th) * h * 1000
            y += v * math.sin(th) * h * 1000
        t += CYCLUS
        mx, my = x + SENSOR_AFSTAND * math.cos(th), y + SENSOR_AFSTAND * math.sin(th)
        fout = float(b.afstand_tot_lijn(mx, my))
        afgelegd += math.hypot(mx - vorig[0], my - vorig[1]) / 1000
        vorig = (mx, my)
        max_fout = max(max_fout, fout)
        buiten = buiten + CYCLUS if fout > 40 else 0
        if L is not None:
            L["x"].append(mx); L["y"].append(my); L["v"].append(v); L["ronde"].append(len(rondes))
        if buiten > 0.15:
            return rondes, "van de baan na %.1f s (ronde %d)" % (t, len(rondes) + 1), L
        if afgelegd > MIN_RONDE[naam] and math.hypot(mx - start_s[0], my - start_s[1]) < 25:
            fw.lib.lf_kaart_info(fw.h, info)
            rondes.append(dict(t=t - t_ronde_start, m=afgelegd, max_fout=max_fout, fase=int(info[0]), zeker=int(info[1]),
                               lengte=info[2], robot_ronde=int(info[4]), robot_t=info[5], beste=info[7],
                               grip=info[8], vtop=info[9], odo=round(odo, 2), waar=round(waar, 2), dbg=(round(info[20], 1), int(info[21]))))
            t_ronde_start = t; afgelegd = 0.0; max_fout = 0.0
    return rondes, "klaar" if len(rondes) >= n_rondes else "tijd op", L


def toon(rondes, reden):
    print(f"{'ronde':>5} {'tijd':>7} {'gem m/s':>8} {'max fout':>9} {'kaart':>6} {'lengte':>7} {'robot#':>6} "
          f"{'robot t':>8} {'grip':>6} {'vtop':>6}")
    for i, r in enumerate(rondes, 1):
        print(f"{i:>5} {r['t']:>6.2f}s {r['m'] / r['t']:>8.2f} {r['max_fout']:>7.1f}mm {r['fase']:>4}/{r['zeker']} "
              f"{r['lengte']:>6.2f}m {r['robot_ronde']:>6} {r['robot_t']:>7.2f}s {r['grip']:>6.2f} {r['vtop']:>6.2f}  {r['dbg']} odo {r['odo']} waar {r['waar']}")
    print("einde:", reden)


if __name__ == "__main__":
    sim.bouw_dll()
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 8
    seed = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    naam = sys.argv[3] if len(sys.argv) > 3 else "parcours3"
    r, reden, _ = rij_rondes(n, seed, naam=naam, ruw="--ruw" in sys.argv)
    toon(r, reden)
