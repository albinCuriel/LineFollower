"""pdf_naar_svg.py - parcours-PDF van de docent -> SVG (px op 96 dpi) voor de simulatie (simulatie/baan.py).

  uv run --no-project --with pymupdf python pdf_naar_svg.py parcours1

Neemt alle zwart gevulde vormen over (de lijnstukken en de startstreepjes), behalve het infokader linksonder.
"""
import pathlib
import sys

import fitz

HIER = pathlib.Path(__file__).parent
PT_NAAR_PX = 96 / 72


def omzetten(naam):
    pagina = fitz.open(HIER / f"{naam}.pdf")[0]
    w, h = pagina.rect.width * PT_NAAR_PX, pagina.rect.height * PT_NAAR_PX
    paden = []
    for dr in pagina.get_drawings():
        r = dr["rect"]
        if dr.get("fill") is None:
            continue
        # Het infokader is een grote rechtopstaande rechthoek. Een schuin lijnstuk heeft ook een grote
        # omhullende rechthoek, maar zijn randen staan schuin: die moet blijven.
        def recht(it):
            if it[0] in ("re",):
                return True
            if it[0] == "l":
                return abs(it[1].x - it[2].x) < 1 or abs(it[1].y - it[2].y) < 1
            if it[0] == "qu":
                q = it[1]
                return abs(q.ul.x - q.ll.x) < 1 or abs(q.ul.y - q.ll.y) < 1
            return False
        if r.width > 300 and r.height > 300 and all(recht(it) for it in dr["items"]):
            continue                      # infokader
        d = []
        def p(pt):
            return f"{pt.x * PT_NAAR_PX:.2f},{pt.y * PT_NAAR_PX:.2f}"
        for it in dr["items"]:
            if it[0] == "l":
                d += [f"M{p(it[1])}" if not d else "", f"L{p(it[2])}"]
            elif it[0] == "c":
                d += [f"M{p(it[1])}" if not d else "", f"C{p(it[2])} {p(it[3])} {p(it[4])}"]
            elif it[0] == "re":
                q = it[1]
                d += [f"M{q.x0 * PT_NAAR_PX:.2f},{q.y0 * PT_NAAR_PX:.2f} h{q.width * PT_NAAR_PX:.2f} "
                      f"v{q.height * PT_NAAR_PX:.2f} h{-q.width * PT_NAAR_PX:.2f}"]
            elif it[0] == "qu":
                q = it[1]
                d += [f"M{p(q.ul)} L{p(q.ur)} L{p(q.lr)} L{p(q.ll)}"]
        paden.append(f'<path d="{" ".join(s for s in d if s)} Z" fill="black"/>')
    svg = (f'<svg xmlns="http://www.w3.org/2000/svg" width="{w:.0f}" height="{h:.0f}" '
           f'viewBox="0 0 {w:.2f} {h:.2f}">\n' + "\n".join(paden) + "\n</svg>\n")
    (HIER / f"{naam}.svg").write_text(svg, encoding="utf-8")
    print(f"{naam}.svg: {len(paden)} vormen")


if __name__ == "__main__":
    omzetten(sys.argv[1] if len(sys.argv) > 1 else "parcours1")
