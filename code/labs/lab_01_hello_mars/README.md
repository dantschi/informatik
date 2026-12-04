# Labor 1: „Hello Mars“ und Werkzeugkette

Dieses Paket gehört zu Labor 1 der Vorlesung Informatik I (T4EIT1002). Die
vollständige Anleitung mit Installationsschritten steht im Laborblatt
„Labor 1: Hello Mars & Toolchain“ auf der Kurswebsite. Planen Sie für den
Labortermin 90 Minuten ein; die Installation erledigen Sie vorher.

## Inhalt

```text
lab_01_hello_mars/
  README.md                     diese Anleitung
  starter/hello.c               Hello-World-Programm zum Test der Installation
  starter/mars_lander.h         Schnittstelle zwischen Simulator und Steuerung
  starter/mars_lander_engine.c  Simulator ("Engine") v2.0 – nicht verändern
  starter/student_control.c     Ihre Steuerung – hier arbeiten Sie
  tests/pruefe_labor01.c        Selbsttest – nicht verändern
```

## Voraussetzungen

- C-Compiler GCC (unter macOS genügt der von den Command Line Tools
  bereitgestellte Befehl `gcc`); Sprachstandard C17
- Ein Terminal, etwa das integrierte Terminal von Visual Studio Code

Prüfen Sie die Installation mit `gcc --version`. Die Befehle unten verwenden
die Schreibweise für macOS und Linux (`./programm`). Unter Windows starten Sie
Programme in PowerShell mit `.\programm.exe`.

## Schritt 1: Hello World

Wechseln Sie im Terminal in den Ordner `starter` und übersetzen Sie:

```bash
cd lab_01_hello_mars/starter
gcc -std=c17 -Wall -Wextra hello.c -o hello
./hello
```

Erwartete Ausgabe: `Hello, World!`

## Schritt 2: Simulator übersetzen und starten

```bash
gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
./lander
```

Der Compiler soll ohne Meldungen durchlaufen. Ziehen Sie das Terminal vor dem Start möglichst groß (mindestens 28 Zeilen und 80 Spalten), sonst flackert die Animation. `-lm` bindet die
Mathematikbibliothek für `sin` und `cos` ein; unter Linux ist die Angabe
nötig, unter Windows und macOS schadet sie nicht. Im Ausgangszustand stürzt
die Sonde ab, weil `student_control.c` noch keinen Schub gibt. Der Flug
beginnt nach der Meldung „Startklar“ mit ENTER; nach dem Ende der Animation
beenden Sie das Programm ebenfalls mit ENTER.

Mit `./lander --ohne-animation` läuft dieselbe Simulation ohne Animation und
zeigt nur das Endergebnis. Weitere Optionen, etwa für eine andere
Schwerkraft, zeigt `./lander --hilfe`.

## Schritt 3: Ihre Aufgabe

Bearbeiten Sie ausschließlich `starter/student_control.c`. Beim Kommentar
`TODO Teil C` setzen Sie den Schub auf Vollgas (`*out_power = 5;`), speichern,
übersetzen neu und starten erneut. Schubstufe p beschleunigt die Sonde mit
p m/s² nach oben; die Fallbeschleunigung beträgt 3,711 m/s². Bei Vollgas
steigt die Sonde und verlässt den Bildschirm („MISSION FAILED: Signal
verloren!“) – für Labor 1 ist das ein Erfolg, denn der Absturz ist verhindert.
Die Funktionen `student_init()` und `student_finish()` am Ende der Datei
bleiben leer, dürfen aber nicht gelöscht werden; nur die Zusatzaufgabe
Level 4 nutzt `student_init()`. Die Zusatzaufgaben stehen im Laborblatt.

## Selbsttest

Aus dem Ordner `starter`:

```bash
gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor01.c student_control.c -o pruefe -lm
./pruefe
```

Im Ausgangszustand meldet der Test absichtlich einen offenen Punkt und endet
mit Rückgabewert 1:

```json
{"tests": 2, "failures": ["test_kein_absturz"], "errors": []}
```

`test_wertebereich` prüft, dass Ihre Stellwerte für den Startzustand im
zulässigen Bereich liegen (Schub 0 bis 5, Winkel −90 bis 90). `test_kein_absturz` startet die Simulation
ohne Animation und ist bestanden, wenn der Flug nicht mit einem Absturz endet.
Nach Teil C lautet die Ausgabe:

```json
{"tests": 2, "failures": [], "errors": []}
```

Gibt Ihre Steuerung selbst etwas aus (Zusatzaufgabe Level 4), steht das vor
dieser Zeile. Der Selbsttest prüft nur diese beiden Punkte; er ersetzt nicht die
Beobachtung der Animation und Ihre Erklärung im Labor. Ändern Sie weder den
Test noch die Engine; die Engine bleibt bis zum Testat dieselbe. Das Paket
enthält keine Musterlösung.
