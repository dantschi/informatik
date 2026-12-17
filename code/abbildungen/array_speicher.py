"""Erzeugt die Abbildung zum Speicherlayout eines Arrays für Termin 6
(Folie „Ein Array im Speicher“).

Aufruf aus dem Repository-Stamm:
    python3 code/abbildungen/array_speicher.py
    node code/abbildungen/svg_zu_png.js assets/images/array_speicher.svg

Dargestellt ist double hoehe[9] mit den Höhen des Standardgeländes der
Engine (Szenario 0) in m. Die Elemente liegen lückenlos hintereinander; ein
double belegt mit GCC auf x86-64 8 Byte. Die Startadresse 1000 ist eine
didaktische Annahme; reale Adressen sind größer und von Lauf zu Lauf
verschieden. Rechts schließt die Stelle an, an der hoehe[9] läge: Sie gehört
nicht mehr zum Array.
"""

from pathlib import Path

GRAU = "#656D76"
ROT = "#E2001A"
FLAECHE = "#F5F5F7"
LINKS = 150        # x der ersten Zelle (links Platz für die Zeilenbeschriftung)
ZELLE = 84         # Breite einer Zelle
OBEN = 46          # y-Oberkante der Zellen
HOEHE = 48         # Höhe einer Zelle

WERTE = [1000, 2000, 1500, 1000, 100, 100, 800, 1500, 800]
START = 1000       # didaktische Startadresse
GROESSE = 8        # sizeof(double) mit GCC auf x86-64


def text(x, y, inhalt, anker="middle", klasse=""):
    k = f' class="{klasse}"' if klasse else ""
    return f'<text x="{x}" y="{y}" text-anchor="{anker}"{k}>{inhalt}</text>'


def main():
    n = len(WERTE)
    breite = LINKS + ZELLE * (n + 1) + 20
    hoehe = OBEN + HOEHE + 92
    teile = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{breite}" height="{hoehe}" '
        f'viewBox="0 0 {breite} {hoehe}" font-family="Inter, Helvetica, Arial, sans-serif">',
        '<style>text { fill: #1D1D1F; font-size: 15px; } '
        '.code { font-family: "DejaVu Sans Mono", Consolas, monospace; font-size: 15px; } '
        '.kopf { fill: #656D76; font-size: 14px; } '
        '.rot { fill: #E2001A; font-size: 14px; }</style>',
        f'<rect width="{breite}" height="{hoehe}" fill="#FFFFFF"/>',
        text(LINKS - 14, OBEN - 14, "Index", anker="end", klasse="kopf"),
        text(LINKS - 14, OBEN + HOEHE / 2 + 5, "Inhalt", anker="end", klasse="kopf"),
        text(LINKS - 14, OBEN + HOEHE + 24, "Adresse", anker="end", klasse="kopf"),
    ]
    for i, wert in enumerate(WERTE):
        x = LINKS + i * ZELLE
        teile.append(f'<rect x="{x}" y="{OBEN}" width="{ZELLE}" height="{HOEHE}" '
                     f'fill="{FLAECHE}" stroke="{GRAU}" stroke-width="1.5"/>')
        teile.append(text(x + ZELLE / 2, OBEN - 14, f"[{i}]", klasse="code"))
        teile.append(text(x + ZELLE / 2, OBEN + HOEHE / 2 + 5, f"{wert}.0", klasse="code"))
        teile.append(text(x + ZELLE / 2, OBEN + HOEHE + 24, str(START + i * GROESSE), klasse="code"))
    # Stelle hinter dem Array
    x = LINKS + n * ZELLE
    teile.append(f'<rect x="{x + 4}" y="{OBEN}" width="{ZELLE - 8}" height="{HOEHE}" fill="#FFFFFF" '
                 f'stroke="{ROT}" stroke-width="2" stroke-dasharray="6 4"/>')
    teile.append(text(x + ZELLE / 2, OBEN - 14, "[9]", klasse="rot"))
    teile.append(text(x + ZELLE / 2, OBEN + HOEHE / 2 + 5, "?", klasse="rot"))
    teile.append(text(x + ZELLE / 2, OBEN + HOEHE + 24, str(START + n * GROESSE), klasse="rot"))
    # Klammer unter dem Array und Beschriftungen
    y = OBEN + HOEHE + 40
    x0, x1 = LINKS, LINKS + n * ZELLE
    teile.append(f'<path d="M {x0} {y} L {x0} {y + 8} L {x1} {y + 8} L {x1} {y}" fill="none" '
                 f'stroke="{GRAU}" stroke-width="1.5"/>')
    teile.append(text((x0 + x1) / 2, y + 28,
                      "double hoehe[9]: 9 Elemente zu je 8 Byte, lückenlos, zusammen 72 Byte",
                      klasse="kopf"))
    teile.append(text(x + ZELLE / 2, y + 28, "nicht mehr", klasse="rot"))
    teile.append(text(x + ZELLE / 2, y + 46, "Teil des Arrays", klasse="rot"))
    teile.append('</svg>')
    ziel = Path(__file__).resolve().parents[2] / "assets" / "images" / "array_speicher.svg"
    ziel.write_text("\n".join(teile) + "\n", encoding="utf-8")
    print(ziel)


if __name__ == "__main__":
    main()
