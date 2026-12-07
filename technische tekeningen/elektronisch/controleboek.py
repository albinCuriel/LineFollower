"""Controleboek: alle draden van de print, 1 pagina per bouwstap, met de spanning die je moet meten.

  py -3 controleboek.py      -> controleboek_stap*.png + controleboek.pdf

Eén draadlijst (DRADEN) is de bron voor alle pagina's, zodat tekening en tabel nooit verschillen.
Telling van de bouwer: letter = rij vanaf voor (A..BB), nummer = gat vanaf links (1..33).
ESP-pinnen komen uit als_gebouwd.esp() (J1 in kolom 22, J3 in kolom 12, pin 1 in rij AF).
"""
import os

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.backends.backend_pdf import PdfPages
from matplotlib.patches import Rectangle

from als_gebouwd import Blad, esp, pt

HIER = os.path.dirname(os.path.abspath(__file__))

# ------------------------------------------------------------------ punten zonder vast gat (modules, eigen plek)
VAST = {
    "buck IN+": (1.2, -29.8), "buck IN-": (1.2, -26.0), "buck OUT+": (6.2, -29.8), "buck OUT-": (6.2, -26.0),
    "R1 boven": (1.2, -30.7), "meetpunt": (1.2, -33.0), "R2 onder": (1.2, -35.3),
    "XT30 +": (-7.0, -38.0), "XT30 -": (-7.0, -40.0), "SW1 midden": (-7.0, -33.0), "SW1 zij": (-7.0, -31.0),
}

KLEUR = {"VBAT": "#d32f2f", "3V3": "#ef6c00", "GND": "#212121", "MEET": "#8e24aa", "PWM": "#f9a825",
         "RICHTING": "#2e7d32", "MOTOR": "#795548", "ENC": "#1565c0", "KNOP": "#00838f", "BRUG": "#757575"}
KLEURNAAM = {"VBAT": "rood", "3V3": "oranje", "GND": "zwart", "MEET": "paars", "PWM": "geel", "RICHTING": "groen",
             "MOTOR": "bruin", "ENC": "blauw", "KNOP": "blauwgroen", "BRUG": "brug"}


def gat(naam):
    """'AF22' of een naam uit VAST -> (x, y)."""
    return VAST[naam] if naam in VAST else pt(naam)


def io(n):
    return esp(str(n))


# ------------------------------------------------------------------ DE draadlijst
# (stap, nr, van-naam, van-gat, naar-naam, naar-gat, soort, spanning, opmerking)
D = []


def d(stap, nr, vn, vg, nn, ng, soort, v, opm="", via=None):
    D.append(dict(stap=stap, nr=str(nr), vn=vn, vg=vg, nn=nn, ng=ng, soort=soort, v=v, opm=opm, via=via or []))


# stap 5: voeding
d(5, 1, "XT30 +", "XT30 +", "SW1 middenpoot", "SW1 midden", "VBAT", "7,0-8,4 V", "rode draad pigtail")
d(5, 2, "XT30 -", "XT30 -", "buck IN-", "buck IN-", "GND", "0 V", "zwarte draad pigtail")
d(5, 3, "SW1 zijpoot", "SW1 zij", "buck IN+", "buck IN+", "VBAT", "7,0-8,4 V (SW1 aan)", "")
# stap 6: batterijmeting
d(6, 7, "buck IN+", "buck IN+", "R1 10k bovenpoot", "R1 boven", "VBAT", "7,0-8,4 V", "R1 = bruin-zwart-oranje")
d(6, 8, "R1 onderpoot", "meetpunt", "R2 bovenpoot", "meetpunt", "BRUG", "2,4-2,8 V", "soldeerbrug = MEETPUNT")
d(6, 9, "R2 5,1k onderpoot", "R2 onder", "buck IN-", "buck IN-", "GND", "0 V", "R2 = groen-bruin-rood", [(-0.2, -35.3), (-0.2, -26.0)])
# stap 7: ESP32
d(7, 10, "buck OUT+", "buck OUT+", "ESP 3V3", "AF22", "3V3", "3,3 V", "")
d(7, 11, "buck OUT-", "buck OUT-", "ESP GND", "AF12", "GND", "0 V", "")
d(7, 12, "meetpunt", "meetpunt", "ESP IO9", io(9), "MEET", "2,4-2,8 V", "NIET aan IN+ !")
# stap 8: H-brug TB6612 (VM..GND in kolom 31, PWMA..GND in kolom 25, rijen AH..AO)
d(8, 15, "buck IN+", "buck IN+", "C1 + (lange poot)", "AF31", "VBAT", "7,0-8,4 V", "PLUS van de batterij!")
d(8, 17, "C1 +", "AF31", "TB VM", "AH31", "VBAT", "7,0-8,4 V", "")
d(8, 16, "buck IN-", "buck IN-", "TB GND", "AO31", "GND", "0 V", "MIN van de batterij!")
d(8, 18, "C1 - (streep)", "AF33", "TB GND", "AJ31", "GND", "0 V", "")
d(8, 19, "ESP 3V3", "AE22", "TB VCC", "AI31", "3V3", "3,3 V", "")
d(8, 20, "TB GND", "AO25", "buck OUT-", "buck OUT-", "GND", "0 V", "")
d(8, 21, "TB PWMA", "AH25", "ESP IO14", io(14), "PWM", "0 V (stil)", "", via=[(24.15, pt("AH25")[1]), (24.15, pt(io(14))[1])])
d(8, 22, "TB AIN1", "AJ25", "ESP IO13", io(13), "RICHTING", "0 of 3,3 V", "", via=[(23.55, pt("AJ25")[1]), (23.55, pt(io(13))[1])])
d(8, 23, "TB AIN2", "AI25", "ESP IO12", io(12), "RICHTING", "0 of 3,3 V", "", via=[(23.85, pt("AI25")[1]), (23.85, pt(io(12))[1])])
d(8, 24, "TB PWMB", "AN25", "ESP IO15", io(15), "PWM", "0 V (stil)", "", via=[(22.35, pt("AN25")[1]), (22.35, pt(io(15))[1])])
d(8, 25, "TB BIN1", "AL25", "ESP IO16", io(16), "RICHTING", "0 of 3,3 V", "", via=[(22.95, pt("AL25")[1]), (22.95, pt(io(16))[1])])
d(8, 26, "TB BIN2", "AM25", "ESP IO17", io(17), "RICHTING", "0 of 3,3 V", "", via=[(22.65, pt("AM25")[1]), (22.65, pt(io(17))[1])])
d(8, 27, "TB STBY", "AK25", "ESP IO18", io(18), "RICHTING", "0 V (stil)", "", via=[(23.25, pt("AK25")[1]), (23.25, pt(io(18))[1])])
# stap 9: motoren + encoders (motorkabel L in kolom 13, R in kolom 21, rijen AV..BA)
d(9, 28, "motor L M1", "AV13", "TB AO1", "AK31", "MOTOR", "0 V (stil)", "")
d(9, 29, "motor L M2", "BA13", "TB AO2", "AL31", "MOTOR", "0 V (stil)", "")
d(9, 30, "motor R M1", "AV21", "TB BO1", "AN31", "MOTOR", "0 V (stil)", "")
d(9, 31, "motor R M2", "BA21", "TB BO2", "AM31", "MOTOR", "0 V (stil)", "")
d(9, 32, "enc L C1 (A)", "AX13", "ESP IO39", io(39), "ENC", "0 of 3,3 V", "")
d(9, 33, "enc L C2 (B)", "AY13", "ESP IO40", io(40), "ENC", "0 of 3,3 V", "")
d(9, 34, "enc R C1 (A)", "AX21", "ESP IO41", io(41), "ENC", "0 of 3,3 V", "")
d(9, 35, "enc R C2 (B)", "AY21", "ESP IO42", io(42), "ENC", "0 of 3,3 V", "")
d(9, 36, "enc L VCC", "AZ13", "ESP 3V3", "AF22", "3V3", "3,3 V", "")
d(9, 37, "enc L GND", "AW13", "ESP GND", "AF12", "GND", "0 V", "")
d(9, 38, "enc R VCC", "AZ21", "enc L VCC", "AZ13", "3V3", "3,3 V", "")
d(9, 39, "enc R GND", "AW21", "enc L GND", "AW13", "GND", "0 V", "")
# stap 10: sensor (opdruk QTR van links: 8 7 6 5 4 3 2 1 LEDON VCC GND -> rij H, gat 23..33)
for i, q in enumerate([8, 7, 6, 5, 4, 3, 2, 1]):
    m_, ty = 23 + i, pt(io(i + 1))[1]
    via = ([(m_, ty)] if io(i + 1).endswith("22") else
           [(m_, -33.5 + 0.5 * i), (11.0 - 0.5 * i, -33.5 + 0.5 * i), (11.0 - 0.5 * i, ty)])
    d(10, 40 + i, f"QTR {q}", f"H{23 + i}", f"ESP IO{i + 1}", io(i + 1), "MEET", "0,1-3,3 V", "", via)
d(10, 48, "QTR LEDON", "H31", "ESP IO11", io(11), "MEET", "3,3 V", "", [(31, pt(io(11))[1])])
d(10, 49, "QTR VCC", "H32", "ESP 3V3", "AE22", "3V3", "3,3 V", "", [(32, pt("AE22")[1])])
d(10, 50, "QTR GND", "H33", "ESP GND", "K22", "GND", "0 V", "H32-H33: geen tinbrug!", [(33, -9.6), (22.6, -9.6), (22.6, pt("K22")[1])])
# stap 11: knop + power-led
d(11, 51, "knop pootje 1", "N3", "ESP IO21", io(21), "KNOP", "3,3 V / 0 V ingedrukt", "schuine pootjes")
d(11, 52, "knop pootje 2", "P5", "ESP GND", "L12", "GND", "0 V", "")
d(11, "a", "buck OUT+", "buck OUT+", "R3 330 poot 1", "AK5", "3V3", "3,3 V", "R3 ligt AK5-AO5")
d(11, "b", "R3 poot 2", "AO5", "led + lange poot", "AQ5", "BRUG", "ca. 2 V", "")
d(11, "c", "led - korte poot", "AQ6", "buck OUT-", "buck OUT-", "GND", "0 V", "")

STAPPEN = {
    5: ("Stap 5: voeding (draden 1-3)",
        "XT30 en SW1 zitten op jouw eigen plek: de gaten maken niet uit, enkel de verbindingen.\n"
        "Buck NOG NIET aansluiten aan de ESP. Een nieuwe buck eerst afstellen: batterij op IN, OUT meten, schroefje tot 3,3 V.",
        ["IN+ <-> IN-  (batterij eraf): mag NIET piepen", "SW1 aan: XT30+ <-> buck IN+ piept, SW1 uit: piept niet"]),
    6: ("Stap 6: batterijmeting R1/R2 (draden 7-9)",
        "R1 (10k, bruin-zwart-oranje) zit aan de PLUS-kant, R2 (5,1k, groen-bruin-rood) aan de GND-kant.\n"
        "Verkeerd om = 5 V op het meetpunt = te veel voor de ESP.",
        ["meetpunt <-> buck IN+: ca. 10 kOhm", "meetpunt <-> buck IN-: ca. 5,1 kOhm (multimeter op Ohm)"]),
    7: ("Stap 7: ESP32 voeding + meetdraad (draden 10-12)",
        "Draad 12 vertrekt aan het MEETPUNT (tussen R1 en R2), nooit aan IN+.\n"
        "C2 (optioneel, 100 uF): + AF25 met draad 13 aan AF22, - AE25 met draad 14 aan AF12.",
        ["3V3 AF22 <-> GND AF12: mag NIET piepen", "IO9 " + io(9) + " <-> meetpunt: piept",
         "IO9 " + io(9) + " <-> buck IN+: mag NIET piepen"]),
    8: ("Stap 8: H-brug TB6612 + C1 (draden 15-27)",
        "LET OP draad 15 en 16: 15 = PLUS (IN+) naar C1+/VM, 16 = MIN (IN-) naar GND AO31. Omgekeerd = kortsluiting!\n"
        "C1: streep (-) in AF33, lange poot (+) in AF31. Opschriften van de module naar boven.",
        ["VM AH31 <-> GND AO31: mag NIET piepen", "VM AH31 <-> buck IN+: piept", "GND AO31 <-> GND K22: piept",
         "VCC AI31 <-> 3V3 AE22: piept"]),
    9: ("Stap 9: motoren + encoders (draden 28-39)",
        "Volg de OPDRUK op het motorprintje (M1 GND C1 C2 VCC M2), niet de draadkleur.\n"
        "Encoders werkten al (getest): links en rechts tellen vooruit positief.",
        ["enc VCC AZ13 <-> 3V3 AF22: piept", "enc GND AW13 <-> GND AF12: piept",
         "AZ13 <-> AW13: mag NIET piepen"]),
    10: ("Stap 10: sensor QTR-8A (draden 40-50)",
         "Kabel in rij H in de volgorde van de opdruk: 8 7 6 5 4 3 2 1 LEDON VCC GND (gat 23..33).\n"
         "Jumper '3.3V BYPASS' op de QTR dicht. Volgorde sensoren omgekeerd? -> 'invert sensor' (niet hersolderen).",
         ["VCC H32 <-> GND H33: mag NIET piepen", "H32 <-> 3V3 AE22: piept", "H33 <-> GND K22: piept"]),
    11: ("Stap 11: start/stop-knop + power-led (draden 51-52, a-c)",
         "Knop: twee pootjes SCHUIN tegenover elkaar. Richting maakt niet uit.\n"
         "Power-led: lange poot = +. Knop- en ledgaten zijn een voorstel: liggen er draden, schuif een paar gaten op.",
         ["knop niet ingedrukt: N3 <-> P5 piept NIET", "knop ingedrukt: N3 <-> P5 piept"]),
}


def teken_draad(ax, w, actief):
    pts = [gat(w["vg"])] + list(w["via"]) + [gat(w["ng"])]
    xs, ys = zip(*pts)
    if not actief:
        ax.plot(xs, ys, color="#d0d0d0", lw=1.1, zorder=3)
        return
    k = KLEUR[w["soort"]]
    ax.plot(xs, ys, color=k, lw=2.2, zorder=5, solid_capstyle="round", solid_joinstyle="round")
    for x, y in (pts[0], pts[-1]):
        ax.plot(x, y, "s", ms=7, mfc=k, mec="k", zorder=7)
    seg = max(range(len(pts) - 1), key=lambda j: abs(pts[j + 1][0] - pts[j][0]) + abs(pts[j + 1][1] - pts[j][1]))
    (xa, ya), (xb, yb) = pts[seg], pts[seg + 1]
    f = 0.35 if int(w["nr"], 36) % 2 else 0.6
    ax.text(xa + f * (xb - xa), ya + f * (yb - ya), w["nr"], fontsize=8, weight="bold", ha="center", va="center",
            color=k, bbox=dict(boxstyle="circle,pad=0.2", fc="white", ec=k, lw=1.2), zorder=8)


def label_gaten(ax, draden):
    """Gatcode + verwachte spanning naast elk eindpunt (1x per punt)."""
    gezien = {}
    for w in draden:
        for naam, code in ((w["vn"], w["vg"]), (w["nn"], w["ng"])):
            gezien.setdefault(code, (naam, w["v"]))
    for code, (naam, v) in gezien.items():
        x, y = gat(code)
        tekst = (code if code not in VAST else naam) + "  " + v
        if code.startswith("H") and code[1:].isdigit():          # sensorkabel rij H: verticaal erboven
            kort = naam.replace("QTR ", "") + " " + code
            ax.text(x, y + 0.7, kort + "  " + v.replace(" V", ""), fontsize=5.8, rotation=90, ha="center",
                    va="bottom", color="#555555", style="italic", zorder=9,
                    bbox=dict(fc="white", ec="#c8c8c8", lw=0.4, pad=0.15, boxstyle="round"))
            continue
        links = ((x < 17 and not naam.startswith(("buck OUT", "R1", "R2", "meetpunt"))) or 23.5 < x < 27 or code == "AF31") and code != "AQ6"
        ax.text(x + (-0.6 if links else 0.6), y, tekst, fontsize=6.3, ha="right" if links else "left", va="center",
                color="#555555", style="italic", zorder=9,
                bbox=dict(fc="white", ec="#c8c8c8", lw=0.4, pad=0.2, boxstyle="round"))


def pagina(stap, pdf):
    titel, uitleg, bel = STAPPEN[stap]
    b = Blad(titel)
    ax = b.ax
    # XT30 en SW1 (eigen plek, naast de print getekend)
    ax.add_patch(Rectangle((-8.0, -40.8), 2.0, 3.6, fc="#ffecb3", ec="#bf360c", lw=1, zorder=4))
    ax.text(-7.0, -41.5, "XT30\n(batterij)", ha="center", va="top", fontsize=6.5, color="#bf360c")
    ax.add_patch(Rectangle((-8.0, -33.8), 2.0, 3.6, fc="#fff59d", ec="#f57f17", lw=1, zorder=4))
    ax.text(-7.0, -29.6, "SW1", ha="center", va="bottom", fontsize=6.5, color="#f57f17", weight="bold")
    nu = [w for w in D if w["stap"] == stap]
    for w in D:
        if w["stap"] < stap:
            teken_draad(ax, w, False)
    for w in nu:
        teken_draad(ax, w, True)
    label_gaten(ax, nu)
    # legende
    for i, s in enumerate(["VBAT", "3V3", "GND", "MEET", "PWM", "RICHTING", "MOTOR", "ENC", "KNOP"]):
        y = -18 - 1.35 * i
        ax.plot([35.6, 36.8], [y, y], color=KLEUR[s], lw=3)
        ax.text(37.1, y, {"VBAT": "rood = batterij 7-8,4 V", "3V3": "oranje = 3,3 V", "GND": "zwart = GND 0 V",
                          "MEET": "paars = meet/sensor", "PWM": "geel = PWM", "RICHTING": "groen = richting/STBY",
                          "MOTOR": "bruin = motor", "ENC": "blauw = encoder", "KNOP": "blauwgroen = knop"}[s],
                fontsize=6.3, va="center")
    ax.plot([35.6, 36.8], [-18 - 1.35 * 9] * 2, color="#d0d0d0", lw=2)
    ax.text(37.1, -18 - 1.35 * 9, "lichtgrijs = vorige stappen", fontsize=6.3, va="center")
    # tabel
    regels = [uitleg, "", f"{'':3} {'nr':>3}  {'kleur':<10} {'van':<28} {'naar':<28} {'moet meten':<22}",
              "-" * 104]
    for w in nu:
        van = f"{w['vn']} ({w['vg']})" if w["vg"] not in VAST else w["vn"]
        naar = f"{w['nn']} ({w['ng']})" if w["ng"] not in VAST else w["nn"]
        regels.append(f"[ ] {w['nr']:>3}  {KLEURNAAM[w['soort']]:<10} {van:<28} {naar:<28} {w['v']:<22}"
                      + (f" {w['opm']}" if w["opm"] else ""))
    regels += ["", "DOORBELTEST (batterij ERAF, multimeter op piep):"] + ["[ ] " + x for x in bel]
    regels += ["SPANNING (batterij erop, SW1 aan, robot stil): zwarte pen op " + ("buck IN- (GND)" if stap < 7 else "K22 (GND)") + ", rode pen op elk vierkantje."]
    ax.text(-6.5, -59.0, "\n".join(regels), ha="left", va="top", fontsize=6.6, family="monospace")
    ax.set_xlim(-10, 47)
    ax.set_ylim(-59.5 - 1.15 * len(regels), 3)
    ax.axis("off")
    naam = f"controleboek_stap{stap:02d}.png"
    b.fig.savefig(os.path.join(HIER, naam), dpi=130, bbox_inches="tight")
    pdf.savefig(b.fig, bbox_inches="tight")
    plt.close(b.fig)
    print("->", naam)


def voorblad(pdf):
    fig, ax = plt.subplots(figsize=(10, 14.5))
    ax.axis("off")
    tekst = [
        "CONTROLEBOEK LINEFOLLOWER - alle draden, 1 pagina per bouwstap",
        "",
        "Werkwijze per pagina:",
        "  1. Batterij ERAF. Vergelijk elke gekleurde draad met je print (begin- en eindgat). Vink af.",
        "  2. Doorbeltest (multimeter op piep). 'Mag NIET piepen' = kortsluiting als het toch piept.",
        "  3. Pas als alles klopt: batterij erop, SW1 aan, spanningen meten (zwarte pen op K22).",
        "  NOOIT solderen met de batterij erop.",
        "",
        "Kleuren:  rood = batterij (7-8,4 V)   oranje = 3,3 V   zwart = GND (0 V)   paars = meet/sensor",
        "          geel = PWM   groen = richting/STBY   bruin = motor   blauw = encoder   blauwgroen = knop",
        "",
        "Telling: letter = rij vanaf VOOR (A..BB), nummer = gat vanaf LINKS (1..33), print bovenkant, sensor van je weg.",
        "ESP32: rechter pinrij (J1) in kolom 22, linker pinrij (J3) in kolom 12, pin 1 achteraan in rij AF.",
        "Draden zijn RECHT getekend: enkel begin- en eindgat tellen, de route mag je zelf kiezen.",
        "",
        "GROTE DOORBELTEST VOOR DE EERSTE KEER STROOM (batterij eraf):",
        "  mag NIET piepen:  buck IN+ <-> IN-     buck OUT+ <-> OUT-     VM AH31 <-> GND AO31",
        "                    3V3 AE22 <-> GND K22     QTR VCC H32 <-> GND H33",
        "  moet WEL piepen (alle GND samen):  K22 = AF12 = L12 = AO31 = AJ31 = AO25 = buck IN- = buck OUT- = H33",
        "  moet WEL piepen (alle 3,3 V samen): AF22 = AE22 = buck OUT+ = AI31 = H32 = AZ13",
        "",
        "SPANNINGEN (batterij erop, SW1 aan, robot stil, zwarte pen op K22):",
        "  buck IN+, C1+ AF31, VM AH31 ......... 7,0-8,4 V (batterij)",
        "  buck OUT+, AF22, AE22, AI31, H32 ..... 3,3 V",
        "  meetpunt en IO9 (" + io(9) + ") ............. 2,4-2,8 V, beide GELIJK",
        "  alle GND-punten ...................... 0 V",
        "  Meer dan 3,6 V op een ESP-pin (kolom 12 of 22)?  Meteen SW1 uit.",
        "",
        "Na de controle, in de software (niet hersolderen):",
        "  sensoren omgekeerd -> invert sensor     motor draait achteruit -> invert motorl / invert motorr",
        "  teller telt achteruit -> invert encl / invert encr       (gsm-pagina, tab Test)",
    ]
    ax.text(0.02, 0.98, "\n".join(tekst), va="top", ha="left", fontsize=8.6, family="monospace",
            transform=ax.transAxes)
    fig.savefig(os.path.join(HIER, "controleboek_stap00.png"), dpi=130, bbox_inches="tight")
    pdf.savefig(fig, bbox_inches="tight")
    plt.close(fig)
    print("-> controleboek_stap00.png")


if __name__ == "__main__":
    with PdfPages(os.path.join(HIER, "controleboek.pdf")) as pdf:
        voorblad(pdf)
        for s in sorted(STAPPEN):
            pagina(s, pdf)
    print("-> controleboek.pdf")
