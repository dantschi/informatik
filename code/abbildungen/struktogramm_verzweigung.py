"""Erzeugt zwei Struktogramme (Nassi-Shneiderman, DIN 66261) für Termin 3.

Aufruf aus dem Repository-Stamm:
    python3 code/abbildungen/struktogramm_verzweigung.py
    node code/abbildungen/svg_zu_png.js assets/images/struktogramm_verzweigung.svg

Links die einfache Verzweigung des Fallschirm-Reglers aus Labor 1, rechts die
Mehrfachauswahl der Flugphase als geschachtelte Verzweigung (else-if-Kette).
Zusätzlich entsteht struktogramm_ladezustand.svg für die Musterlösung von
Übungsblatt 3, Aufgabe 5 d); auch diese Datei mit svg_zu_png.js umwandeln.
"""

from pathlib import Path

GRAU = "#656D76"
TEXT = "#1D1D1F"
ROT = "#E2001A"
HOEHE_KOPF = 80   # Höhe eines Verzweigungskopfs
HOEHE_BLOCK = 46  # Höhe eines Anweisungsblocks


def rechteck(x, y, b, h, rot=False):
    farbe = ROT if rot else GRAU
    return (f'<rect x="{x}" y="{y}" width="{b}" height="{h}" fill="#FFFFFF" '
            f'stroke="{farbe}" stroke-width="2"/>')


def text(x, y, inhalt, anker="middle", klasse=""):
    k = f' class="{klasse}"' if klasse else ""
    return f'<text x="{x}" y="{y}" text-anchor="{anker}"{k}>{inhalt}</text>'


def verzweigung(x, y, b, bedingung, ja_breite=None):
    """Kopf einer zweiseitigen Verzweigung: Rechteck mit zwei Diagonalen zum
    Trennpunkt zwischen Ja- und Nein-Zweig (Standard: Mitte)."""
    t = x + (b / 2 if ja_breite is None else ja_breite)
    return [
        rechteck(x, y, b, HOEHE_KOPF, rot=True),
        f'<line x1="{x}" y1="{y}" x2="{t}" y2="{y + HOEHE_KOPF}" stroke="{GRAU}" stroke-width="1.5"/>',
        f'<line x1="{x + b}" y1="{y}" x2="{t}" y2="{y + HOEHE_KOPF}" stroke="{GRAU}" stroke-width="1.5"/>',
        text(x + b / 2, y + 26, bedingung),
        text(x + 10, y + HOEHE_KOPF - 10, "ja", "start", "klein"),
        text(x + b - 10, y + HOEHE_KOPF - 10, "nein", "end", "klein"),
    ]


def block(x, y, b, h, inhalt):
    return [rechteck(x, y, b, h), text(x + b / 2, y + h / 2 + 6, inhalt)]


def main():
    breite, hoehe = 760, 262
    teile = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{breite}" height="{hoehe}" '
        f'viewBox="0 0 {breite} {hoehe}" font-family="Inter, Helvetica, Arial, sans-serif">',
        '<style>text { fill: #1D1D1F; font-size: 17px; } .klein { font-size: 14px; } '
        '.titel { font-size: 15px; fill: #656D76; }</style>',
        f'<rect width="{breite}" height="{hoehe}" fill="#FFFFFF"/>',
    ]
    # links: Fallschirm
    x, y, b = 20, 40, 270
    teile.append(text(x, 24, "Fallschirm (Labor 1)", "start", "titel"))
    teile += verzweigung(x, y, b, "vs &lt; −20,0 ?")
    teile += block(x, y + HOEHE_KOPF, b / 2, HOEHE_BLOCK, "Schub = 5")
    teile += block(x + b / 2, y + HOEHE_KOPF, b / 2, HOEHE_BLOCK, "Schub = 0")
    teile += block(x, y + HOEHE_KOPF + HOEHE_BLOCK, b, HOEHE_BLOCK, "Winkel = 0")
    # rechts: Flugphase als else-if-Kette; Ja-Zweig 150 px, geschachtelte Verzweigung 290 px
    x, b, ja = 315, 440, 150
    teile.append(text(x, 24, "Mehrfachauswahl (Flugphase)", "start", "titel"))
    teile += verzweigung(x, y, b, "abstand &gt; 1000 ?", ja_breite=ja)
    teile += block(x, y + HOEHE_KOPF, ja, HOEHE_KOPF + HOEHE_BLOCK, "phase = 1")
    xr, br = x + ja, b - ja
    teile += verzweigung(xr, y + HOEHE_KOPF, br, "abstand &gt; 200 ?")
    teile += block(xr, y + 2 * HOEHE_KOPF, br / 2, HOEHE_BLOCK, "phase = 2")
    teile += block(xr + br / 2, y + 2 * HOEHE_KOPF, br / 2, HOEHE_BLOCK, "phase = 3")
    teile.append('</svg>')
    ziel = Path(__file__).resolve().parents[2] / "assets" / "images" / "struktogramm_verzweigung.svg"
    ziel.write_text("\n".join(teile) + "\n", encoding="utf-8")
    print(ziel)
    ladezustand()


def ladezustand():
    """Musterlösung Übungsblatt 3, Aufgabe 5 d): Bewertungskette als Struktogramm."""
    breite, hoehe = 640, 372
    teile = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{breite}" height="{hoehe}" '
        f'viewBox="0 0 {breite} {hoehe}" font-family="Inter, Helvetica, Arial, sans-serif">',
        '<style>text { fill: #1D1D1F; font-size: 17px; } .klein { font-size: 14px; }</style>',
        f'<rect width="{breite}" height="{hoehe}" fill="#FFFFFF"/>',
    ]
    x, y, b = 20, 20, 600
    teile += block(x, y, b, HOEHE_BLOCK, "Ausgabe „Ladezustand prozent %: “")
    y += HOEHE_BLOCK
    ja = 150
    rest_h = 3 * HOEHE_KOPF + HOEHE_BLOCK
    for bedingung, ausgabe in (("prozent &gt;= 80 ?", "Ausgabe voll"),
                               ("prozent &gt;= 30 ?", "Ausgabe ok"),
                               ("prozent &gt;= 10 ?", "Ausgabe niedrig")):
        letzte = bedingung.startswith("prozent &gt;= 10")
        teile += verzweigung(x, y, b, bedingung, ja_breite=(b / 2 if letzte else ja))
        if letzte:
            teile += block(x, y + HOEHE_KOPF, b / 2, HOEHE_BLOCK, ausgabe)
            teile += block(x + b / 2, y + HOEHE_KOPF, b / 2, HOEHE_BLOCK, "Ausgabe kritisch")
        else:
            rest_h -= HOEHE_KOPF
            teile += block(x, y + HOEHE_KOPF, ja, rest_h, ausgabe)
            x, b, y = x + ja, b - ja, y + HOEHE_KOPF
    teile.append('</svg>')
    ziel = Path(__file__).resolve().parents[2] / "assets" / "images" / "struktogramm_ladezustand.svg"
    ziel.write_text("\n".join(teile) + "\n", encoding="utf-8")
    print(ziel)


if __name__ == "__main__":
    main()
