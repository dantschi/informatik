# Labor 5: Refactoring – Der Flugcomputer

Dieses Paket gehört zu Labor 5 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 5: Refactoring – Der
Flugcomputer“ auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten
ein. Voraussetzungen sind Termin 5 (Funktionen, Header-Dateien) und Ihr Stand
aus Labor 4.

## Inhalt

```text
lab_05_flugcomputer/
  README.md                     diese Anleitung
  starter/mars_lander.h         Schnittstelle der Engine (wie in Labor 1 bis 4)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/lander_physik.h       Schnittstelle des neuen Moduls – vorgegeben
  starter/lander_physik.c       neues Modul mit drei Platzhaltern (Teil A)
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 4
  tests/pruefe_labor05.c        Selbsttest – nicht verändern
```

Engine und Schnittstelle der Engine sind dieselben wie in Labor 1 bis 4. Neu
ist das Modul `lander_physik`: Der Header `lander_physik.h` deklariert die
Konstante `LANDEZONE_HOEHE` und die Funktionen `gesamtgeschwindigkeit`,
`abstand_ueber_grund` und `bremsweg`, jeweils mit Spezifikation. Ändern Sie
diese drei Deklarationen nicht; der Selbsttest bindet den Header ein. Die
Definitionen schreiben Sie in `lander_physik.c`. Die Funktionen rechnen nur
und geben nichts aus.

## Eigene Datei oder Aufholstand

Im Normalfall arbeiten Sie mit Ihrer eigenen `student_control.c` aus Labor 4
weiter: Kopieren Sie sie in den Ordner `starter` dieses Pakets und ersetzen
Sie dabei die mitgelieferte Datei. Die mitgelieferte `student_control.c` ist
der Aufholstand, also der Pflichtstand von Labor 4 (Telemetrie mit gezählter
Flugzeit, Zweipunktregler mit Hysterese, Reserve-Warnung, Vorflugprognose)
mit TODOs für Labor 5. Verwenden Sie ihn, wenn Ihr eigener Stand
unvollständig ist; Sie finden ihn bei Bedarf wieder in diesem ZIP-Archiv. Das
Laborblatt beschreibt alle Arbeitsschritte so, dass Sie sie auch ohne
TODO-Markierungen in Ihrer eigenen Datei finden.

Ob Ihr Stand vollständig ist, zeigt der Selbsttest (unten): Vor Beginn der
Arbeit darf er keinen der 13 Tests aus Labor 2 bis 4 melden.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`, etwa `.\lander.exe`.

Ab Labor 5 gehört das Modul zum Programm; der Übersetzungsbefehl enthält
deshalb zusätzlich `lander_physik.c`:

```bash
cd lab_05_flugcomputer/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation > telemetrie.txt
```

Getrennt übersetzt und danach gebunden (Teil C des Laborblatts):

```bash
gcc -std=c17 -Wall -Wextra -c mars_lander_engine.c student_control.c lander_physik.c
gcc mars_lander_engine.o student_control.o lander_physik.o -o lander -lm
```

Verwenden Sie beim Umleiten in eine Datei immer `--ohne-animation`, sonst
wartet das Programm auf ENTER, ohne dass Sie die Aufforderung sehen. Andere
Startzustände wählen Sie mit Optionen wie `--szenario 1` oder
`--start-y 1000`; alle Optionen zeigt `./lander --hilfe`.

## Regressionstest

Ein Umbau ohne neue Funktion darf die Ausgabe nicht ändern. Speichern Sie die
Ausgabe vor dem Umbau (Vorbereitung im Laborblatt) und vergleichen Sie sie
danach Byte für Byte:

```bash
./lander --ohne-animation > nachher_sz0.txt
diff vorher_sz0.txt nachher_sz0.txt
```

`diff` gibt bei gleichen Dateien nichts aus. Unter Windows vergleichen Sie in
PowerShell mit `fc.exe vorher_sz0.txt nachher_sz0.txt` (Meldung „Keine
Unterschiede gefunden“); schreiben Sie dort `fc.exe`, nicht `fc`. `diff` ist
in PowerShell eine Abkürzung für einen anderen Befehl (`Compare-Object`), der
nur die beiden Dateinamen ausgibt; verwenden Sie dort nicht `diff`. Erzeugen
Sie beide Dateien im selben Terminal, weil Windows PowerShell 5.1 umgeleitete
Ausgaben als UTF-16 speichert, andere Terminals nicht.

## Selbsttest

Aus dem Ordner `starter`:

```bash
gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor05.c lander_physik.c -o pruefe -lm
./pruefe
```

Mit dem Aufholstand oder einem vollständigen eigenen Stand aus Labor 4 meldet
der Test absichtlich sechs offene Punkte und endet mit Rückgabewert 1:

```json
{"tests": 19, "failures": ["test_gesamtgeschwindigkeit", "test_abstand_ueber_grund", "test_bremsweg", "test_bremsweg_fehlerwert", "test_bremspunkt", "test_landung_szenario_1"], "errors": []}
```

Die ersten 13 Tests sind die Verträge aus Labor 2 bis 4. Weil die Sonde ab
Labor 5 bis zum Bremspunkt frei fällt, rufen die Reglertests aus Labor 3 die
Steuerung 50 m über der Landezone auf (`y = 150`), wo sie bei
jeder geprüften Geschwindigkeit bereits bremst.

| Test | prüft |
|---|---|
| `test_telemetrie` | Vertrag aus Labor 2: genau eine Zeile je Aufruf, beginnend mit `t = `; für `y = 1234.57` und `vs = -50` erscheinen `1234.6 m`, `1134.6 m` und `-50.0 m/s` |
| `test_flugzeit` | die ersten beiden Aufrufe zeigen `t =   0.0 s` und `t =   0.1 s` (gezählte Flugzeit) |
| `test_einschalten` | bei `y = 150`: Schub 0 wird bei `vs = -30.1` zu 5, bei genau `-30.0` nicht; Winkel 0 |
| `test_ausschalten` | bei `y = 150`: Schub 5 wird bei `vs = -19.9` zu 0, bei genau `-20.0` nicht |
| `test_hysterese` | bei `y = 150` und `vs = -25` bleibt Schub 5 bei 5 und Schub 0 bei 0 |
| `test_kein_treibstoff` | bei `y = 150`, `fuel = 0` und `vs = -50` wird Schub 5 zu 0 |
| `test_reserve` | bei `y = 150`: bei 99 l enthält die Zeile `RESERVE`, bei 100 l nicht; die Zeile zeigt den neuen Stellwert als `Schub = ...` hinter den Feldern aus Labor 2 |
| `test_landung` | der Flug in Szenario 0 endet mit einer Landung |
| `test_init_flugzeit` | nach `student_init()` beginnt die nächste Telemetriezeile mit `t =   0.0 s` |
| `test_kopfzeile` | die Prognose beginnt mit `Vorflugprognose` und dem Startzustand |
| `test_prognose_10s` | `10 s Vollgas: reicht` für 1500 l und 50 l, `reicht nicht, leer nach 8.4 s` für 42 l |
| `test_brenndauer` | `Brenndauer bei Vollgas: 300.0 s` für 1500 l, `0.6 s` für 3 l, `0.0 s` für 0 l |
| `test_freier_fall` | `Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s` aus 2700 m in Ruhe sowie zwei Starts aus 1000 m |
| `test_gesamtgeschwindigkeit` | Unit-Test: `(3, -4)` ergibt 5, `(0, -50)` und `(-30, 40)` ergeben 50, `(0, 0)` ergibt 0 |
| `test_abstand_ueber_grund` | Unit-Test: `1234.57` ergibt `1134.57`, `100` ergibt 0, `40` ergibt `-60` |
| `test_bremsweg` | Unit-Test: `(40, 5)`, `(40, 4)` und `(69.4, 5)` gegen die Formel aus `lander_physik.h` mit Toleranz 0,001 m (rechnen Sie die Werte zuerst selbst in Ihrer Testfalltabelle), `(0, 5)` ergibt 0 m |
| `test_bremsweg_fehlerwert` | Unit-Test: Stufen 0 bis 3 liefern bei 40 m/s den Fehlerwert `-1.0` |
| `test_bremspunkt` | kein Schub bei 2600 m Abstand und 50 m/s sowie bei 1550 m Abstand und 60 m/s; Vollgas bei 1450 m Abstand und 60 m/s (Sicherheitsabstand 100 m; akzeptiert werden etwa 55 bis 150 m) |
| `test_landung_szenario_1` | der Flug in Szenario 1 (300 l) endet mit einer Landung |

Nach den Teilen A bis D lautet die Ausgabe:

```json
{"tests": 19, "failures": [], "errors": []}
```

Der Test bindet die Engine und Ihre `student_control.c` direkt ein und leitet
`printf` in Ihrer Datei in einen Puffer um. Ihr Modul `lander_physik.c`
übersetzt GCC dagegen getrennt und bindet es dazu; es muss deshalb im Befehl
stehen. Fehlt es, meldet der Linker `undefined reference to ...`. Geben Sie
keine weiteren Dateien an, lassen Sie die Funktionsköpfe in
`student_control.c` unverändert und schreiben Sie keine Funktionsrümpfe in
`lander_physik.h`. Namen, die Sie in `student_control.c` außerhalb von
Funktionen vergeben (wie `flugzeit`), dürfen nicht mit Namen der Engine
übereinstimmen; meldet nur der Selbsttest `conflicting types for ...` oder
`redefinition of ...`, wählen Sie einen anderen Namen.

Endet eine Schleife in Ihrer Prognose nicht, hängt der Test, ohne eine
JSON-Zeile auszugeben; brechen Sie ihn dann mit Strg+C ab und prüfen Sie die
Schleifenbedingung und `abstand_ueber_grund`.

Der Selbsttest prüft nur diese 19 Punkte; er ersetzt weder den
Regressionstest noch Ihre Beobachtungen und Erklärungen im Labor. Das Paket
enthält keine Musterlösung.
