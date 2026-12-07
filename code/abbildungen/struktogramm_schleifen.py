"""Erzeugt Struktogramme der drei Schleifenformen (DIN 66261) für Termin 4.

Aufruf aus dem Repository-Stamm:
    python3 code/abbildungen/struktogramm_schleifen.py
    node code/abbildungen/svg_zu_png.js assets/images/struktogramm_schleifen.svg

Links kopfgesteuerte Schleife (while, Wiederholung mit vorausgehender Prüfung),
Mitte fußgesteuerte Schleife (do-while, nachfolgende Prüfung), rechts Zählschleife (for). Die Beispiele
stammen aus der Vorlesung: Tank leeren, Ziffern zählen, Countdown.
Zusätzlich entsteht struktogramm_einsen.svg für die Musterlösung von
Übungsblatt 4, Aufgabe 4 b); auch diese Datei mit svg_zu_png.js umwandeln.
"""

from pathlib import Path

GRAU = "#656D76"
ROT = "#E2001A"
BAND = 40      # Höhe der Bedingungszeile
EINZUG = 28    # Breite des linken Balkens
BLOCK = 42     # Höhe eines Anweisungsblocks


def rechteck(x, y, b, h, farbe=GRAU, fuellung="#FFFFFF"):
    return (f'<rect x="{x}" y="{y}" width="{b}" height="{h}" fill="{fuellung}" '
            f'stroke="{farbe}" stroke-width="2"/>')


def text(x, y, inhalt, anker="middle", klasse=""):
    k = f' class="{klasse}"' if klasse else ""
    return f'<text x="{x}" y="{y}" text-anchor="{anker}"{k}>{inhalt}</text>'


def schleife(x, y, b, bedingung, rumpf, vorne=True):
    """Schleife als Rahmen mit linkem Balken; Bedingungszeile oben (vorne)
    oder unten (hinten), Rumpf eingerückt rechts daneben. Der rote Rahmen
    wird zuletzt gezeichnet, damit die Rumpfblöcke ihn nicht überdecken."""
    h = BAND + BLOCK * len(rumpf)
    teile = []
    y_rumpf = y + BAND if vorne else y
    y_band = y if vorne else y + BLOCK * len(rumpf)
    teile.append(text(x + 10, y_band + 26, bedingung, "start"))
    for i, anweisung in enumerate(rumpf):
        yy = y_rumpf + i * BLOCK
        teile.append(rechteck(x + EINZUG, yy, b - EINZUG, BLOCK))
        teile.append(text(x + EINZUG + (b - EINZUG) / 2, yy + BLOCK / 2 + 6, anweisung))
    teile.append(rechteck(x, y, b, h, ROT, "none"))
    return teile


def main():
    breite, hoehe = 780, 172
    teile = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{breite}" height="{hoehe}" '
        f'viewBox="0 0 {breite} {hoehe}" font-family="Inter, Helvetica, Arial, sans-serif">',
        '<style>text { fill: #1D1D1F; font-size: 16px; } .titel { font-size: 14px; fill: #656D76; }</style>',
        f'<rect width="{breite}" height="{hoehe}" fill="#FFFFFF"/>',
    ]
    y, b = 40, 236
    spalten = [
        (20, "kopfgesteuert (while)", "solange fuel ≥ 4",
         ["fuel = fuel − 4", "sekunden = sekunden + 1"], True),
        (272, "fußgesteuert (do-while)", "solange n ≠ 0",
         ["n = n / 10", "ziffern = ziffern + 1"], False),
        (524, "Zählschleife (for)", "für i = 10 abwärts bis 1",
         ["Ausgabe i"], True),
    ]
    for x, titel, bedingung, rumpf, vorne in spalten:
        teile.append(text(x, 24, titel, "start", "titel"))
        teile += schleife(x, y, b, bedingung, rumpf, vorne)
    teile.append('</svg>')
    ziel = Path(__file__).resolve().parents[2] / "assets" / "images" / "struktogramm_schleifen.svg"
    ziel.write_text("\n".join(teile) + "\n", encoding="utf-8")
    print(ziel)
    einsen()


def block(x, y, b, inhalt):
    return [rechteck(x, y, b, BLOCK), text(x + b / 2, y + BLOCK / 2 + 6, inhalt)]


def einsen():
    """Musterlösung Übungsblatt 4, Aufgabe 4 b): Einsen der Dualdarstellung zählen."""
    breite, hoehe = 420, 2 * 20 + 4 * BLOCK + BAND
    teile = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{breite}" height="{hoehe}" '
        f'viewBox="0 0 {breite} {hoehe}" font-family="Inter, Helvetica, Arial, sans-serif">',
        '<style>text { fill: #1D1D1F; font-size: 16px; }</style>',
        f'<rect width="{breite}" height="{hoehe}" fill="#FFFFFF"/>',
    ]
    x, y, b = 20, 20, 380
    teile += block(x, y, b, "einsen = 0")
    y += BLOCK
    teile += schleife(x, y, b, "solange n &gt; 0", ["einsen = einsen + n % 2", "n = n / 2"], True)
    y += BAND + 2 * BLOCK
    teile += block(x, y, b, "Ausgabe einsen")
    teile.append('</svg>')
    ziel = Path(__file__).resolve().parents[2] / "assets" / "images" / "struktogramm_einsen.svg"
    ziel.write_text("\n".join(teile) + "\n", encoding="utf-8")
    print(ziel)


if __name__ == "__main__":
    main()
