# Labor 7: Sanftes Aufsetzen

Dieses Paket gehört zu Labor 7 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 7: Sanftes
Aufsetzen“ auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten
ein. Voraussetzungen sind Termin 7 (Adressen, Zeiger, Ausgabeparameter) und
Ihr Stand aus Labor 6.

## Inhalt

```text
lab_07_sanftes_aufsetzen/
  README.md                     diese Anleitung
  starter/adc.c                 Teil A: eigenständiges Programm mit TODOs
  starter/mars_lander.h         Schnittstelle der Engine (wie in Labor 1 bis 6)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/lander_physik.h       Schnittstelle des Moduls, ergänzt um
                                finde_landezone – vorgegeben
  starter/lander_physik.c       Aufholstand: Modul aus Labor 6 und Platzhalter
                                für finde_landezone (Teil B)
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 6 und
                                Platzhalter für schubrampe (Teil C)
```

Teil A ist ein eigenständiges kleines Programm ohne Mars Lander: `adc.c`
rechnet Rohwerte eines 10-Bit-Analog-Digital-Umsetzers in Spannung und
Anteil am Messbereich um. Die Funktion `adc_umrechnen` liefert beide
Ergebnisse über Ausgabeparameter und meldet mit dem Rückgabewert, ob der
Rohwert gültig war. Die nummerierten TODOs zeigen die Stellen; im Gerüst
meldet die Funktion noch jeden Rohwert als ungültig.

Engine und Schnittstelle der Engine sind dieselben wie in Labor 1 bis 6. Neu
ist die Funktion `finde_landezone` im Modul `lander_physik`: Der Header
`lander_physik.h` deklariert sie mit Spezifikation unter den Funktionen aus
Labor 5 und 6. Ändern Sie die Deklarationen nicht. Die Definition schreiben
Sie in Teil B in `lander_physik.c`.

## Eigene Dateien oder Aufholstand

Im Normalfall arbeiten Sie mit Ihren eigenen Dateien `student_control.c` und
`lander_physik.c` aus Labor 6 weiter: Kopieren Sie beide in den Ordner
`starter` dieses Pakets und ersetzen Sie dabei die mitgelieferten Dateien.
Kopieren Sie `lander_physik.h` **nicht** aus Labor 6; verwenden Sie die
Fassung aus diesem Paket, denn nur sie enthält `finde_landezone`. Haben Sie
in Labor 5 die Zusatzfunktion `bremszeit` geschrieben, übertragen Sie deren
Deklaration mit Spezifikation in die neue `lander_physik.h`.

Die mitgelieferten Dateien `student_control.c` und `lander_physik.c` sind der
Aufholstand, also der Pflichtstand von Labor 6 (Telemetrie, Regler nach
Bremsweg mit Hysterese, Reserve-Warnung, Vorflugprognose, Geländeanalyse mit
Landezone, Abstand über dem Gelände), mit TODOs für Labor 7. Verwenden Sie
beide, wenn Ihr eigener Stand unvollständig ist; Sie finden sie bei Bedarf
wieder in diesem ZIP-Archiv. Das Laborblatt beschreibt alle Arbeitsschritte
so, dass Sie sie auch ohne TODO-Markierungen in Ihren eigenen Dateien finden.

Ob Ihr Stand vollständig ist, zeigt seine Ausgabe:

```bash
cd lab_07_sanftes_aufsetzen/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation
./lander --ohne-animation --szenario 1
./lander --ohne-animation --szenario 4
```

Ein vollständiger Stand aus Labor 6 übersetzt ohne Meldung, gibt in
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
Endzustand nach 66.3 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -22.0 | Fuel: 1276
```

Szenario 1 endet ebenso, aber mit `Fuel: 76`. Szenario 4 endet mit
`Grund: Landezone verfehlt.` und
`Endzustand nach 59.8 s: x = 3000 m | H: 533 m | H-Speed: 0.0 | V-Speed: -21.9 | Fuel: 1300`.
Ausgaben aus Zusatzaufgaben früherer Labore entfernen oder kommentieren Sie
vor dem Vergleich aus; sie stehen nicht in den erwarteten Ausgaben. Weicht
danach etwas ab, verwenden Sie den Aufholstand.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`, etwa `.\adc.exe` oder `.\lander.exe`.

Teil A:

```bash
gcc -std=c17 -Wall -Wextra adc.c -o adc
./adc
```

Mars Lander (Teile B und C), derselbe Befehl wie in Labor 5 und 6:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
./lander --ohne-animation
./lander --ohne-animation --szenario 1
./lander --ohne-animation --szenario 4
```

Verwenden Sie beim Umleiten in eine Datei immer `--ohne-animation`, sonst
wartet das Programm auf ENTER, ohne dass Sie die Aufforderung sehen. Alle
Optionen zeigt `./lander --hilfe`.

## Ergebnisse kontrollieren

Das Paket enthält kein Prüfprogramm. Sie kontrollieren Ihre Ergebnisse an den
erwarteten Ausgaben im Laborblatt, an Ihrer Handrechnung und an der
Telemetrie:

- Teil A: Die erwartete Ausgabe von `adc` steht im Laborblatt. Die Adressen,
  die das Programm am Ende ausgibt, sind auf jedem Rechner und oft bei jedem
  Start andere; vergleichen Sie nur, welche Zeilen übereinstimmen.
- Teil B: Vorübergehende Kontrollausgaben am Ende von `student_init()` rufen
  `finde_landezone` mit verschiedenen Anzahlen von Geländepunkten auf; die
  erwarteten Zeilen stehen im Laborblatt. Löschen Sie die Kontrollausgaben
  wieder und vergleichen Sie danach die Ausgabe vor und nach dem Umbau
  (Regressionstest wie in Labor 5 und 6, unter Windows mit `fc.exe`).
- Teil C: Die Telemetriezeilen am Bremspunkt und die Endzustände für
  Szenario 0, 1 und 4 mit Schubrampe stehen im Laborblatt.

Das Paket enthält keine Musterlösung.
