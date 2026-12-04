"""Erzeugt die Schaltkennlinie mit Hysterese für Termin 3 als SVG.

Aufruf aus dem Repository-Stamm:
    python3 code/abbildungen/hysterese_kennlinie.py
    node code/abbildungen/svg_zu_png.js assets/images/hysterese_kennlinie.svg

Das Skript schreibt assets/images/hysterese_kennlinie.svg; svg_zu_png.js
wandelt sie mit dem vorinstallierten Chromium (Playwright) in eine PNG-Datei
mit doppelter Auflösung um, weil das PDF-Handout keine SVG-Dateien einbindet.
Modell: Zweipunktregler einer Heizung mit Einschaltschwelle 19,5 °C und
Ausschaltschwelle 20,5 °C (didaktisches Beispiel, keine Messung).
"""

from pathlib import Path

EIN_SCHWELLE = 19.5   # °C
AUS_SCHWELLE = 20.5   # °C
T_MIN, T_MAX = 18.5, 21.5

BREITE, HOEHE = 640, 340
X0, X1 = 110, 600          # Pixelbereich der Temperaturachse
Y_ACHSE = 290              # waagrechte Achse
Y_AUS, Y_EIN = 240, 100    # Lage der beiden Schaltzustände

ROT = "#E2001A"
GRAU = "#656D76"
TEXT = "#1D1D1F"


def x(t):
    """Temperatur in °C -> Pixel."""
    return X0 + (t - T_MIN) / (T_MAX - T_MIN) * (X1 - X0)


def pfeil(x1, y1, x2, y2, farbe):
    return (f'<line x1="{x1:.1f}" y1="{y1:.1f}" x2="{x2:.1f}" y2="{y2:.1f}" '
            f'stroke="{farbe}" stroke-width="3" marker-end="url(#spitze)"/>')


def zahl(t):
    return f"{t:.1f}".replace(".", ",")


def main():
    teile = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{BREITE}" height="{HOEHE}" '
        f'viewBox="0 0 {BREITE} {HOEHE}" font-family="Inter, Helvetica, Arial, sans-serif">',
        '<style>text { fill: #1D1D1F; font-size: 16px; } .klein { font-size: 14px; }</style>',
        '<defs><marker id="spitze" markerUnits="userSpaceOnUse" markerWidth="16" '
        'markerHeight="14" refX="14" refY="7" orient="auto">'
        f'<path d="M0,0 L16,7 L0,14 z" fill="{ROT}"/></marker>'
        '<marker id="achse" markerUnits="userSpaceOnUse" markerWidth="12" markerHeight="10" '
        f'refX="10" refY="5" orient="auto"><path d="M0,0 L12,5 L0,10 z" fill="{GRAU}"/></marker></defs>',
        f'<rect width="{BREITE}" height="{HOEHE}" fill="#FFFFFF"/>',
        # Achsen
        f'<line x1="{X0}" y1="{Y_ACHSE}" x2="{X1 + 20}" y2="{Y_ACHSE}" stroke="{GRAU}" '
        'stroke-width="2" marker-end="url(#achse)"/>',
        f'<line x1="{X0}" y1="{Y_ACHSE}" x2="{X0}" y2="50" stroke="{GRAU}" '
        'stroke-width="2" marker-end="url(#achse)"/>',
        f'<text x="{X1 + 20}" y="{Y_ACHSE + 42}" text-anchor="end">Temperatur in °C</text>',
        f'<text x="{X0 - 10}" y="36" text-anchor="start">Heizung</text>',
        f'<text x="{X0 - 12}" y="{Y_EIN + 5}" text-anchor="end">ein (1)</text>',
        f'<text x="{X0 - 12}" y="{Y_AUS + 5}" text-anchor="end">aus (0)</text>',
    ]
    for t in (19.0, 19.5, 20.0, 20.5, 21.0):
        teile.append(f'<line x1="{x(t):.1f}" y1="{Y_ACHSE}" x2="{x(t):.1f}" y2="{Y_ACHSE + 6}" '
                     f'stroke="{GRAU}" stroke-width="2"/>')
        teile.append(f'<text class="klein" x="{x(t):.1f}" y="{Y_ACHSE + 22}" '
                     f'text-anchor="middle">{zahl(t)}</text>')
    # Hilfslinien an den Schwellen
    for t in (EIN_SCHWELLE, AUS_SCHWELLE):
        teile.append(f'<line x1="{x(t):.1f}" y1="{Y_EIN}" x2="{x(t):.1f}" y2="{Y_ACHSE}" '
                     f'stroke="{GRAU}" stroke-width="1.5" stroke-dasharray="5,4"/>')
    # Kennlinie: obere Linie (ein) bis zur Ausschaltschwelle, untere (aus) ab der Einschaltschwelle
    teile.append(f'<line x1="{x(18.7):.1f}" y1="{Y_EIN}" x2="{x(AUS_SCHWELLE):.1f}" y2="{Y_EIN}" '
                 f'stroke="{ROT}" stroke-width="3"/>')
    teile.append(f'<line x1="{x(EIN_SCHWELLE):.1f}" y1="{Y_AUS}" x2="{x(21.3):.1f}" y2="{Y_AUS}" '
                 f'stroke="{ROT}" stroke-width="3"/>')
    # Richtungspfeile
    teile.append(pfeil(x(19.75), Y_EIN, x(20.05), Y_EIN, ROT))
    teile.append(pfeil(x(20.25), Y_AUS, x(19.95), Y_AUS, ROT))
    teile.append(pfeil(x(AUS_SCHWELLE), Y_EIN, x(AUS_SCHWELLE), Y_AUS - 4, ROT))
    teile.append(pfeil(x(EIN_SCHWELLE), Y_AUS, x(EIN_SCHWELLE), Y_EIN + 4, ROT))
    # Beschriftungen
    mitte = (Y_EIN + Y_AUS) / 2
    teile.append(f'<text class="klein" x="{x(AUS_SCHWELLE) + 10:.1f}" y="{mitte - 4:.1f}">ausschalten</text>')
    teile.append(f'<text class="klein" x="{x(AUS_SCHWELLE) + 10:.1f}" y="{mitte + 14:.1f}">'
                 f'über {zahl(AUS_SCHWELLE)} °C</text>')
    teile.append(f'<text class="klein" x="{x(EIN_SCHWELLE) - 10:.1f}" y="{mitte - 4:.1f}" '
                 'text-anchor="end">einschalten</text>')
    teile.append(f'<text class="klein" x="{x(EIN_SCHWELLE) - 10:.1f}" y="{mitte + 14:.1f}" '
                 f'text-anchor="end">unter {zahl(EIN_SCHWELLE)} °C</text>')
    teile.append(f'<text class="klein" x="{x(20.0):.1f}" y="{Y_EIN - 12}" text-anchor="middle">'
                 'Temperatur steigt</text>')
    teile.append(f'<text class="klein" x="{x(20.0):.1f}" y="{Y_AUS + 24}" text-anchor="middle">'
                 'Temperatur fällt</text>')
    teile.append('</svg>')
    ziel = Path(__file__).resolve().parents[2] / "assets" / "images" / "hysterese_kennlinie.svg"
    ziel.write_text("\n".join(teile) + "\n", encoding="utf-8")
    print(ziel)


if __name__ == "__main__":
    main()
