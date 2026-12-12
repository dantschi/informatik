# Labor 1: „Hello Mars“ und Werkzeugkette

Dieses Paket gehört zu Labor 1 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Anleitung mit Installationsschritten steht im Laborblatt
„Labor 1: Hello Mars & Toolchain“ auf der Kurswebsite. Planen Sie für den
Labortermin 90 Minuten ein; die Installation erledigen Sie vorher.

## Inhalt

```text
lab_01_hello_mars/
  README.md                     diese Anleitung
  starter/hello.c               Hello World – Installationstest und Teil A
  starter/mars_lander.h         Schnittstelle zwischen Simulator und Steuerung
  starter/mars_lander_engine.c  Simulator ("Engine") v2.0 – nicht verändern
  starter/student_control.c     Ihre Steuerung – hier arbeiten Sie ab Teil C
```

## Voraussetzungen

- C-Compiler GCC (unter macOS genügt der von den Command Line Tools
  bereitgestellte Befehl `gcc`); Sprachstandard C17
- Ein Terminal, etwa das integrierte Terminal von Visual Studio Code

Prüfen Sie die Installation mit `gcc --version`. Die Befehle unten verwenden
die Schreibweise für macOS und Linux (`./programm`). Unter Windows starten Sie
Programme in PowerShell mit `.\programm.exe`.

## Teil A: Hello World im Detail

Wechseln Sie im Terminal in den Ordner `starter` und übersetzen Sie:

```bash
cd lab_01_hello_mars/starter
gcc -std=c17 -Wall -Wextra hello.c -o hello
./hello
```

Erwartete Ausgabe im Ausgangszustand: `Hello, World!`

Im Labor erweitern Sie die Ausgabe zu einer dreizeiligen Startmeldung
(`TODO Teil A1` in `hello.c`), führen die Werkzeugkette Schritt für Schritt
aus und ordnen selbst erzeugte Fehler dem Präprozessor, dem Compiler oder dem
Linker zu:

```bash
gcc -std=c17 -E hello.c -o hello.i
gcc -std=c17 -S hello.c -o hello.s
gcc -std=c17 -c hello.c -o hello.o
gcc hello.o -o hello
```

## Teil B: Simulator übersetzen und starten

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
./lander
```

Der Compiler soll ohne Meldungen durchlaufen. Ziehen Sie das Terminal vor dem
Start möglichst groß (mindestens 28 Zeilen und 80 Spalten), sonst flackert die
Animation. `-lm` bindet die Mathematikbibliothek für `sin` und `cos` ein;
unter Linux ist die Angabe nötig, unter Windows und macOS schadet sie nicht.
Im Ausgangszustand stürzt die Sonde ab, weil `student_control.c` noch keinen
Schub gibt. Der Flug beginnt nach der Meldung „Startklar“ mit ENTER; nach dem
Ende der Animation beenden Sie das Programm ebenfalls mit ENTER.

Mit `./lander --ohne-animation` läuft dieselbe Simulation ohne Animation und
zeigt nur das Endergebnis. Weitere Optionen, etwa für eine andere
Schwerkraft, zeigt `./lander --hilfe`.

## Teil C: Ihre Aufgabe

Bearbeiten Sie ab hier ausschließlich `starter/student_control.c`. Beim
Kommentar `TODO Teil C` setzen Sie den Schub auf Vollgas (`*out_power = 5;`),
speichern, übersetzen neu und starten erneut. Schubstufe p beschleunigt die
Sonde mit p m/s² nach oben; die Fallbeschleunigung beträgt 3,711 m/s². Bei
Vollgas steigt die Sonde und verlässt den Bildschirm – für Labor 1 ist das ein
Erfolg, denn der Absturz ist verhindert.

Kontrollieren Sie Ihr Ergebnis ohne Animation:

```bash
./lander --ohne-animation
```

Vor Ihrer Änderung endet der Flug mit `>>> CRASH! <<<`, danach mit:

```text
>>> MISSION FAILED: Signal verloren! <<<
Endzustand nach 21.6 s: x = 3000 m | H: 3002 m | H-Speed: 0.0 | V-Speed: 27.8 | Fuel: 1392
```

Die Funktionen `student_init()` und `student_finish()` am Ende der Datei
bleiben leer, dürfen aber nicht gelöscht werden; nur die Zusatzaufgabe
Level 4 nutzt `student_init()`. Die Zusatzaufgaben stehen im Laborblatt.
Ändern Sie die Engine nicht; sie bleibt bis zum Testat dieselbe. Das Paket
enthält keine Musterlösung.
