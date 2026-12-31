# Labor 11: Projektwerkstatt 2, Testen und Feinabstimmung

Dieses Paket gehört zu Labor 11 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 11:
Projektwerkstatt 2, Testen und Feinabstimmung“ auf der Kurswebsite. Planen
Sie für den Labortermin 90 Minuten ein, dazu etwa 60 Minuten Vorbereitung zu
Hause. Voraussetzungen sind Termin 10 (Testfälle, Randwertanalyse, Fehler
eingrenzen) und Ihr eigener Stand aus Labor 10.

Das Labor gehört zur bewerteten Projektarbeit (Entwurf). Sie arbeiten
einzeln an Ihrer eigenen Steuerung. Ist Ihr Reiseflug noch nicht fertig,
bearbeiten Sie das Blatt trotzdem vollständig; Ihr Protokoll zeigt dann, was
noch fehlt.

## Inhalt

```text
lab_11_testen_feinabstimmung/
  README.md                      diese Anleitung
  starter/testprotokoll.txt      neu: Vorlage für Ihr Testprotokoll mit den
                                 Befehlen für alle Fälle
  starter/mars_lander.h          Schnittstelle der Engine (wie in Labor 1 bis 10)
  starter/mars_lander_engine.c   Simulator v2.0 – nicht verändern
  starter/lander_physik.h        Schnittstelle des Moduls, wie in Labor 7 bis 10
  starter/student_control.c      PLATZHALTER – durch Ihre eigene Datei ersetzen
  starter/lander_physik.c        PLATZHALTER – durch Ihre eigene Datei ersetzen
```

## Ihre eigenen Dateien

Das Paket enthält keinen Aufholstand. Kopieren Sie `student_control.c`,
`steuerung.h`, `lander_physik.c` und `lander_physik.h` aus dem Ordner
`starter` von Labor 10 in den Ordner `starter` dieses Pakets und ersetzen
Sie dabei die mitgelieferten Dateien:

```bash
cd lab_11_testen_feinabstimmung/starter
cp ../../lab_10_horizontalflug/starter/student_control.c .
cp ../../lab_10_horizontalflug/starter/steuerung.h .
cp ../../lab_10_horizontalflug/starter/lander_physik.c .
cp ../../lab_10_horizontalflug/starter/lander_physik.h .
```

`student_control.c` und `lander_physik.c` in diesem Paket sind nur
Platzhalter, damit sich das Paket auch ohne Ihre Dateien übersetzen lässt.
Vergessen Sie eine der beiden Dateien, meldet sich das Programm mit
`Platzhalter: …` bzw. der Linker mit `undefined reference to …`.
`steuerung.h` liegt nicht im Paket; es ist Ihre Datei aus Labor 10.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Der Befehl zum Übersetzen
ist derselbe wie in Labor 5 bis 10:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
```

Mit einem vollständigen Stand aus Labor 10 endet Szenario 0 nach 64,7 s mit
`ERFOLG` und `Fuel: 1286`.

Jeder Fall des Testprotokolls schreibt seine Telemetrie in eine Textdatei
und seine Blackbox in eine CSV-Datei, etwa Fall 02 unter macOS und Linux:

```bash
./lander --ohne-animation --ergebnis-json --szenario 2 > fall02.txt 2> fall02.csv
grep ergebnis fall*.txt
```

Unter Windows führt die Eingabeaufforderung `cmd` die Umleitung aus:

```text
cmd /c ".\lander.exe --ohne-animation --ergebnis-json --szenario 2 > fall02.txt 2> fall02.csv"
findstr ergebnis fall*.txt
```

Die Option `--ergebnis-json` gibt das Endergebnis zusätzlich in einer
einzigen Zeile aus; `grep` bzw. `findstr` sammelt diese Zeilen aus allen
Dateien zu einer Übersicht. Die Befehle für alle Fälle stehen in
`testprotokoll.txt`, Abschnitt 7; das Laborblatt erklärt sie. Alle Optionen
zeigt `./lander --hilfe`.

## Ergebnisse kontrollieren

Das Paket enthält kein Prüfprogramm. Was richtig ist, legen Sie selbst fest:
Für jeden Fall schreiben Sie vor dem Start das erwartete Ergebnis mit einer
Handrechnung in das Protokoll und vergleichen es danach mit der Übersicht
und der Telemetrie. Kontrollwerte zu den Handrechnungen stehen am Ende des
Laborblatts.

Das Paket enthält keine Musterlösung.
