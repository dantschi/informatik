# Labor 6: Scan the Planet

Dieses Paket gehört zu Labor 6 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 6: Scan the Planet“
auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten ein.
Voraussetzungen sind Termin 6 (Arrays, Strings, `snprintf`) und Ihr Stand
aus Labor 5.

## Inhalt

```text
lab_06_scan_the_planet/
  README.md                     diese Anleitung
  starter/solarertrag.c         Teil A: eigenständiges Programm mit TODOs
  starter/mars_lander.h         Schnittstelle der Engine (wie in Labor 1 bis 5)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/lander_physik.h       Schnittstelle des Moduls, ergänzt um
                                gelaende_hoehe – vorgegeben
  starter/lander_physik.c       Aufholstand: Modul aus Labor 5 und Platzhalter
                                für gelaende_hoehe (Teil C)
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 5
```

Teil A ist ein eigenständiges kleines Programm ohne Mars Lander:
`solarertrag.c` wertet die Stundenwerte der Leistung eines Solarmoduls in
einem Array aus, zeichnet je Stunde einen Balken aus Zeichen in ein
`char`-Array und setzt mit `snprintf` eine Zusammenfassung zusammen. Die
nummerierten TODOs zeigen die Stellen; im Gerüst ist die Anzahl der Werte
noch 0, deshalb gibt es zunächst nur die Kopfzeile aus.

Engine und Schnittstelle der Engine sind dieselben wie in Labor 1 bis 5. Neu
ist die Funktion `gelaende_hoehe` im Modul `lander_physik`: Der Header
`lander_physik.h` deklariert sie mit Spezifikation unter den drei Funktionen
aus Labor 5. Ändern Sie die Deklarationen nicht. Die Definition schreiben Sie
in Teil C in `lander_physik.c`.

## Eigene Dateien oder Aufholstand

Im Normalfall arbeiten Sie mit Ihren eigenen Dateien `student_control.c` und
`lander_physik.c` aus Labor 5 weiter: Kopieren Sie beide in den Ordner
`starter` dieses Pakets und ersetzen Sie dabei die mitgelieferten Dateien.
Kopieren Sie `lander_physik.h` **nicht** aus Labor 5; verwenden Sie die
Fassung aus diesem Paket, denn nur sie enthält `gelaende_hoehe`. Haben Sie in
Labor 5 die Zusatzfunktion `bremszeit` geschrieben, übertragen Sie deren
Deklaration mit Spezifikation in die neue `lander_physik.h`.

Die mitgelieferten Dateien `student_control.c` und `lander_physik.c` sind der
Aufholstand, also der Pflichtstand von Labor 5 (Telemetrie, Regler nach
Bremsweg mit Hysterese, Reserve-Warnung, Vorflugprognose, drei
Physikfunktionen), mit TODOs für Labor 6. Verwenden Sie beide, wenn Ihr
eigener Stand unvollständig ist; Sie finden sie bei Bedarf wieder in diesem
ZIP-Archiv. Das Laborblatt beschreibt alle Arbeitsschritte so, dass Sie sie
auch ohne TODO-Markierungen in Ihren eigenen Dateien finden.

Ob Ihr Stand vollständig ist, zeigt seine Ausgabe:

```bash
cd lab_06_scan_the_planet/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation
./lander --ohne-animation --szenario 1
```

Ein vollständiger Stand aus Labor 5 übersetzt ohne Meldung, gibt in
Szenario 0 vor der Telemetrie diese vier Zeilen aus

```text
Vorflugprognose: H = 2700.0 m | V = 0.0 m/s | Treibstoff = 1500 l
  10 s Vollgas: reicht
  Brenndauer bei Vollgas: 300.0 s
  Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s
```

und endet mit

```text
>>> ERFOLG! Der Adler ist gelandet! <<<
Endzustand nach 66.3 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -22.0 | Fuel: 1276
```

Szenario 1 endet ebenso, aber mit `Fuel: 76`. Ausgaben aus Zusatzaufgaben von
Labor 5, etwa die Zeile `Bremsbeginn ...`, entfernen oder kommentieren Sie vor
dem Vergleich aus; sie stehen nicht in den erwarteten Ausgaben, und
`Bremsbeginn` rechnet mit der festen Höhe von 100 m. Weicht danach etwas ab,
verwenden Sie den Aufholstand.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`, etwa `.\solarertrag.exe` oder `.\lander.exe`.

Teil A:

```bash
gcc -std=c17 -Wall -Wextra solarertrag.c -o solarertrag
./solarertrag
```

Mars Lander (Teile B und C), derselbe Befehl wie in Labor 5:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation
./lander --ohne-animation --szenario 4
```

Verwenden Sie beim Umleiten in eine Datei immer `--ohne-animation`, sonst
wartet das Programm auf ENTER, ohne dass Sie die Aufforderung sehen. Szenario 4
hat ein anderes Gelände mit drei ebenen Abschnitten; alle Optionen zeigt
`./lander --hilfe`.

## Ergebnisse kontrollieren

Das Paket enthält kein Prüfprogramm. Sie kontrollieren Ihre Ergebnisse an den
erwarteten Ausgaben im Laborblatt, an Ihrer Handrechnung und an der
Telemetrie:

- Teil A: Die erwartete Ausgabe von `solarertrag` steht im Laborblatt. Ist
  die Zusammenfassung zu lang für ihr Array, meldet das Programm die Kürzung
  selbst (Ihre Prüfung aus TODO A3).
- Teil B: Die Zeilen der Geländeanalyse für Szenario 0 und 4 stehen im
  Laborblatt.
- Teil C: Vorübergehende Kontrollausgaben am Ende von `student_init()`
  rufen `gelaende_hoehe` in einer Schleife über ein Array mit den Werten
  Ihrer Testfalltabelle auf; löschen Sie sie wieder, sobald alle Werte
  stimmen.
  Danach vergleichen Sie die Ausgabe vor und nach dem Umbau
  (Regressionstest wie in Labor 5, unter Windows mit `fc.exe`).

Das Paket enthält keine Musterlösung.
