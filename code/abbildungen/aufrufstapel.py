"""Erzeugt die Abbildung des Aufrufstapels für Termin 5 (Folie „Der Aufrufstapel“).

Aufruf aus dem Repository-Stamm:
    python3 code/abbildungen/aufrufstapel.py
    node code/abbildungen/svg_zu_png.js assets/images/aufrufstapel.svg

Vier Momentaufnahmen des Programms aus der Vorlesung: main ruft
kinetische_energie(m, v) auf, diese ruft quadrat(v) auf. Jeder Aufruf legt
einen Stack-Frame mit Parametern und lokalen Variablen oben auf den Stapel;
nach return wird er wieder entfernt. Der aktive Frame ist rot umrandet.
"? " steht für eine noch nicht belegte Variable (unbestimmter Wert).
"""

from pathlib import Path

GRAU = "#656D76"
ROT = "#E2001A"
FLAECHE = "#F5F5F7"
SPALTE = 236       # Breite einer Momentaufnahme
FRAME_B = 200      # Breite eines Stack-Frames
KOPF = 26          # Höhe der Titelzeile eines Frames
ZEILE = 22         # Höhe einer Variablenzeile
BODEN = 300        # y-Koordinate der Stapelunterkante

AUFNAHMEN = [
    ("1  main läuft", [("main", ["m = 600", "v = 20", "e = ?"])]),
    ("2  Aufruf kinetische_energie", [
        ("main", ["m = 600", "v = 20", "e = ?"]),
        ("kinetische_energie", ["m = 600", "v = 20", "e = ?"]),
    ]),
    ("3  Aufruf quadrat", [
        ("main", ["m = 600", "v = 20", "e = ?"]),
        ("kinetische_energie", ["m = 600", "v = 20", "e = ?"]),
        ("quadrat", ["x = 20"]),
    ]),
    ("4  nach beiden Rückgaben", [("main", ["m = 600", "v = 20", "e = 120000"])]),
]


def text(x, y, inhalt, anker="start", klasse=""):
    k = f' class="{klasse}"' if klasse else ""
    return f'<text x="{x}" y="{y}" text-anchor="{anker}"{k}>{inhalt}</text>'


def frame(x, y_unten, name, variablen, aktiv):
    """Zeichnet einen Stack-Frame mit Unterkante y_unten; liefert (Teile, Höhe)."""
    h = KOPF + ZEILE * len(variablen) + 8
    y = y_unten - h
    farbe = ROT if aktiv else GRAU
    breite = 2.5 if aktiv else 1.5
    teile = [
        f'<rect x="{x}" y="{y}" width="{FRAME_B}" height="{h}" rx="4" fill="#FFFFFF" '
        f'stroke="{farbe}" stroke-width="{breite}"/>',
        f'<rect x="{x}" y="{y}" width="{FRAME_B}" height="{KOPF}" rx="4" fill="{FLAECHE}" '
        f'stroke="{farbe}" stroke-width="{breite}"/>',
        text(x + 10, y + 18, name, klasse="titel"),
    ]
    for i, v in enumerate(variablen):
        teile.append(text(x + 16, y + KOPF + 18 + i * ZEILE, v, klasse="code"))
    return teile, h


def main():
    breite = 20 + SPALTE * len(AUFNAHMEN)
    hoehe = BODEN + 20
    teile = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{breite}" height="{hoehe}" '
        f'viewBox="0 0 {breite} {hoehe}" font-family="Inter, Helvetica, Arial, sans-serif">',
        '<style>text { fill: #1D1D1F; font-size: 15px; } '
        '.titel { font-weight: 600; font-size: 14px; } '
        '.code { font-family: "DejaVu Sans Mono", Consolas, monospace; font-size: 14px; } '
        '.kopf { fill: #656D76; font-size: 14px; }</style>',
        f'<rect width="{breite}" height="{hoehe}" fill="#FFFFFF"/>',
    ]
    for n, (titel, frames) in enumerate(AUFNAHMEN):
        x = 20 + n * SPALTE
        teile.append(text(x, 22, titel, klasse="kopf"))
        y_unten = BODEN
        for i, (name, variablen) in enumerate(frames):
            aktiv = i == len(frames) - 1
            f_teile, h = frame(x, y_unten, name, variablen, aktiv)
            teile += f_teile
            y_unten -= h + 6
        teile.append(f'<line x1="{x - 6}" y1="{BODEN + 4}" x2="{x + FRAME_B + 6}" '
                     f'y2="{BODEN + 4}" stroke="{GRAU}" stroke-width="2"/>')
    teile.append('</svg>')
    ziel = Path(__file__).resolve().parents[2] / "assets" / "images" / "aufrufstapel.svg"
    ziel.write_text("\n".join(teile) + "\n", encoding="utf-8")
    print(ziel)


if __name__ == "__main__":
    main()
