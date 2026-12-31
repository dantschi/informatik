# Labor 10: Projektwerkstatt 1, Horizontalflug

Dieses Paket gehört zu Labor 10 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 10:
Projektwerkstatt 1, Horizontalflug“ auf der Kurswebsite. Planen Sie für den
Labortermin 90 Minuten ein, dazu etwa 60 bis 75 Minuten Vorbereitung zu Hause.
Voraussetzungen sind Termin 10 (Bitoperatoren und Masken, `uint8_t`,
`#define`, Randwerte) und Ihr eigener Stand aus Labor 9.

Das Labor gehört zur bewerteten Projektarbeit (Entwurf). Sie arbeiten
einzeln an Ihrer eigenen Steuerung und entwerfen das Verfahren für den
Reiseflug selbst; das Paket enthält keines.

## Inhalt

```text
lab_10_horizontalflug/
  README.md                      diese Anleitung
  starter/statusregister.c       Teil A: eigenständiges Programm mit TODOs
  starter/mars_lander.h          Schnittstelle der Engine (wie in Labor 1 bis 9)
  starter/mars_lander_engine.c   Simulator v2.0 – nicht verändern
  starter/lander_physik.h        Schnittstelle des Moduls, wie in Labor 7 bis 9
  starter/student_control.c      PLATZHALTER – durch Ihre eigene Datei ersetzen
  starter/lander_physik.c        PLATZHALTER – durch Ihre eigene Datei ersetzen
  starter/steuerung_labor10.txt  neu: Zeilen für die Telemetrie und drei
                                 Deklarationen für Ihre steuerung.h
```

Teil A ist ein eigenständiges kleines Programm ohne Mars Lander:
`statusregister.c` stellt das Statusregister eines Akku-Ladegeräts dar. Das
Gerüst übersetzt und läuft; solange die TODOs A1 bis A4 offen sind, zeigt
jede Zeile `???? ????  0x00`.

## Ihre eigenen Dateien

Das Paket enthält wie in Labor 9 keinen Aufholstand. Kopieren Sie
`student_control.c`, `steuerung.h`, `lander_physik.c` und `lander_physik.h`
aus dem Ordner `starter` von Labor 9 in den Ordner `starter` dieses Pakets
und ersetzen Sie dabei die mitgelieferten Dateien:

```bash
cd lab_10_horizontalflug/starter
cp ../../lab_09_automat/starter/student_control.c .
cp ../../lab_09_automat/starter/steuerung.h .
cp ../../lab_09_automat/starter/lander_physik.c .
cp ../../lab_09_automat/starter/lander_physik.h .
```

`student_control.c` und `lander_physik.c` in diesem Paket sind nur
Platzhalter, damit sich das Paket auch ohne Ihre Dateien übersetzen lässt.
Vergessen Sie eine der beiden Dateien, meldet sich das Programm mit
`Platzhalter: …` bzw. der Linker mit `undefined reference to …`.
`steuerung.h` liegt nicht im Paket; es ist Ihre Datei aus Labor 9.

In der Vorbereitung ergänzen Sie zuerst drei Felder der Telemetrie aus
`steuerung_labor10.txt` und sichern dann die Ausgaben von Szenario 0 und 1.
Unter macOS und Linux:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation > vorher_sz0.txt 2> blackbox_sz0.csv
./lander --ohne-animation --szenario 1 > vorher_sz1.txt 2> blackbox_sz1.csv
```

Unter Windows lassen Sie die Umleitungen von der Eingabeaufforderung `cmd`
ausführen, wie in Labor 8 und 9, etwa
`cmd /c ".\lander.exe --ohne-animation > vorher_sz0.txt 2> blackbox_sz0.csv"`.
Ein vollständiger Stand aus Labor 9 übersetzt ohne Meldung. Seine erste
Telemetriezeile endet in Szenario 0 mit

```text
| Schub = 0 | SEARCH | x = 3000.0 m | hs =   0.0 m/s | Neigung =   0
```

und die Ausgabe endet mit

```text
>>> ERFOLG! Der Adler ist gelandet! <<<
Endzustand nach 64.7 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -26.1 | Fuel: 1286
```

Szenario 1 endet ebenso, aber mit `Fuel: 86`. Weicht etwas ab, ergänzen Sie
Ihren Stand mit dem Laborblatt und der Musterlösung von Labor 9
(Kurswebsite, Labortabelle, Link „Lösung“ bei Labor 9) oder sprechen Sie zu
Beginn des Labors die Laborbetreuung an.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme mit
`.\programm.exe`, etwa `.\statusregister.exe` oder `.\lander.exe`.

Teil A (keine Eingabe):

```bash
gcc -std=c17 -Wall -Wextra statusregister.c -o statusregister
./statusregister
```

Mars Lander (Teile B und C), derselbe Befehl wie in Labor 5 bis 9:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation --szenario 2 > reise_sz2.txt 2> blackbox_sz2.csv
```

Leiten Sie die Ausgabe wie hier in Dateien um und öffnen Sie diese in
VS Code; sonst verdrängen die 501 Zeilen der Blackbox den Anfang der
Ausgabe aus dem Terminal. Verwenden Sie beim Umleiten immer
`--ohne-animation`, sonst wartet das Programm auf ENTER, ohne dass Sie die
Aufforderung sehen. Alle Optionen zeigt `./lander --hilfe`.

## Ergebnisse kontrollieren

Das Paket enthält kein Prüfprogramm. Sie kontrollieren Ihre Ergebnisse an den
Angaben im Laborblatt, an Ihrer Handrechnung und an der Telemetrie:

- Teil A: Die vollständige erwartete Ausgabe von `statusregister` steht im
  Laborblatt.
- Teil B: Szenario 0 und 1 bleiben unverändert (`diff`, unter Windows
  `fc.exe`). Die Zahlen des Reiseflugs hängen von Ihrem Verfahren ab; das
  Laborblatt nennt, was in jedem Fall stimmen muss.
- Teil C: Die Warnungen in Szenario 1 und in den ersten Zeilen zweier
  Kontrollstarts sind weitgehend unabhängig von Ihrem Verfahren; das
  Laborblatt nennt die Werte.

Das Paket enthält keine Musterlösung.
