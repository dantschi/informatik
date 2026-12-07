# Labor 4: Treibstoff-Vorhersage

Dieses Paket gehört zu Labor 4 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 4:
Treibstoff-Vorhersage“ auf der Kurswebsite. Planen Sie für den Labortermin
90 Minuten ein. Voraussetzungen sind Termin 4 (Schleifen) und Ihr Stand aus
Labor 3.

## Inhalt

```text
lab_04_treibstoff_vorhersage/
  README.md                     diese Anleitung
  starter/mars_lander.h         Schnittstelle (wie in Labor 1 bis 3)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 3
  tests/pruefe_labor04.c        Selbsttest – nicht verändern
```

Engine und Schnittstelle sind dieselben wie in Labor 1 bis 3.

## Eigene Datei oder Aufholstand

Im Normalfall arbeiten Sie mit Ihrer eigenen `student_control.c` aus Labor 3
weiter: Kopieren Sie sie in den Ordner `starter` dieses Pakets und ersetzen
Sie dabei die mitgelieferte Datei. Die mitgelieferte `student_control.c` ist
der Aufholstand, also der Pflichtstand von Labor 3 (Telemetrie mit gezählter
Flugzeit, Zweipunktregler mit Hysterese, Reserve-Warnung) mit TODOs für
Labor 4 in `student_init()`. Verwenden Sie ihn, wenn Ihr eigener Stand
unvollständig ist; Sie finden ihn bei Bedarf wieder in diesem ZIP-Archiv. Das
Laborblatt beschreibt alle Arbeitsschritte so, dass Sie sie auch ohne
TODO-Markierungen in Ihrer eigenen Datei finden.

Ob Ihr Stand vollständig ist, zeigt der Selbsttest (unten): Vor Beginn der
Arbeit darf er keinen der acht Tests aus Labor 3 melden.

Für den Vergleich in Teil D brauchen Sie außerdem Ihr Programm aus Labor 2
(`lab_02_freier_fall/starter/lander`). Fehlt es, kopieren Sie die
mitgelieferte `student_control.c` aus dem Paket von Labor 3 (Pflichtstand von
Labor 2 mit Schub 0) in den Ordner `lab_02_freier_fall/starter` und übersetzen
Sie dort mit dem Befehl aus Labor 2.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`.

```bash
cd lab_04_treibstoff_vorhersage/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
./lander --ohne-animation > telemetrie.txt
```

Die Engine ruft `student_init()` einmal vor dem Flug auf. Mit
`--ohne-animation` steht die Vorflugprognose deshalb am Anfang der Ausgabe,
im Animationsmodus über der Meldung „Startklar“. Verwenden Sie beim Umleiten
in eine Datei immer `--ohne-animation`, sonst wartet das Programm auf ENTER,
ohne dass Sie die Aufforderung sehen. Andere Startzustände wählen Sie mit
Optionen, etwa:

```bash
./lander --ohne-animation --treibstoff 42
./lander --ohne-animation --start-y 1000 --start-vs -20
```

Alle Optionen zeigt `./lander --hilfe`.

## Selbsttest

Aus dem Ordner `starter`:

```bash
gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor04.c -o pruefe -lm
./pruefe
```

Mit dem Aufholstand oder einem vollständigen eigenen Stand aus Labor 3 meldet
der Test absichtlich fünf offene Punkte und endet mit Rückgabewert 1:

```json
{"tests": 13, "failures": ["test_init_flugzeit", "test_kopfzeile", "test_prognose_10s", "test_brenndauer", "test_freier_fall"], "errors": []}
```

| Test | prüft |
|---|---|
| `test_telemetrie` | Vertrag aus Labor 2: genau eine Zeile je Aufruf, beginnend mit `t = `; für `y = 1234.57` und `vs = -50` erscheinen `1234.6 m`, `1134.6 m` und `-50.0 m/s` |
| `test_flugzeit` | die ersten beiden Aufrufe zeigen `t =   0.0 s` und `t =   0.1 s` (gezählte Flugzeit) |
| `test_einschalten` | Schub 0 wird bei `vs = -30.1` zu 5, bei genau `-30.0` nicht; Winkel 0 |
| `test_ausschalten` | Schub 5 wird bei `vs = -19.9` zu 0, bei genau `-20.0` nicht |
| `test_hysterese` | bei `vs = -25` bleibt Schub 5 bei 5 und Schub 0 bei 0 |
| `test_kein_treibstoff` | bei `fuel = 0` und `vs = -50` wird Schub 5 zu 0 |
| `test_reserve` | bei 99 l enthält die Zeile `RESERVE`, bei 100 l nicht; die Zeile zeigt den neuen Stellwert als `Schub = ...` hinter den Feldern aus Labor 2 |
| `test_landung` | der Flug in Szenario 0 endet mit einer Landung |
| `test_init_flugzeit` | nach `student_init()` beginnt die nächste Telemetriezeile mit `t =   0.0 s`, auch wenn vorher schon geflogen wurde |
| `test_kopfzeile` | die Prognose beginnt mit `Vorflugprognose`; für `y = 1234.57`, `vs = -12.34` und 321 l stehen `1234.6 m`, `-12.3 m/s` und `321 l` in dieser Zeile |
| `test_prognose_10s` | 1500 l: `10 s Vollgas: reicht`; der Grenzfall aus Teil B a) des Laborblatts; 42 l: `10 s Vollgas: reicht nicht, leer nach 8.4 s` |
| `test_brenndauer` | `Brenndauer bei Vollgas: 300.0 s` für 1500 l, `0.6 s` für 3 l, `0.0 s` für 0 l |
| `test_freier_fall` | `Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s` aus 2700 m in Ruhe; `22.0 s` und `81.6 m/s` aus 1000 m in Ruhe; `17.3 s` und `84.2 m/s` aus 1000 m mit `vs = -20` |

Nach den Teilen A bis D lautet die Ausgabe:

```json
{"tests": 13, "failures": [], "errors": []}
```

Der Test bindet die Engine und Ihre `student_control.c` direkt ein und leitet
`printf` in Ihrer Datei in einen Puffer um. Verwenden Sie für Ihre Ausgaben
deshalb `printf`, lassen Sie die Funktionsköpfe (`student_control_logic`,
`student_init`, `student_finish`) unverändert und geben Sie im Befehl keine
weiteren Dateien an. Weil die Engine mit eingebunden ist, dürfen Namen, die
Sie außerhalb von Funktionen vergeben (wie `flugzeit`), nicht mit Namen der
Engine übereinstimmen; meldet nur der Selbsttest einen Fehler wie
`conflicting types for ...` oder `redefinition of ...`, wählen Sie einen
anderen Namen.

Der Test ruft `student_init()` mehrmals mit verschiedenen Startzuständen auf.
Endet eine Schleife in Ihrer Prognose nicht, hängt er, ohne eine JSON-Zeile
auszugeben; brechen Sie ihn dann mit Strg+C ab und prüfen Sie die
Schleifenbedingung.

Der Selbsttest prüft nur diese 13 Punkte; er ersetzt nicht Ihre
Beobachtungen und Erklärungen im Labor. Das Paket enthält keine Musterlösung.
