"""sim_presets.py - de 5 snelheidspresets van de webpagina (zonder leerstand), telkens 3 rondes, 2 seeds.

  uv run --no-project --with numpy,scipy,matplotlib,svgpathtools,ziglang python sim_presets.py [parcours1 parcours2 parcours3] [--ruw]

De waarden zijn letterlijk die van PRESETS in code/web/index.html (houd ze gelijk).
Toont per preset de gemiddelde snelheid per ronde en de grootste afwijking van de lijn.
"""
import sys

import sim
import sim_kaart

PRESETS = {  # = code/web/index.html
    1: dict(kp=0.025, kd=0.0020, vbocht=0.30, vrecht=0.40, ebocht=15, erecht=7.7, drem=171, tboost=0.15, aboost=2),
    2: dict(kp=0.027, kd=0.0020, vbocht=0.45, vrecht=0.65, ebocht=15, erecht=7.7, drem=171, tboost=0.15, aboost=3),
    3: dict(kp=0.028, kd=0.0018, vbocht=0.55, vrecht=0.90, ebocht=16, erecht=7.7, drem=171, tboost=0.15, aboost=4),
    4: dict(kp=0.028, kd=0.0016, vbocht=0.65, vrecht=1.20, ebocht=18, erecht=7.7, drem=171, tboost=0.15, aboost=5),
    5: dict(kp=0.027, kd=0.00145, vbocht=0.74, vrecht=1.60, ebocht=20, erecht=7.7, drem=171, tboost=0.15, aboost=7),
}
# Omgerekend uit de GitHub-repo's van geslaagde HOGENT-studenten (zie gebruiksaanwijzing). Zelfde
# ebocht/aboost als preset 2; enkel de snelheden, kp en kd komen van hen.
_REST = dict(ebocht=15, erecht=7.7, drem=171, tboost=0.15, aboost=3)
KLAS = {
    "Jongsuwan": dict(kp=0.024, kd=0.0022, vbocht=0.60, vrecht=0.72, **_REST),
    "Svenning": dict(kp=0.030, kd=0.0008, vbocht=0.70, vrecht=0.75, **_REST),
    "Shad0wOP": dict(kp=0.050, kd=0.0005, vbocht=0.60, vrecht=0.70, **_REST),
    "Talon": dict(kp=0.033, kd=0.0020, vbocht=0.47, vrecht=0.70, **_REST),
}

if __name__ == "__main__":
    sim.bouw_dll()
    ruw = "--ruw" in sys.argv
    for naam in ([a for a in sys.argv[1:] if not a.startswith("--")] or ["parcours1", "parcours2", "parcours3"]):
        for k, pr in list(PRESETS.items()) + list(KLAS.items()):
            res = []
            for seed in (0, 1):
                r, reden, _ = sim_kaart.rij_rondes(3, seed, leer=False, naam=naam, params=pr, ruw=ruw)
                res.append(f"{len(r)} rondes {' '.join('%.2f' % (q['m'] / q['t']) for q in r)} m/s "
                           f"maxfout {max([q['max_fout'] for q in r] or [0]):.0f}mm"
                           + ("" if reden == "klaar" else " (" + reden + ")"))
            print(naam, "preset", k, " | ".join(res), flush=True)
