"""Verdeel de A0-parcours over A4-bladen op WARE GROOTTE (afdrukken op 100 %, dan aan elkaar plakken).

Elk blad toont zijn eigen vak (stippellijn) plus 10 mm rand rondom. Die rand is exact hetzelfde
beeld als op het buurblad: knip links/boven langs de stippellijn en leg het blad op de buur.
Gebruik:  py -3 maak_a4.py      -> a4/parcours1_A4.pdf ... (+ voorblad met plattegrond)
"""
import math
import pathlib

import fitz  # PyMuPDF

MM = 72 / 25.4
RAND = 10           # mm extra beeld rond het vak (= kleefrand, valt binnen de printermarge)
HIER = pathlib.Path(__file__).parent
UIT = HIER / "a4"


def schikking(b, h):
    """Kies staand of liggend A4: het minst aantal bladen."""
    opties = []
    for naam, (pw, ph) in (("staand", (210, 297)), ("liggend", (297, 210))):
        vw, vh = pw - 2 * RAND, ph - 2 * RAND
        k, r = math.ceil(b / vw), math.ceil(h / vh)
        opties.append((k * r, naam, pw, ph, vw, vh, k, r))
    return min(opties)


def is_tekstvak(d):
    """Groot zwart rechthoekig vlak (het kader 'Lengte parcours'), geen lijnstuk."""
    r = d["rect"]
    if d.get("fill") != (0.0, 0.0, 0.0) or min(r.width, r.height) < 40 * MM:
        return False
    pts = [q for it in d["items"] if it[0] == "l" for q in it[1:]]
    if [it[0] for it in d["items"]] == ["re"]:
        return True
    return len(d["items"]) == 4 and all(
        (abs(q.x - r.x0) < 1 or abs(q.x - r.x1) < 1) and (abs(q.y - r.y0) < 1 or abs(q.y - r.y1) < 1) for q in pts)


def zwart_in(pg, rect):
    """Staat er lijn (zwart) in dit gebied? (render op lage resolutie)"""
    pix = pg.get_pixmap(clip=rect, dpi=12, colorspace=fitz.csGRAY)
    return min(pix.samples) < 128 if pix.samples else False


def maak(bron_pad):
    bron = fitz.open()
    bron.insert_pdf(fitz.open(bron_pad))
    p = bron[0]
    vakken = [d["rect"] for d in p.get_drawings() if is_tekstvak(d)]
    info = ""
    for r in vakken:                       # zwart tekstvak wegwerken (inkt); de tekst komt op het voorblad
        info = " ".join(p.get_text("text", clip=r).split())
        p.draw_rect(fitz.Rect(r.x0 - 2 * MM, r.y0 - 2 * MM, r.x1 + 2 * MM, r.y1 + 2 * MM),
                    color=None, fill=(1, 1, 1), overlay=True)
    bbox = fitz.Rect()
    for d in p.get_drawings():
        if not is_tekstvak(d) and d.get("fill") != (1, 1, 1):
            bbox |= d["rect"]
    bbox = fitz.Rect(bbox.x0 - 5 * MM, bbox.y0 - 5 * MM, bbox.x1 + 5 * MM, bbox.y1 + 5 * MM)
    b, h = bbox.width / MM, bbox.height / MM
    n, stand, pw, ph, vw, vh, kol, rij = schikking(b, h)
    # het raster centreren op de inhoud
    x0 = bbox.x0 - (kol * vw * MM - bbox.width) / 2
    y0 = bbox.y0 - (rij * vh * MM - bbox.height) / 2
    naam = bron_pad.stem
    doc = fitz.open()

    # ---- voorblad: plattegrond met bladnummers + werkwijze
    vb = doc.new_page(width=297 * MM, height=210 * MM)
    kader = fitz.Rect(15 * MM, 30 * MM, 282 * MM, 150 * MM)
    totaal = fitz.Rect(x0, y0, x0 + kol * vw * MM, y0 + rij * vh * MM)
    s = min(kader.width / totaal.width, kader.height / totaal.height)
    doel = fitz.Rect(kader.x0, kader.y0, kader.x0 + totaal.width * s, kader.y0 + totaal.height * s)
    vb.show_pdf_page(doel, bron, 0, clip=totaal)
    for r_ in range(rij):
        for k_ in range(kol):
            c = fitz.Rect(doel.x0 + k_ * vw * MM * s, doel.y0 + r_ * vh * MM * s,
                          doel.x0 + (k_ + 1) * vw * MM * s, doel.y0 + (r_ + 1) * vh * MM * s)
            vak = fitz.Rect(x0 + k_ * vw * MM, y0 + r_ * vh * MM, x0 + (k_ + 1) * vw * MM, y0 + (r_ + 1) * vh * MM)
            if zwart_in(p, vak):
                vb.draw_rect(c, color=(0.85, 0.2, 0.1), width=0.8)
                vb.insert_text((c.x0 + 3, c.y0 + 11), f"{chr(65 + r_)}{k_ + 1}", fontsize=10, color=(0.85, 0.2, 0.1))
            else:
                vb.draw_rect(c, color=(0.7, 0.7, 0.7), width=0.5, dashes="[2 2] 0")
                vb.insert_text((c.x0 + 3, c.y0 + 11), "leeg: niet afdrukken", fontsize=7, color=(0.6, 0.6, 0.6))
    vb.insert_text((15 * MM, 18 * MM), f"{naam} op A4 ({info}) - {stand}, {rij} rijen (A..{chr(64 + rij)}) x {kol} kolommen",
                   fontsize=15)
    tekst = [
        "1. Afdrukken op WARE GROOTTE / 100 % (NIET 'aanpassen aan pagina'). Controleer de meetlat van 100 mm op elk blad.",
        "2. Leg de bladen zoals op de plattegrond: rij A bovenaan, kolom 1 links. Het blad-ID staat rechtsonder op elk blad.",
        "3. Knip bij elk blad de LINKER- en BOVENrand weg langs de stippellijn (niet bij kolom 1 / rij A).",
        "4. Leg het geknipte blad op zijn buur: de lijn moet naadloos doorlopen, de kruisjes vallen op elkaar. Plak met tape.",
        f"Lijnbreedte 15 mm. Rand van {RAND} mm rond elk vak = overlap met het buurblad (zelfde beeld).",
    ]
    for i, t in enumerate(tekst):
        vb.insert_text((15 * MM, (160 + 8 * i) * MM), t, fontsize=10)

    # ---- de bladen zelf (lege vakken overslaan)
    gebruikt = 0
    for r_ in range(rij):
        for k_ in range(kol):
            vak = fitz.Rect(x0 + k_ * vw * MM, y0 + r_ * vh * MM, x0 + (k_ + 1) * vw * MM, y0 + (r_ + 1) * vh * MM)
            if not zwart_in(p, vak):
                continue
            gebruikt += 1
            pg = doc.new_page(width=pw * MM, height=ph * MM)
            clip = fitz.Rect(vak.x0 - RAND * MM, vak.y0 - RAND * MM, vak.x1 + RAND * MM, vak.y1 + RAND * MM)
            pg.show_pdf_page(pg.rect, bron, 0, clip=clip)      # schaal 1:1 (pagina = clip-grootte)
            v = fitz.Rect(RAND * MM, RAND * MM, (pw - RAND) * MM, (ph - RAND) * MM)
            grijs = (0.45, 0.45, 0.45)
            if k_ > 0:
                pg.draw_line(v.tl, v.bl, color=grijs, width=0.6, dashes="[4 3] 0")
                pg.insert_text((2 * MM, v.y0 + 40 * MM), "knip", fontsize=7, color=grijs, rotate=90)
            if r_ > 0:
                pg.draw_line(v.tl, v.tr, color=grijs, width=0.6, dashes="[4 3] 0")
                pg.insert_text((v.x0 + 30 * MM, 6 * MM), "knip", fontsize=7, color=grijs)
            # kruisjes op de vakhoeken (vallen op die van het buurblad)
            for pt in (v.tl, v.tr, v.bl, v.br):
                pg.draw_line(pt - (4 * MM, 0), pt + (4 * MM, 0), color=grijs, width=0.4)
                pg.draw_line(pt - (0, 4 * MM), pt + (0, 4 * MM), color=grijs, width=0.4)
            # ID + meetlat in de rechter-/onderrand (wordt bedekt door het buurblad of blijft aan de buitenkant)
            pg.insert_text(((pw - RAND + 1.5) * MM, (ph - RAND - 2) * MM),
                           f"{naam[-1]}-{chr(65 + r_)}{k_ + 1}", fontsize=8, color=(0.85, 0.2, 0.1), rotate=90)
            y = (ph - 4) * MM
            pg.draw_line(((RAND + 20) * MM, y), ((RAND + 120) * MM, y), color=(0, 0, 0), width=0.6)
            for i in range(11):
                xx = (RAND + 20 + 10 * i) * MM
                pg.draw_line((xx, y - (1.5 if i % 5 else 2.5) * MM), (xx, y), color=(0, 0, 0), width=0.4)
            pg.insert_text(((RAND + 122) * MM, y), "100 mm", fontsize=6)
    UIT.mkdir(exist_ok=True)
    uit = UIT / f"{naam}_A4.pdf"
    doc.save(uit, garbage=3, deflate=True)
    print(f"{uit.name}: {gebruikt} bladen {stand} ({rij}x{kol}) + voorblad, inhoud {b:.0f}x{h:.0f} mm")
    return uit


if __name__ == "__main__":
    for f in ("parcours1.pdf", "parcours2.pdf", "parcours3.pdf"):
        maak(HIER / f)
