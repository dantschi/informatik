# Labor 9: Zustandsautomat, Projektstart

Dieses Paket gehört zu Labor 9 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 9: Zustandsautomat,
Projektstart“ auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten
ein. Voraussetzungen sind Termin 8 (Aufzählungstypen, `switch`,
Zustandsautomaten, Arrays von Strukturen), Termin 9 (lineare Suche,
Minimum unter einer Bedingung) und Ihr eigener Stand aus Labor 8.

Mit diesem Labor beginnt die bewertete Projektarbeit (Entwurf). Ab hier
arbeiten Sie einzeln an Ihrer eigenen Steuerung.

## Inhalt

```text
lab_09_automat/
  README.md                     diese Anleitung
  starter/ampel.c               Teil A: eigenständiges Programm mit TODO
  starter/mars_lander.h         Schnittstelle der Engine (wie in Labor 1 bis 8)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/lander_physik.h       Schnittstelle des Moduls, wie in Labor 7 und 8
  starter/student_control.c     PLATZHALTER – durch Ihre eigene Datei ersetzen
  starter/lander_physik.c       PLATZHALTER – durch Ihre eigene Datei ersetzen
  starter/steuerung_labor9.txt  neu: zwei Deklarationen für Ihre steuerung.h
                                und die Funktion phase_name für Ihre
                                student_control.c
```

Teil A ist ein eigenständiges kleines Programm ohne Mars Lander: `ampel.c`
ist eine Fußgängerampel als Zustandsautomat. Das Gerüst übersetzt und
läuft; solange TODO A1 offen ist, bleibt die Ampel bei jedem Ereignis bei
`Autos gruen`.

## Kein Aufholstand: Ihre eigenen Dateien

Ab Labor 9 enthält das Paket keinen Aufholstand mehr. Sie arbeiten mit
Ihren eigenen Dateien aus Labor 8 weiter: Kopieren Sie `student_control.c`,
`steuerung.h`, `lander_physik.c` und `lander_physik.h` aus dem Ordner
`starter` von Labor 8 in den Ordner `starter` dieses Pakets und ersetzen Sie
dabei die mitgelieferten Dateien:

```bash
cd lab_09_automat/starter
cp ../../lab_08_blackbox/starter/student_control.c .
cp ../../lab_08_blackbox/starter/steuerung.h .
cp ../../lab_08_blackbox/starter/lander_physik.c .
cp ../../lab_08_blackbox/starter/lander_physik.h .
```

`student_control.c` und `lander_physik.c` in diesem Paket sind nur
Platzhalter, damit sich das Paket auch ohne Ihre Dateien übersetzen lässt;
sie enthalten keine Lösung. Vergessen Sie eine der beiden Dateien, meldet
sich das Programm mit `Platzhalter: …` bzw. der Linker mit
`undefined reference to …`. `steuerung.h` liegt nicht im Paket; es ist
Ihre Datei aus Labor 8. Die beiden neuen Deklarationen dieses Labors und
die fertige Funktion `phase_name` stehen in `steuerung_labor9.txt`; das
Laborblatt sagt, wann Sie sie einfügen.

Ob Ihr Stand aus Labor 8 vollständig ist, zeigt seine Ausgabe. Unter macOS
und Linux:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation > vorher_sz0.txt 2> blackbox_sz0.csv
./lander --ohne-animation --szenario 1 > vorher_sz1.txt 2> blackbox_sz1.csv
./lander --ohne-animation --szenario 4 > vorher_sz4.txt 2> blackbox_sz4.csv
```

Unter Windows lassen Sie die Umleitungen von der Eingabeaufforderung `cmd`
ausführen, wie in Labor 8, Teil C, etwa
`cmd /c ".\lander.exe --ohne-animation > vorher_sz0.txt 2> blackbox_sz0.csv"`.
Ein vollständiger Stand aus Labor 8 übersetzt ohne Meldung; `vorher_sz0.txt`
beginnt mit

```text
Vorflugprognose: H = 2700.0 m | V = 0.0 m/s | Treibstoff = 1500 l
  10 s Vollgas: reicht
  Brenndauer bei Vollgas: 300.0 s
  Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s
Gelaendeanalyse: 9 Punkte, ebene Abschnitte: 1
  2500 ... 3500 m in  100 m Hoehe, 1000 m breit
Landezone 2500-3500 m, Hoehe 100 m
t =   0.0 s | H =  2700.0 m | Abstand =  2600.0 m | V =     0.0 m/s | Schub = 0
```

und endet mit

```text
>>> ERFOLG! Der Adler ist gelandet! <<<
Endzustand nach 64.7 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -26.1 | Fuel: 1286
```

`vorher_sz1.txt` endet ebenso, aber mit `Fuel: 86`. `vorher_sz4.txt` endet
mit `Grund: Landezone verfehlt.` und
`Endzustand nach 58.4 s: x = 3000 m | H: 533 m | H-Speed: 0.0 | V-Speed: -25.7 | Fuel: 1309`.
`blackbox_sz0.csv` hat 501 Zeilen; die erste Datenzeile lautet
`-49.9,3000.0,2296.3,2196.3,0.0,-54.6,1500,0`, die letzte
`0.0,3000.0,100.2,0.2,0.0,-26.2,1286,5`. Ausgaben aus Zusatzaufgaben
früherer Labore entfernen oder kommentieren Sie vor dem Vergleich aus.

Weicht danach etwas ab, ergänzen Sie Ihren Stand mit dem Laborblatt und der
Musterlösung von Labor 8 (Kurswebsite, Labortabelle, Link „Lösung“ bei
Labor 8) oder sprechen Sie zu Beginn des Labors die Laborbetreuung an.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme mit
`.\programm.exe`, etwa `.\ampel.exe` oder `.\lander.exe`.

Teil A liest Ereignisse als Zeichen von der Tastatur. Eine feste Folge von
Ereignissen übergeben Sie mit `echo` (in der Bash wie in PowerShell):

```bash
gcc -std=c17 -Wall -Wextra ampel.c -o ampel
echo "t z z z" | ./ampel
```

Starten Sie `./ampel` ohne `echo`, tippen Sie die Ereignisse, drücken Sie
ENTER und beenden Sie die Eingabe mit Strg+D (macOS, Linux) bzw. mit Strg+Z
und ENTER (Windows).

Mars Lander (Teile B und C), derselbe Befehl wie in Labor 5 bis 8:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation > phase_sz0.txt 2> blackbox_sz0.csv
```

Leiten Sie die Ausgabe wie hier in Dateien um und öffnen Sie diese in
VS Code; sonst verdrängen die 501 Zeilen der Blackbox den Anfang der
Ausgabe aus dem Terminal. Unter Windows lassen Sie auch diesen Aufruf von
`cmd /c "…"` ausführen.

Verwenden Sie beim Umleiten immer `--ohne-animation`, sonst wartet das
Programm auf ENTER, ohne dass Sie die Aufforderung sehen. Alle Optionen zeigt
`./lander --hilfe`.

## Ergebnisse kontrollieren

Das Paket enthält kein Prüfprogramm. Sie kontrollieren Ihre Ergebnisse an den
erwarteten Ausgaben im Laborblatt, an Ihrer Handrechnung und an der
Telemetrie:

- Teil A: Die erwarteten Ausgaben von `ampel` für `t z z z` und
  `z t z z z` stehen im Laborblatt.
- Teil B: Regressionstest der Geländeanalyse (`diff`, unter Windows
  `fc.exe`) und eine vorübergehende Kontrollausgabe der Suche.
- Teil C: Regressionstest vor dem neuen Telemetriefeld, danach die ersten
  und letzten Zeilen der Telemetrie laut Laborblatt.

Das Paket enthält keine Musterlösung.
