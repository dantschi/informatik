# Labor 2: Der freie Fall

Dieses Paket gehört zu Labor 2 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 2: Der freie Fall“
auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten ein.
Voraussetzungen sind Termin 2 („Daten & Operatoren“) und die Installation aus
Labor 1.

## Inhalt

```text
lab_02_freier_fall/
  README.md                     diese Anleitung
  starter/mars_lander.h         Schnittstelle (wie in Labor 1)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/student_control.c     Ihre Steuerung – Teile A bis C
  starter/fallrechner.c         eigenständiges Programm – Teil D
  tests/pruefe_labor02.c        Selbsttest – nicht verändern
```

Engine und Schnittstelle sind dieselben wie in Labor 1. Verwenden Sie die neue
`student_control.c` aus diesem Paket: Sie setzt den Schub auf 0 und enthält
die TODOs in der Reihenfolge, die das Laborblatt voraussetzt. Die Funktionen
`student_init()` und `student_finish()` am Dateiende bleiben leer, dürfen
aber nicht gelöscht werden.

Ihre `student_control.c` aus diesem Labor entwickeln Sie ab Labor 3 Labor für
Labor weiter. Die Pakete der Labore 3 bis 8 enthalten zusätzlich den
Pflichtstand des vorherigen Labors (Aufholstand), falls Ihr eigener Stand
unvollständig ist.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`.

```bash
cd lab_02_freier_fall/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
./lander --ohne-animation
```

In diesem Labor geben Sie in jedem Simulationsschritt (alle 0,1 s) eine Zeile
aus. Mit `--ohne-animation` erscheinen diese Zeilen als fortlaufendes
Protokoll, gefolgt vom Endergebnis. Mit `> telemetrie.txt` am Ende des
Startbefehls schreiben Sie das Protokoll in eine Datei, die Sie in VS Code
öffnen können; verwenden Sie dabei immer `--ohne-animation`, sonst wartet das
Programm auf ENTER, ohne dass Sie die Aufforderung sehen. Ohne die Option
läuft nach ENTER die Animation; Ihre Telemetrie erscheint dann unter der
Statuszeile, wenn das Terminal mindestens 30 Zeilen hoch ist.

Der Fallrechner aus Teil D ist ein eigenes Programm:

```bash
gcc -std=c17 -Wall -Wextra fallrechner.c -o fallrechner -lm
./fallrechner
```

## Selbsttest

Aus dem Ordner `starter`:

```bash
gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor02.c -o pruefe -lm
./pruefe
```

Im Ausgangszustand meldet der Test absichtlich drei offene Punkte und endet
mit Rückgabewert 1:

```json
{"tests": 4, "failures": ["test_telemetrie", "test_fallrechner", "test_fallrechner_eingabefehler"], "errors": []}
```

| Test | prüft |
|---|---|
| `test_kein_schub` | Schub und Winkel bleiben 0 (freier Fall) |
| `test_telemetrie` | genau eine Zeile je Aufruf; für `y = 1234.57` und `vs = -12.34` erscheinen `3.3 s`, `1234.6 m`, `1134.6 m` und `-12.3 m/s`, ohne falsches Vorzeichen bei Zeit oder Abstand |
| `test_fallrechner` | Eingabe `2600` ergibt `37.4 s` und `138.9 m/s`, Rückgabewert 0 |
| `test_fallrechner_eingabefehler` | Eingabe `abc` endet mit Rückgabewert 1 |

Nach den Teilen A, B und D lautet die Ausgabe:

```json
{"tests": 4, "failures": [], "errors": []}
```

Der Test bindet Ihre beiden Dateien direkt ein und leitet `printf` in einen
Puffer um. Verwenden Sie für Ihre Ausgaben deshalb `printf` und lassen Sie die
Funktionsköpfe (`student_control_logic`, `student_init`, `student_finish`,
`int main(void)`) unverändert. Er legt
kurzzeitig die Datei `pruefe_eingabe.txt` an. Der Selbsttest prüft nur diese
vier Punkte; er ersetzt nicht Ihre Beobachtungen und Erklärungen im Labor. Das
Paket enthält keine Musterlösung.
