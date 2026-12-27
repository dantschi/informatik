# Labor 8: Telemetrie-Paket und Blackbox

Dieses Paket gehört zu Labor 8 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 8: Telemetrie-Paket
und Blackbox“ auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten
ein. Voraussetzungen sind Termin 8 (Strukturen, Pfeiloperator `->`,
`const`-Zeiger, Aufzählungstypen) und Ihr Stand aus Labor 7.

## Inhalt

```text
lab_08_blackbox/
  README.md                     diese Anleitung
  starter/bauteile.c            Teil A: eigenständiges Programm mit TODOs
  starter/mars_lander.h         Schnittstelle der Engine (wie in Labor 1 bis 7)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/lander_physik.h       Schnittstelle des Moduls, wie in Labor 7
  starter/lander_physik.c       Aufholstand: Modul aus Labor 7, unverändert
  starter/steuerung.h           neu: Typ Sondenzustand (Gerüst, Teil B) und
                                Deklarationen der Steuerung – vorgegeben
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 7 und
                                Platzhalter für Labor 8 (Teile B und C)
```

Teil A ist ein eigenständiges kleines Programm ohne Mars Lander: `bauteile.c`
gibt die Stückliste einer Sensorplatine aus. Jedes Bauteil ist eine Struktur,
seine Art ein Aufzählungstyp. Die nummerierten TODOs zeigen die Stellen; im
Gerüst erscheint jede Art noch als `unbekannt`.

Engine, `mars_lander.h` und das Modul `lander_physik` sind dieselben wie in
Labor 7. Neu ist die Header-Datei `steuerung.h`: Sie enthält den Strukturtyp
`Sondenzustand`, den Sie in Teil B vervollständigen, und die Deklarationen
der Funktionen Ihrer Steuerung mit Spezifikation. Ändern Sie die
Deklarationen nicht. Die Definitionen schreiben Sie in `student_control.c`.

## Eigene Dateien oder Aufholstand

Im Normalfall arbeiten Sie mit Ihren eigenen Dateien `student_control.c` und
`lander_physik.c` aus Labor 7 weiter: Kopieren Sie beide in den Ordner
`starter` dieses Pakets und ersetzen Sie dabei die mitgelieferten Dateien.
`lander_physik.h` ist unverändert; kopieren Sie Ihre eigene Fassung nur, wenn
Sie sie um die Zusatzfunktion `bremszeit` aus Labor 5 ergänzt haben.
`steuerung.h` gibt es erst ab diesem Labor; verwenden Sie die Fassung aus
diesem Paket.

Die mitgelieferten Dateien `student_control.c` und `lander_physik.c` sind der
Aufholstand, also der Pflichtstand von Labor 7 (Telemetrie, Regler nach
Bremsweg mit Hysterese und Schubrampe, Reserve-Warnung, Vorflugprognose,
Landezone mit `finde_landezone`, Abstand über dem Gelände), mit Platzhaltern
und TODOs für Labor 8. Verwenden Sie beide, wenn Ihr eigener Stand
unvollständig ist; Sie finden sie bei Bedarf wieder in diesem ZIP-Archiv. Das
Laborblatt beschreibt alle Arbeitsschritte so, dass Sie sie auch ohne
TODO-Markierungen in Ihren eigenen Dateien finden.

Ob Ihr Stand vollständig ist, zeigt seine Ausgabe:

```bash
cd lab_08_blackbox/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation
./lander --ohne-animation --szenario 1
./lander --ohne-animation --szenario 4
```

Ein vollständiger Stand aus Labor 7 übersetzt ohne Meldung, gibt in
Szenario 0 vor der Telemetrie diese Zeilen aus

```text
Vorflugprognose: H = 2700.0 m | V = 0.0 m/s | Treibstoff = 1500 l
  10 s Vollgas: reicht
  Brenndauer bei Vollgas: 300.0 s
  Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s
Gelaendeanalyse: 9 Punkte, ebene Abschnitte: 1
  2500 ... 3500 m in  100 m Hoehe, 1000 m breit
Landezone 2500-3500 m, Hoehe 100 m
```

und endet mit

```text
>>> ERFOLG! Der Adler ist gelandet! <<<
Endzustand nach 64.7 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -26.1 | Fuel: 1286
```

Szenario 1 endet ebenso, aber mit `Fuel: 86`. Szenario 4 endet mit
`Grund: Landezone verfehlt.` und
`Endzustand nach 58.4 s: x = 3000 m | H: 533 m | H-Speed: 0.0 | V-Speed: -25.7 | Fuel: 1309`.
Ausgaben aus Zusatzaufgaben früherer Labore entfernen oder kommentieren Sie
vor dem Vergleich aus; sie stehen nicht in den erwarteten Ausgaben. Weicht
danach etwas ab, verwenden Sie den Aufholstand.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`, etwa `.\bauteile.exe` oder `.\lander.exe`.

Teil A:

```bash
gcc -std=c17 -Wall -Wextra bauteile.c -o bauteile
./bauteile
```

Mars Lander (Teile B und C), derselbe Befehl wie in Labor 5 bis 7;
`student_control.c` bindet `steuerung.h` mit `#include` ein, die
Header-Datei steht deshalb nicht im Befehl:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation
```

Ab Teil C schreibt die Steuerung die Blackbox auf die Standardfehlerausgabe
`stderr` (standard error). Unter macOS und Linux leiten Sie sie mit `2>` in
eine Datei um:

```bash
./lander --ohne-animation 2> blackbox_sz0.csv
```

Unter Windows lassen Sie die Umleitung von der Eingabeaufforderung `cmd`
ausführen, auch wenn Sie in PowerShell arbeiten:

```text
cmd /c ".\lander.exe --ohne-animation 2> blackbox_sz0.csv"
```

Grund: Windows PowerShell 5.1, die unter Windows vorinstallierte PowerShell,
die VS Code im Terminal startet, solange PowerShell 7 nicht installiert ist,
schreibt mit `2>` umgeleitete Zeilen als UTF-16 und behandelt sie als
Fehlermeldungen eines Programms; die Datei taugt dann nicht als CSV-Datei.
`cmd` übernimmt die Zeilen unverändert, gleich welche PowerShell Sie
verwenden.

Verwenden Sie beim Umleiten immer `--ohne-animation`, sonst wartet das
Programm auf ENTER, ohne dass Sie die Aufforderung sehen. Alle Optionen zeigt
`./lander --hilfe`.

## Ergebnisse kontrollieren

Das Paket enthält kein Prüfprogramm. Sie kontrollieren Ihre Ergebnisse an den
erwarteten Ausgaben im Laborblatt, an Ihrer Handrechnung und an der
Telemetrie:

- Teil A: Die erwartete Ausgabe von `bauteile` steht im Laborblatt.
- Teil B: Regressionstest wie in Labor 5 bis 7: Die Ausgabe vor und nach dem
  Umbau auf die Struktur ist Byte für Byte gleich (`diff`, unter Windows
  `fc.exe`).
- Teil C: Eine vorübergehende Kontrollausgabe zeigt Anzahl und Schreibindex
  der Blackbox; Zeilenzahl, erste und letzte Zeilen der CSV-Dateien stehen im
  Laborblatt.

Das Paket enthält keine Musterlösung.
