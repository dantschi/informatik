# Labor 3: Der Fallschirm

Dieses Paket gehört zu Labor 3 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 3: Der Fallschirm“
auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten ein.
Voraussetzungen sind Termin 3 („Logik & Kontrollstrukturen“) und Ihr Stand
aus Labor 2.

## Inhalt

```text
lab_03_fallschirm/
  README.md                     diese Anleitung
  starter/mars_lander.h         Schnittstelle (wie in Labor 1 und 2)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 2
  tests/pruefe_labor03.c        Selbsttest – nicht verändern
```

Engine und Schnittstelle sind dieselben wie in Labor 1 und 2.

## Eigene Datei oder Aufholstand

Im Normalfall arbeiten Sie mit Ihrer eigenen `student_control.c` aus Labor 2
weiter: Kopieren Sie sie in den Ordner `starter` dieses Pakets und ersetzen
Sie dabei die mitgelieferte Datei. Die mitgelieferte `student_control.c` ist
der Aufholstand, also der Pflichtstand von Labor 2 (Telemetrie mit Flugzeit,
Höhe, Abstand und Geschwindigkeit, Schub 0) mit TODOs für Labor 3. Verwenden
Sie ihn, wenn Ihr eigener Stand unvollständig ist; Sie finden ihn bei Bedarf
wieder in diesem ZIP-Archiv. Das Laborblatt beschreibt alle Arbeitsschritte
so, dass Sie sie auch ohne TODO-Markierungen in Ihrer eigenen Datei finden.

Ob Ihr Stand vollständig ist, zeigt der Selbsttest (unten): Er darf vor
Beginn der Arbeit `test_telemetrie` nicht melden.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`.

```bash
cd lab_03_fallschirm/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
./lander --ohne-animation > telemetrie.txt
```

Die Telemetrie steht danach in `telemetrie.txt`, die Sie in VS Code öffnen;
am Ende der Datei folgt das Endergebnis. Verwenden Sie beim Umleiten immer
`--ohne-animation`, sonst wartet das Programm auf ENTER, ohne dass Sie die
Aufforderung sehen. Szenario 1 startet wie Szenario 0, aber mit nur 300 l
Treibstoff:

```bash
./lander --ohne-animation --szenario 1 > telemetrie1.txt
```

## Selbsttest

Aus dem Ordner `starter`:

```bash
gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor03.c -o pruefe -lm
./pruefe
```

Mit dem Aufholstand oder einem vollständigen eigenen Stand aus Labor 2 meldet
der Test absichtlich sechs offene Punkte und endet mit Rückgabewert 1:

```json
{"tests": 8, "failures": ["test_flugzeit", "test_einschalten", "test_ausschalten", "test_hysterese", "test_reserve", "test_landung"], "errors": []}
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

Nach den Teilen A bis D lautet die Ausgabe:

```json
{"tests": 8, "failures": [], "errors": []}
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

Der Selbsttest prüft nur diese acht Punkte; er ersetzt nicht Ihre
Beobachtungen und Erklärungen im Labor. Das Paket enthält keine Musterlösung.
