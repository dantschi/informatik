# Mars Lander Engine 2.0 (für Lehrende)

Kanonische Quelle des Simulators für alle Labore von Informatik I
(T4EIT1002). Die Pakete unter `code/labs/*/starter/` enthalten unveränderte
Kopien von `mars_lander_engine.c` und `mars_lander.h`; der Test
`tests/test_mars_lander_engine.py` prüft, dass alle Kopien identisch sind.
Dieser Ordner ist kein Laborpaket und wird nicht als ZIP ausgeliefert.

Die Engine bleibt ab Labor 1 bis zum Testat unverändert. Änderungen nur vor
Semesterbeginn: hier ändern, in alle Pakete kopieren, Laborblätter und
Selbsttests prüfen.

```bash
for d in ../labs/*/starter; do cp mars_lander_engine.c mars_lander.h "$d"/; done
```

## Schnittstelle (`mars_lander.h`)

| Element | Zweck | genutzt ab |
|---|---|---|
| `student_init(x, y, hs, vs, fuel)` | einmal vor dem ersten Schritt mit dem Startzustand | Labor 1 (Zusatz), Labor 4 |
| `student_control_logic(x, y, hs, vs, fuel, &power, &angle)` | in jedem Schritt (0,1 s Simulationszeit); `*out_power` und `*out_angle` enthalten beim Aufruf die zuletzt gültigen Stellwerte | Labor 1 |
| `student_finish(ergebnis)` | einmal nach dem Flug, `ergebnis` ist eine der Konstanten `ERGEBNIS_GELANDET`, `ERGEBNIS_ABSTURZ`, `ERGEBNIS_SIGNAL_VERLOREN`, `ERGEBNIS_TREIBSTOFF_LEER` | Labor 8 |
| `terrain[]`, `terrain_points` | Geländepunkte des Szenarios, stehen vor `student_init()` fest | Labor 6 |
| `wind_messen()` | aktuelle Windgeschwindigkeit in m/s, positiv nach rechts; ohne Wind 0 | Labor 11 |
| `SCHRITTWEITE`, `SCHWERKRAFT_MARS`, `LANDUNG_MAX_VS`, `LANDUNG_MAX_HS`, `LANDEZONE_MIN_BREITE`, `GELAENDE_MAX` | gemeinsame Konstanten | Labor 3 |

Die Funktionsnamen und Parameter von v1.2 sind unverändert; die Statuszeile,
die Ergebnistexte und die Physikzeilen in `run_simulation()` sind wörtlich
erhalten, weil Laborblatt 2 und die Folien sie zitieren.

## Modell

- Massepunkt; Schubstufe p (0–5) beschleunigt mit p m/s² entlang der
  Längsachse und verbraucht p Liter pro Sekunde. Neigung −90° bis +90°,
  positiv nach links. Schub und Neigung wirken sofort.
- Semi-implizites Euler-Verfahren mit 0,1 s: erst Geschwindigkeit, dann
  Position. Bodenkontakt am Ende eines Schritts.
- Gelände: Die Physik rechnet mit einer engineeigenen Kopie der
  Geländepunkte; `terrain[]` ist nur die veröffentlichte Kopie für die
  Steuerung. Schreibt eine Steuerung versehentlich in `terrain[]`, ändert das
  weder Bodenhöhe noch Landezonen.
- Gelandet: Aufsetzen auf einem ebenen Abschnitt von mindestens 500 m Breite
  mit |vs| < 40 m/s und |hs| < 20 m/s. Signalverlust außerhalb von
  0 ≤ x ≤ 7000 m oder oberhalb von 3000 m. Bei leerem Tank endet der Flug
  sofort mit „Treibstoff leer“, wie in v1.1 (entschieden am 04.12.2026).
- Wind (nur mit `--wind` oder Szenario 5): zusätzliche Beschleunigung
  0,05 s⁻¹ · w in x-Richtung mit w = w0 · (1 + 0,25 · sin(2π t / 7 s)) plus
  einer Störung von höchstens ±1 m/s je Schritt aus einem linearen
  Kongruenzgenerator mit festem Startwert. Vereinfachung: Die Kraft hängt nicht
  von der Geschwindigkeit der Sonde ab. Ohne Wind ist die Rechnung identisch
  mit v1.2.

## Optionen

```text
--ohne-animation     ohne Grafik: nur Ausgaben der Steuerung und Endergebnis
--szenario N         Startzustand und Gelände von Szenario N (0 bis 5, Standard 0)
--start-x X          Startposition x in m (0 bis 7000)
--start-y Y          Starthöhe in m (0 bis 3000)
--start-hs HS        Start-Horizontalgeschwindigkeit in m/s (-200 bis 200)
--start-vs VS        Start-Vertikalgeschwindigkeit in m/s (-200 bis 200)
--treibstoff L       Starttreibstoff in ganzen Litern (0 bis 9999)
--schwerkraft G      Fallbeschleunigung in m/s^2 (0.1 bis 30)
--wind W             mittlere Windgeschwindigkeit w0 in m/s (-30 bis 30)
--ergebnis-json      zusätzlich das Ergebnis als JSON-Zeile (letzte Zeile mit --ohne-animation)
--hilfe              Übersicht
```

Die übrigen Optionen überschreiben die Werte des gewählten Szenarios,
unabhängig von der Reihenfolge. Ungültige Optionen oder Werte und ein
Startpunkt auf oder unter dem Gelände beenden das Programm mit einer Meldung
auf `stderr` und Rückgabewert 2; sonst ist der Rückgabewert 0, auch bei einem
Absturz. Im Animationsmodus wartet die Engine nach `student_init()` und am
Ende auf ENTER; für automatische Läufe deshalb immer `--ohne-animation`
angeben. Die untere Grenze der Schwerkraft schließt eine Endlosschleife aus:
Mit g > 0 endet jeder Flug, weil Schub Treibstoff verbraucht.

`--schwerkraft` ist für Experimente gedacht (Labor 1, Zusatz). Die Steuerung
kann die eingestellte Schwerkraft nicht abfragen; Testprotokoll und Testat
verwenden deshalb die Marsschwerkraft (entschieden am 04.12.2026).

Beispiel für das Testat mit einem nicht veröffentlichten Startzustand:

```bash
./lander --ohne-animation --ergebnis-json --szenario 4 --start-x 6000 --treibstoff 800
```

Mit dem Referenzregler `regler_ausbau.c` lautet die letzte Zeile der Ausgabe
für `--szenario 4` ohne weitere Optionen:

```json
{"ergebnis": "gelandet", "code": 0, "szenario": 4, "zeit": 74.2, "x": 2577.32, "y": 300.00, "hs": -0.12, "vs": -26.18, "treibstoff": 1243}
```

Der Wert von `code` entspricht den Konstanten `ERGEBNIS_...`.

## Szenarien

| Nr. | Startzustand | Gelände | Zweck |
|---:|---|---|---|
| 0 | x = 3000 m, y = 2700 m, 1500 l, in Ruhe | Standard, Landezone 2500–3500 m in 100 m Höhe | Labor 1–8 |
| 1 | wie 0, 300 l | Standard | sparsamer Regler, Bremsweg |
| 2 | x = 1500 m, in Ruhe | Standard | Horizontalflug nach rechts |
| 3 | x = 5500 m, hs = −30 m/s | Standard | Horizontalflug mit Abbremsen |
| 4 | wie 0 | ebene Abschnitte 800–1100 m (zu schmal), 2200–2800 m (300 m hoch), 4300–5500 m (200 m hoch) | Zonenwahl |
| 5 | wie 2, w0 = −6 m/s | Standard | Windausgleich |

## Referenzregler (`referenz/`)

Nur zur Kalibrierung der Szenarien; nicht die Musterlösungen der Labore.

| Datei | Ausbaustand | landet in |
|---|---|---|
| `regler_hysterese.c` | Zweipunktregler −38/−30 m/s mit vorbelegtem Stellwert (Labor 3) | 0, 1 (35 l Rest) |
| `regler_bremsweg.c` | freier Fall bis zum Bremsweg, dann Regelung (Labor 5) | 0, 1 (123 l Rest) |
| `regler_ausbau.c` | Zonenwahl, Horizontalflug, Bremsprofil, Windvorsteuerung (Labor 10/11) | 0–5 |

Übersetzen und Lauf eines Szenarios, aus diesem Ordner:

```bash
gcc -std=c17 -Wall -Wextra -I. mars_lander_engine.c referenz/regler_ausbau.c -o lander -lm
./lander --ohne-animation --szenario 5
```

Geprüft unter Linux mit GCC 13.3 (auch mit `-fsanitize=address,undefined`)
und Clang 18, jeweils mit `-std=c17 -Wall -Wextra -Werror -pedantic` bei
`-O0` bis `-O3`; MinGW-GCC 13 übersetzt (ebenfalls `-O0` bis `-O3`). Unter Windows
(w64devkit, Terminal in VS Code) hat der Lehrende den Startcode von Labor 1 am
04.12.2026 ausgeführt, einschließlich Startmeldung mit ENTER und Selbsttest; die
Animation läuft bei ausreichend großem Terminal stabil. macOS ist nicht geprüft. Die Ergebnisse sind auf derselben Plattform reproduzierbar;
zwischen Plattformen können sich `sin` und `cos` in der letzten Stelle
unterscheiden.

## Versionen

- **v1.1** (Vorjahr): Engine der Laboranweisungen des Vorjahres.
- **v1.2** (erster Entwurf der Labore 1 und 2, nie an Studierende
  ausgegeben): Korrekturen von v1.1 (Anzahl der Geländepunkte, Bodenkontakt an
  der Geländehöhe, Verbrauch p l/s, `nanosleep`, ANSI-Ausgabe unter Windows,
  `--ohne-animation`, Schub begrenzt durch Resttreibstoff).
- **v2.0**: `student_init()` und `student_finish()`, vorbelegte Stellwerte,
  Konstanten im Header, Szenarien 0–5 und Optionen, Seitenwind mit
  `wind_messen()`, `--ergebnis-json`, Landezonenregel „ebener Abschnitt ab
  500 m“ statt fester Grenzen, Start über der Mitte der Landezone
  (x = 3000 m statt 2500 m), private Geländekopie für die Physik, Geländeende
  bei x = 7000 m statt 6999 m, ENTER vor dem Start im Animationsmodus.
  Physikzeilen, Statuszeile ohne Wind und Ergebnistexte sind wörtlich wie in
  v1.2; Szenario 0 liefert dieselben Zahlenwerte.
