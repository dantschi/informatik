# Labor 3: Der Fallschirm

Dieses Paket gehört zu Labor 3 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Aufgabenstellung steht im Laborblatt „Labor 3: Der Fallschirm“
auf der Kurswebsite. Planen Sie für den Labortermin 90 Minuten ein.
Voraussetzungen sind Termin 3 („Logik & Kontrollstrukturen“) und Ihr Stand
aus Labor 2.

## Inhalt

```text
lab_03_fallschirm/
  README.md                     diese Anleitung
  starter/bodenkontakt.c        eigenständiges Programm für Teil A
  starter/mars_lander.h         Schnittstelle (wie in Labor 1 und 2)
  starter/mars_lander_engine.c  Simulator v2.0 – nicht verändern
  starter/student_control.c     Aufholstand: Pflichtstand von Labor 2
```

Engine und Schnittstelle sind dieselben wie in Labor 1 und 2. Teil A
bearbeiten Sie in `bodenkontakt.c`, die Teile B bis E in
`student_control.c`.

## Eigene Datei oder Aufholstand

Im Normalfall arbeiten Sie mit Ihrer eigenen `student_control.c` aus Labor 2
weiter: Kopieren Sie sie in den Ordner `starter` dieses Pakets und ersetzen
Sie dabei die mitgelieferte Datei. Die mitgelieferte `student_control.c` ist
der Aufholstand, also der Pflichtstand von Labor 2 (Telemetrie mit Flugzeit,
Höhe, Abstand und Geschwindigkeit, Schub 0) mit TODOs für Labor 3. Verwenden
Sie ihn, wenn Ihr eigener Stand unvollständig ist; Sie finden ihn bei Bedarf
wieder in diesem ZIP-Archiv. Das Laborblatt beschreibt alle Arbeitsschritte
so, dass Sie sie auch ohne TODO-Markierungen in Ihrer eigenen Datei finden.

Ob Ihr Stand vollständig ist, zeigt seine Ausgabe (Befehle unten). GCC
übersetzt ohne Warnung, und `telemetrie.txt` beginnt mit diesen Zeilen:

```text
t =   0.0 s | H =  2700.0 m | Abstand =  2600.0 m | V =     0.0 m/s
t =   0.1 s | H =  2700.0 m | Abstand =  2600.0 m | V =    -0.4 m/s
t =   0.2 s | H =  2699.9 m | Abstand =  2599.9 m | V =    -0.7 m/s
```

Nach 374 Telemetriezeilen endet die Datei mit dem freien Fall:

```text
t =  37.3 s | H =   111.5 m | Abstand =    11.5 m | V =  -138.4 m/s

>>> CRASH! <<<
Grund: Zu schnell (Max vertikal 40).
Endzustand nach 37.4 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -138.8 | Fuel: 1500
```

`t =  -0.0 s` in der ersten Zeile und zusätzliche Felder am Zeilenende aus
den Zusatzaufgaben von Labor 2 sind in Ordnung. Weicht sonst etwas ab,
nehmen Sie den Aufholstand; er liefert genau diese Ausgabe.

## Übersetzen und starten

Wechseln Sie im Terminal in den Ordner `starter`. Die Befehle verwenden die
Schreibweise für macOS und Linux; unter Windows starten Sie Programme in
PowerShell mit `.\programm.exe`.

Teil A, das eigenständige Programm:

```bash
cd lab_03_fallschirm/starter
gcc -std=c17 -Wall -Wextra bodenkontakt.c -o bodenkontakt
./bodenkontakt
```

Es fragt nach Höhe und den beiden Sensorwerten, etwa `0.4 1 1`. Ohne
Tippen geht es mit `echo "0.4 1 1" | ./bodenkontakt`, in PowerShell mit
`"0.4 1 1" | .\bodenkontakt.exe`. Den Rückgabewert zeigt danach
`echo $?` bzw. `$LASTEXITCODE`. Die Testeingaben mit den erwarteten
Ausgaben stehen im Laborblatt, Teil A.

Teile B bis E, der Lander:

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
./lander --ohne-animation > telemetrie.txt
```

Die Telemetrie steht danach in `telemetrie.txt`, die Sie in VS Code öffnen;
am Ende der Datei folgt das Endergebnis. Verwenden Sie beim Umleiten immer
`--ohne-animation`, sonst wartet das Programm auf ENTER, ohne dass Sie die
Aufforderung sehen. Szenario 1 startet wie Szenario 0, aber mit nur 300 l
Treibstoff:

```bash
./lander --ohne-animation --szenario 1 > telemetrie1.txt
```

## Kontrolle

Ob Ihr Programm richtig arbeitet, prüfen Sie mit den erwarteten Ausgaben im
Laborblatt: einer Tabelle mit
Testeingaben für Teil A und für die Teile B bis E mit Telemetriezeilen,
Endergebnissen und der Zahl der Schaltvorgänge. Die Schaltvorgänge zählen
Sie in VS Code mit der Suche (Strg+F bzw. Cmd+F) und eingeschalteten
regulären Ausdrücken (Schaltfläche `.*`): Der Ausdruck

```text
Schub = 0.*\n.*Schub = 5
```

findet zwei aufeinanderfolgende Zeilen, in denen der Schub von 0 auf 5
wechselt; das Suchfeld zeigt die Anzahl der Treffer.

Nach Teil E landet die Sonde in Szenario 0 mit diesem Endergebnis:

```text
>>> ERFOLG! Der Adler ist gelandet! <<<
Endzustand nach 106.6 s: x = 3000 m | H: 100 m | H-Speed: 0.0 | V-Speed: -28.6 | Fuel: 1133
```

Ihre `student_control.c` ist der Ausgangspunkt für Labor 4. Lassen Sie die
Funktionsköpfe (`student_control_logic`, `student_init`, `student_finish`)
unverändert, und behalten Sie den Anfang der Telemetriezeile bei; neue
Felder kommen hinten dazu. Das Paket enthält keine Musterlösung.
