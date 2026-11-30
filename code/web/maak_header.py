"""Zet code/web/index.html om naar code/lib/lf_esp32/src/webpagina.h (de pagina zit in de firmware).

  py -3 maak_header.py

Draai dit na elke wijziging aan index.html en compileer daarna opnieuw.
"""
import os
import re

HIER = os.path.dirname(os.path.abspath(__file__))
BRON = os.path.join(HIER, "index.html")
DOEL = os.path.join(HIER, "..", "lib", "lf_esp32", "src", "webpagina.h")

html = open(BRON, encoding="utf-8").read()
# kleiner maken: commentaar en inspringing weg (de pagina blijft leesbaar in index.html)
html = re.sub(r"<!--.*?-->", "", html, flags=re.S)
html = re.sub(r"/\*.*?\*/", "", html, flags=re.S)
html = "\n".join(r.strip() for r in html.splitlines() if r.strip() and not r.strip().startswith("// "))
assert ")rawpagina\"" not in html
with open(DOEL, "w", encoding="utf-8", newline="\n") as f:
    f.write("// webpagina.h - GEGENEREERD uit code/web/index.html door code/web/maak_header.py. Niet met de hand wijzigen.\n")
    f.write("#pragma once\n#include <pgmspace.h>\n\n")
    f.write('static const char WEBPAGINA[] PROGMEM = R"rawpagina(' + html + ')rawpagina";\n')
print(f"{DOEL}: {len(html.encode('utf-8'))} bytes")
