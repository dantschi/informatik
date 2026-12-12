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
  starter/fallrechner.c         eigenständiges Programm – Teil A
  starter/mars_lander.h         Schnittstelle (wie in Labor 1)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/student_control.c     Ihre Steuerung – Teile B bis D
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

Die Befehle verwenden die Schreibweise für macOS und Linux; unter Windows
starten Sie Programme in PowerShell mit `.\programm.exe`.

## Teil A: Fallrechner

Der Fallrechner ist ein eigenes Programm mit eigener Funktion `main`. Er liest
eine Fallhöhe in Metern ein und berechnet Fallzeit und Aufprallgeschwindigkeit
im freien Fall auf dem Mars.

```bash
cd lab_02_freier_fall/starter
gcc -std=c17 -Wall -Wextra fallrechner.c -o fallrechner -lm
./fallrechner
```

Im Ausgangszustand gibt das Programm nur die Eingabeaufforderung aus. Nach
den TODOs A1 bis A3 erwartete Ausgaben (nach `Fallhoehe in m: `):

| Eingabe | Ausgabe | Rückgabewert |
|---|---|---|
| `2600` | `Fallzeit: 37.4 s, Aufprall mit 138.9 m/s` | 0 |
| `100` | `Fallzeit: 7.3 s, Aufprall mit 27.2 m/s` | 0 |
| `0` | `Fallzeit: 0.0 s, Aufprall mit 0.0 m/s` | 0 |
| `abc` | `Ungueltige Eingabe` | 1 |

Den Rückgabewert zeigt unter Linux und macOS `echo $?` an, in PowerShell
`$LASTEXITCODE`.

## Teile B bis D: Telemetrie im Mars Lander

```bash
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

Nach Teil C beginnt das Protokoll mit diesen Zeilen; die Zeile für
t = 10.0 s ist die 101. Zeile:

```text
t =   0.0 s | H =  2700.0 m | Abstand =  2600.0 m | V =     0.0 m/s
t =   0.1 s | H =  2700.0 m | Abstand =  2600.0 m | V =    -0.4 m/s
t =   0.2 s | H =  2699.9 m | Abstand =  2599.9 m | V =    -0.7 m/s
t =  10.0 s | H =  2512.6 m | Abstand =  2412.6 m | V =   -37.1 m/s
```

Das Format dieser Zeile bleibt in allen folgenden Laboren am Anfang der
Telemetriezeile erhalten. Stimmen Ihre Zeilen überein, ist Ihr Stand
vollständig für Labor 3. Das Paket enthält keine Musterlösung.
