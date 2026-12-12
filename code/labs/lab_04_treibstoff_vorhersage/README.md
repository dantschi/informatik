# Labor 4: Treibstoff-Vorhersage

Dieses Paket gehört zu Labor 4 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 4:
Treibstoff-Vorhersage“ auf der Kurswebsite. Planen Sie für den Labortermin
90 Minuten ein. Voraussetzungen sind Termin 4 (Schleifen) und Ihr Stand aus
Labor 3.

## Inhalt

```text
lab_04_treibstoff_vorhersage/
  README.md                     diese Anleitung
  starter/verlustleistung.c     Teil A: eigenständiges Programm (Gerüst)
  starter/mars_lander.h         Schnittstelle (wie in Labor 1 bis 3)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 3
```

Engine und Schnittstelle sind dieselben wie in Labor 1 bis 3.

## Teil A: eigenständiges Programm

`verlustleistung.c` ist ein eigenes kleines Programm mit `main` und hat mit
dem Mars Lander nichts zu tun. Es liest einen Widerstandswert ein, gibt eine
Tabelle von Strom und Verlustleistung aus und sucht, ab welcher Spannung die
Belastbarkeit überschritten wird. Das Gerüst lässt sich übersetzen; die
nummerierten TODOs A1 bis A3 ergänzen Sie nach dem Laborblatt. Übersetzt
wird es allein, ohne Engine:

```bash
cd lab_04_treibstoff_vorhersage/starter
gcc -std=c17 -Wall -Wextra verlustleistung.c -o verlustleistung
./verlustleistung
```

Testeingaben und die erwarteten Ausgaben stehen im Laborblatt.

## Eigene Datei oder Aufholstand

Für die Teile B bis D arbeiten Sie im Normalfall mit Ihrer eigenen
`student_control.c` aus Labor 3 weiter: Kopieren Sie sie in den Ordner
`starter` dieses Pakets und ersetzen Sie dabei die mitgelieferte Datei. Die
mitgelieferte `student_control.c` ist der Aufholstand, also der Pflichtstand
von Labor 3 (Telemetrie mit gezählter Flugzeit, Zweipunktregler mit
Hysterese, Reserve-Warnung) mit TODOs für Labor 4 in `student_init()`.
Verwenden Sie ihn, wenn Ihr eigener Stand unvollständig ist; Sie finden ihn
bei Bedarf wieder in diesem ZIP-Archiv. Das Laborblatt beschreibt alle
Arbeitsschritte so, dass Sie sie auch ohne TODO-Markierungen in Ihrer eigenen
Datei finden.

Ob Ihr Stand vollständig ist, zeigen zwei Läufe. Ein vollständiger Stand aus
Labor 3 endet in Szenario 0 (`./lander --ohne-animation`) mit

```text
t = 106.5 s | H =   102.2 m | Abstand =     2.2 m | V =   -28.7 m/s | Schub = 5

>>> ERFOLG! Der Adler ist gelandet! <<<
Endzustand nach 106.6 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -28.6 | Fuel: 1133
```

und in Szenario 1 (`./lander --ohne-animation --szenario 1`) mit

```text
t =  98.0 s | H =   102.9 m | Abstand =     2.9 m | V =   -64.2 m/s | Schub = 0 | RESERVE

>>> CRASH! <<<
Grund: Zu schnell (Max vertikal 40).
Endzustand nach 98.1 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -64.5 | Fuel: 0
```

Weicht eine dieser Zeilen ab, verwenden Sie den Aufholstand.

Für den Vergleich in Teil D brauchen Sie außerdem Ihr Programm aus Labor 2
(`lab_02_freier_fall/starter/lander`). Fehlt es, kopieren Sie die
mitgelieferte `student_control.c` aus dem Paket von Labor 3 (Pflichtstand von
Labor 2 mit Schub 0) in den Ordner `lab_02_freier_fall/starter` und übersetzen
Sie dort mit dem Befehl aus Labor 2.

## Mars Lander übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`.

```bash
cd lab_04_treibstoff_vorhersage/starter
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
./lander --ohne-animation > telemetrie.txt
```

Die Engine ruft `student_init()` einmal vor dem Flug auf. Mit
`--ohne-animation` steht die Vorflugprognose deshalb am Anfang der Ausgabe,
im Animationsmodus über der Meldung „Startklar“. Verwenden Sie beim Umleiten
in eine Datei immer `--ohne-animation`, sonst wartet das Programm auf ENTER,
ohne dass Sie die Aufforderung sehen. Andere Startzustände wählen Sie mit
Optionen, etwa:

```bash
./lander --ohne-animation --treibstoff 42
./lander --ohne-animation --start-y 1000 --start-vs -20
```

Alle Optionen zeigt `./lander --hilfe`.

## Kontrolle

Das Paket enthält kein Prüfprogramm. Ob Ihre Lösung stimmt, prüfen Sie mit
den erwarteten Ausgaben im Laborblatt: den Testeingaben für Teil A, den
Zeilen der Vorflugprognose für Szenario 0 und andere Startzustände sowie dem
Vergleich mit Ihrem Programm aus Labor 2. Nach den Teilen B bis D beginnt die
Ausgabe in Szenario 0 mit

```text
Vorflugprognose: H = 2700.0 m | V = 0.0 m/s | Treibstoff = 1500 l
  10 s Vollgas: reicht
  Brenndauer bei Vollgas: 300.0 s
  Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s
```

Die Telemetrie und das Endergebnis bleiben dabei unverändert. Endet eine
Schleife in Ihrer Prognose nicht, hängt das Programm vor dem Start; brechen
Sie es dann mit Strg+C ab und prüfen Sie die Schleifenbedingung. Das Paket
enthält keine Musterlösung.
