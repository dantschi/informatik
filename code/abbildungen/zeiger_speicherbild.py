"""Erzeugt die Speicherbilder zu Zeigern für Termin 7
(Folien „Zeigervariablen“ und „Zeiger als Parameter“).

Aufruf aus dem Repository-Stamm:
    python3 code/abbildungen/zeiger_speicherbild.py
    node code/abbildungen/svg_zu_png.js assets/images/zeiger_variable.svg
    node code/abbildungen/svg_zu_png.js assets/images/zeiger_parameter.svg

Ein Kästchen steht für eine Variable mit Name (darüber), Adresse (darunter)
und Wert (im Kästchen). Ein Zeiger enthält als Wert eine Adresse; der Pfeil
führt von diesem Wert zu der Variablen, die an dieser Adresse liegt. Die
Adressen sind didaktische Annahmen; reale Adressen sind größer und ändern
sich von Programmlauf zu Programmlauf. Ein int belegt mit GCC auf x86-64
4 Byte, ein Zeiger 8 Byte; die Abstände der Beispieladressen sind deshalb
nur Platzhalter, keine Speicherbelegung.
"""

from pathlib import Path

GRAU = "#656D76"
ROT = "#E2001A"
FLAECHE = "#F5F5F7"
BOX_B = 120
BOX_H = 44
STIL = ('<style>text { fill: #1D1D1F; font-size: 15px; } '
        '.code { font-family: "DejaVu Sans Mono", Consolas, monospace; font-size: 15px; } '
        '.klein { font-family: "DejaVu Sans Mono", Consolas, monospace; font-size: 13px; fill: #656D76; } '
        '.kopf { fill: #656D76; font-size: 14px; } '
        '.titel { font-weight: 600; font-size: 14px; }</style>')
PFEIL = (f'<defs><marker id="spitze" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="8" '
         f'markerHeight="8" orient="auto-start-reverse"><path d="M 0 0 L 10 5 L 0 10 z" '
         f'fill="{ROT}"/></marker></defs>')


def text(x, y, inhalt, anker="start", klasse=""):
    k = f' class="{klasse}"' if klasse else ""
    return f'<text x="{x}" y="{y}" text-anchor="{anker}"{k}>{inhalt}</text>'


def variable(x, y, name, adresse, wert, zeiger=False):
    """Kästchen mit Name darüber, Wert innen und Adresse darunter."""
    farbe = ROT if zeiger else GRAU
    return [
        text(x + BOX_B / 2, y - 8, name, anker="middle", klasse="code"),
        f'<rect x="{x}" y="{y}" width="{BOX_B}" height="{BOX_H}" rx="4" fill="{FLAECHE}" '
        f'stroke="{farbe}" stroke-width="{2 if zeiger else 1.5}"/>',
        text(x + BOX_B / 2, y + BOX_H / 2 + 5, wert, anker="middle", klasse="code"),
        text(x + BOX_B / 2, y + BOX_H + 18, f"Adresse {adresse}", anker="middle", klasse="klein"),
    ]


def svg(breite, hoehe, teile, datei):
    kopf = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{breite}" height="{hoehe}" '
            f'viewBox="0 0 {breite} {hoehe}" font-family="Inter, Helvetica, Arial, sans-serif">',
            STIL, PFEIL, f'<rect width="{breite}" height="{hoehe}" fill="#FFFFFF"/>']
    ziel = Path(__file__).resolve().parents[2] / "assets" / "images" / datei
    ziel.write_text("\n".join(kopf + teile + ['</svg>']) + "\n", encoding="utf-8")
    print(ziel)


def zeiger_variable():
    """int fuel = 1500; int *p = &fuel; *p = *p - 100;"""
    teile = [text(20, 26, "int fuel = 1500;   int *p = &amp;fuel;   *p = *p - 100;", klasse="code")]
    teile += variable(110, 70, "fuel", "2000", "1500 → 1400")
    teile += variable(470, 70, "p", "2008", "2000", zeiger=True)
    # Pfeil vom Wert des Zeigers zu fuel
    teile.append(f'<path d="M 470 92 L 236 92" fill="none" stroke="{ROT}" stroke-width="2" '
                 f'marker-end="url(#spitze)"/>')
    teile.append(text(353, 84, "zeigt auf", anker="middle", klasse="kopf"))
    svg(620, 150, teile, "zeiger_variable.svg")


def zeiger_parameter():
    """main: int a = 5; verdopple(&a); mit void verdopple(int *x) { *x = 2 * *x; }"""
    teile = []
    # Frame main
    teile.append(f'<rect x="20" y="40" width="270" height="124" rx="6" fill="#FFFFFF" '
                 f'stroke="{GRAU}" stroke-width="1.5"/>')
    teile.append(text(34, 62, "main", klasse="titel"))
    teile += variable(110, 92, "a", "1000", "5 → 10")
    # Frame verdopple
    teile.append(f'<rect x="340" y="40" width="300" height="124" rx="6" fill="#FFFFFF" '
                 f'stroke="{ROT}" stroke-width="2"/>')
    teile.append(text(354, 62, "verdopple", klasse="titel"))
    teile += variable(450, 92, "x", "1100", "1000", zeiger=True)
    teile.append(f'<path d="M 450 114 L 236 114" fill="none" stroke="{ROT}" stroke-width="2" '
                 f'marker-end="url(#spitze)"/>')
    teile.append(text(20, 26, "verdopple(&amp;a);   in verdopple: *x = 2 * *x;", klasse="code"))
    teile.append(text(330, 192, "x ist eine Kopie der Adresse von a; *x ist a selbst.",
                      anker="middle", klasse="kopf"))
    svg(660, 208, teile, "zeiger_parameter.svg")


if __name__ == "__main__":
    zeiger_variable()
    zeiger_parameter()
