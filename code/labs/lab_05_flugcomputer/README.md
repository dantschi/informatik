# Labor 5: Refactoring – Der Flugcomputer

Dieses Paket gehört zu Labor 5 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 5: Refactoring – Der
Flugcomputer“ auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten
ein. Voraussetzungen sind Termin 5 (Funktionen, Spezifikation, Header-Dateien)
und Ihr Stand aus Labor 4.

## Inhalt

```text
lab_05_flugcomputer/
  README.md                     diese Anleitung
  starter/heizung.c             Teil A: Hauptprogramm mit TODOs
  starter/widerstand.h          Teil A: Schnittstelle des Moduls widerstand
  starter/widerstand.c          Teil A: Definitionen des Moduls widerstand
  starter/mars_lander.h         Schnittstelle der Engine (wie in Labor 1 bis 4)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/lander_physik.h       Schnittstelle des neuen Moduls – vorgegeben
  starter/lander_physik.c       neues Modul mit drei Platzhaltern (Teil B)
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 4
```

Teil A ist ein eigenständiges kleines Programm ohne Mars Lander: `heizung.c`
berechnet die Leistung zweier Heizwiderstände und verwendet dafür das Modul
`widerstand` (`widerstand.h` und `widerstand.c`). Im Header fehlen noch der
Include-Guard und eine Deklaration, in `widerstand.c` die Funktion
`parallelschaltung`; die nummerierten TODOs zeigen die Stellen.

Engine und Schnittstelle der Engine sind dieselben wie in Labor 1 bis 4. Neu
ist das Modul `lander_physik`: Der Header `lander_physik.h` deklariert die
Konstante `LANDEZONE_HOEHE` und die Funktionen `gesamtgeschwindigkeit`,
`abstand_ueber_grund` und `bremsweg`, jeweils mit Spezifikation. Ändern Sie
diese drei Deklarationen nicht. Die Definitionen schreiben Sie in
`lander_physik.c`. Die Funktionen rechnen nur und geben nichts aus.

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

Ob Ihr Stand vollständig ist, zeigt seine Ausgabe. Übersetzen Sie ihn vor
Beginn der Arbeit mit dem Befehl aus Labor 4 und speichern Sie die Ausgabe:

```bash
cd lab_05_flugcomputer/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
./lander --ohne-animation > vorher_sz0.txt
./lander --ohne-animation --szenario 1 > vorher_sz1.txt
```

Ein vollständiger Stand aus Labor 4 übersetzt ohne Meldung, und
`vorher_sz0.txt` beginnt mit diesen fünf Zeilen:

```text
Vorflugprognose: H = 2700.0 m | V = 0.0 m/s | Treibstoff = 1500 l
  10 s Vollgas: reicht
  Brenndauer bei Vollgas: 300.0 s
  Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s
t =   0.0 s | H =  2700.0 m | Abstand =  2600.0 m | V =     0.0 m/s | Schub = 0
```

Die letzte Zeile von `vorher_sz0.txt` lautet

```text
Endzustand nach 106.6 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -28.6 | Fuel: 1133
```

und `vorher_sz1.txt` endet mit einem Absturz (`CRASH!`, Endzustand nach
98.1 s mit `Fuel: 0`). Weicht etwas ab, verwenden Sie den Aufholstand und
erzeugen Sie beide Dateien damit neu. Sie dienen in Teil C als Vergleich für
den Regressionstest.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`, etwa `.\heizung.exe` oder `.\lander.exe`.

Teil A, gemeinsam übersetzt und gebunden:

```bash
gcc -std=c17 -Wall -Wextra heizung.c widerstand.c -o heizung
./heizung
```

Teil A, getrennt übersetzt und danach gebunden:

```bash
gcc -std=c17 -Wall -Wextra -c heizung.c widerstand.c
gcc heizung.o widerstand.o -o heizung
```

Ab Teil B gehört das Modul `lander_physik` zum Lander; der
Übersetzungsbefehl enthält deshalb zusätzlich `lander_physik.c`:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation > telemetrie.txt
```

Verwenden Sie beim Umleiten in eine Datei immer `--ohne-animation`, sonst
wartet das Programm auf ENTER, ohne dass Sie die Aufforderung sehen. Ohne
Umleitung und ohne Optionen zeigt `./lander` vor dem Flug die Vorflugprognose
und wartet auf ENTER; dort lesen Sie in Teil B Ihre Kontrollausgaben ab.
Andere Startzustände wählen Sie mit Optionen wie `--szenario 1` oder
`--start-y 1000`; alle Optionen zeigt `./lander --hilfe`.

## Ergebnisse kontrollieren

Das Paket enthält kein Prüfprogramm. Sie kontrollieren Ihre Ergebnisse an den
erwarteten Ausgaben im Laborblatt, an Ihrer Handrechnung (Testfalltabelle)
und an der Telemetrie:

- Teil A: Die Ausgabe von `heizung` steht im Laborblatt.
- Teil B: Vorübergehende Kontrollausgaben mit `printf` am Ende von
  `student_init()` rufen die drei Funktionen mit den Werten Ihrer
  Testfalltabelle auf. Löschen Sie sie wieder, sobald alle Werte stimmen.
- Teil C: Regressionstest (unten).
- Teil D: Die letzten Zeilen der Telemetrie in Szenario 0 und 1 stehen im
  Laborblatt.

## Regressionstest

Ein Umbau ohne neue Funktion darf die Ausgabe nicht ändern. Speichern Sie die
Ausgabe vor dem Umbau (oben) und vergleichen Sie sie danach Byte für Byte:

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
Ausgaben als UTF-16 speichert, andere Terminals nicht. Zeigt der Vergleich
zusätzliche Zeilen wie `bremsweg(40.0, 5) = 620.64`, stehen die
Kontrollausgaben aus Teil B noch in `student_init()`.

## Häufige Meldungen

Fehlt eine Quelldatei im Befehl (etwa `widerstand.c` oder `lander_physik.c`),
meldet der Linker `undefined reference to ...`. Fehlt ein
`#include` oder ein Prototyp, meldet GCC `implicit declaration of function`;
starten Sie ein trotz dieser Warnung erzeugtes Programm nicht, es rechnet mit
falschen Werten. Endet eine Schleife in Ihrer Prognose nicht, hängt der Lander
vor dem Start; brechen Sie dann mit Strg+C ab und prüfen Sie die
Schleifenbedingung und `abstand_ueber_grund`.

Das Paket enthält keine Musterlösung.
