# Testlauf im Testat (nur für Lehrende)

`testlauf.py` übersetzt alle abgegebenen Steuerungen mit der unveränderten
Engine aus `code/engine/`, fliegt jede mit denselben Startzuständen und
schreibt eine Übersicht mit Highscore sowie Telemetrie und Blackbox für die
Testatgespräche. Das Werkzeug stellt fest, was geschehen ist. Es vergibt
weder Note noch Punkte und kennt keine Bestehensgrenze.

Voraussetzungen: Python ab 3.9 (nur Standardbibliothek) und GCC oder Clang.

> **Vor dem ersten Einsatz lesen:** Das Werkzeug führt fremden Code mit den
> Rechten der aufrufenden Person aus, siehe
> [Sicherheit und Datenschutz](#sicherheit-und-datenschutz).

## Vorbereitung

1. **Abgaben:** ein Ordner mit einem Unterordner je Person, außerhalb des
   Repositorys. Der Ordnername ist die Kennung in allen Ausgaben. Verwenden
   Sie Pseudonyme, zufällig vergeben und nicht nach Kursliste oder
   Gesprächsreihenfolge; jede Person erfährt nur ihr eigenes.

   ```text
   abgaben/
     K47/student_control.c  steuerung.h  lander_physik.c  lander_physik.h
     K12/starter/student_control.c  ...
   ```

   Die vier Dateien liegen direkt im Ordner der Person oder in `starter/`.
   Liegen sie tiefer, werden sie nicht verwendet; das Ergebnis ist
   `datei_fehlt`, und ein Hinweis nennt den Fundort. Alle anderen Dateien
   bleiben unberücksichtigt, auch eine mitgelieferte Engine oder
   `mars_lander.h`; weicht eine davon vom Original ab, steht das in den
   Hinweisen.

2. **Startliste:** eine JSON-Datei, ebenfalls außerhalb des Repositorys.
   Vorlage für das Format ist `startzustaende_beispiel.json`; sie enthält nur
   die öffentlichen Szenarien 0 bis 5.

   ```json
   {
     "bezeichnung": "frei wählbar, steht in der Übersicht",
     "starts": [
       {"name": "Szenario 2", "szenario": 2},
       {"name": "Szenario 3, ausgeschrieben", "start_x": 5500, "start_hs": -30}
     ]
   }
   ```

   Erlaubt sind `name`, `szenario`, `start_x`, `start_y`, `start_hs`,
   `start_vs`, `treibstoff` und `wind`. Sie entsprechen den Optionen der
   Engine; Bedeutung und Wertebereiche stehen in
   [code/engine/README.md](../../code/engine/README.md#optionen). Eine Angabe
   zur Schwerkraft lehnt das Werkzeug ab, denn das Testat verwendet die
   Marsschwerkraft. Bevor die erste Steuerung fliegt, prüft ein Probelauf, ob
   die Engine jeden Start annimmt.

3. **Generalprobe:** das Werkzeug etwa eine Woche vorher auf dem vorgesehenen
   Rechner mit der Beispielliste und einer eigenen Steuerung aufrufen.

## Aufruf

```bash
python3 tools/testat/testlauf.py ~/testat/abgaben ~/testat/startzustaende_testat.json --ausgabe ~/testat/testat_ergebnis_1
```

Behalten Sie den Ordnernamen `abgaben` und die Namensanfänge `startzustaende`
und `testat_ergebnis` bei: Diese Namen schließt `.gitignore` überall aus.

Unter Windows: `py tools\testat\testlauf.py …` mit denselben Angaben in einer
Zeile, in einem Terminal, in dem `gcc` gefunden wird. Das Werkzeug ersetzt `~`
selbst durch den Benutzerordner.

| Option | Bedeutung | Standard |
|---|---|---|
| `--ausgabe ORDNER` | neuer Ergebnisordner; ein vorhandener wird nie überschrieben | `testat_ergebnis_<Zeitpunkt>` im aktuellen Ordner |
| `--nur KENNUNG` | nur diese Person prüfen, etwa für ein Gespräch in Labor 11; mehrfach möglich | alle |
| `--compiler NAME` | anderer Compiler, etwa `clang` | `gcc` |
| `--zeitgrenze S` | Zeitgrenze je Flug in Sekunden | 5 |
| `--ausgabegrenze MB` | höchste Ausgabemenge je Flug und Ausgabekanal | 5 |
| `--prozesse N` | so viele Personen gleichzeitig | Kerne − 1, höchstens 4 |

| Rückgabewert | Bedeutung |
|---:|---|
| 0 | Der Testlauf ist vollständig, auch wenn Steuerungen scheitern. |
| 2 | Aufruf, Ordnername, Startliste oder Compiler sind fehlerhaft; die Meldung nennt den Grund. |
| 130 | Mit Strg+C abgebrochen, spätestens nach einer Zeitgrenze; ein schon angelegter Ergebnisordner ist unvollständig. |

**Laufzeit:** 25 Personen mit den sechs Starts der Beispielliste brauchten
unter Linux mit GCC 13.3 und 3 Prozessen rund 2 s, mit 5 Endlosschleifen
darunter rund 1 min. Obergrenze der Flugzeit: Personen × Starts × Zeitgrenze /
Prozesse, bei diesen Zahlen gut 4 min. Mit `--zeitgrenze 1` dauerte der Lauf
mit den Endlosschleifen rund 15 s. Erproben Sie eine kleinere Zeitgrenze
vorher auf demselben Rechner.

## Ergebnisordner

| Datei | Inhalt |
|---|---|
| `uebersicht.html` | Person × Start, Highscore mit den Werten je Start, Hinweise, Startzustände; druckbar im Querformat. Nur für Lehrende |
| `highscore.html` | nur Rang, Kennung und Summe der ersten fünf Plätze; ohne Startzustände und Fehlversuche |
| `uebersicht.csv` | eine Zeile je Person und Start; Semikolon, Dezimalkomma, UTF-8 mit BOM |
| `personen/<Kennung>/compiler.txt` | Befehl und Meldungen des Compilers |
| `personen/<Kennung>/start_NN_telemetrie.txt` | Standardausgabe des Flugs |
| `personen/<Kennung>/start_NN_blackbox.csv` | Standardfehlerausgabe des Flugs, nach Kursvorgabe die Blackbox; leer und in Übersicht und CSV ohne Verweis, wenn das Programm vorher endet |

| Ergebnis | Bedeutung |
|---|---|
| `gelandet`, `absturz`, `signal_verloren`, `treibstoff_leer` | Ergebnis der Engine |
| `programmabbruch` | Programm abgestürzt oder mit einem Rückgabewert ungleich 0 beendet |
| `zeitueberschreitung`, `ausgabe_zu_gross` | an der Grenze abgebrochen |
| `kein_ergebnis` | keine gültige Ergebniszeile der Engine, etwa nach `exit(0)` in der Steuerung |
| `uebersetzungsfehler`, `datei_fehlt` | nicht geflogen |
| `nicht_geprueft` | Störung des Testlaufs selbst; mit `--nur` wiederholen |

**Highscore:** Je gelandetem Start zählt der Resttreibstoff in Litern, jeder
andere Ausgang zählt 0 l. Die Rangfolge richtet sich nach der Summe über alle
Starts; bei gleicher Summe ist der Rang gleich. Diese Definition ist ein
Vorschlag, der Kursplan legt nur die Frage „Wer landet mit dem meisten
Resttreibstoff?“ fest. Der Highscore ist keine Bewertung.

## Woher das Ergebnis stammt

Die Steuerung kann mit `printf` selbst eine Ergebniszeile ausgeben. Deshalb
bindet das Werkzeug ein eigenes Hauptprogramm ein, das die Engine aufruft und
erst nach deren Rückkehr eine Zufallszahl ausgibt. Gewertet wird nur die
Zeile unmittelbar davor. Der Quelltext der Engine bleibt unverändert; ihr
`main` erhält beim Übersetzen lediglich einen anderen Namen. Zusätzlich muss
der gemeldete Verbrauch zur Flugzeit und zur Änderung der
Vertikalgeschwindigkeit passen. Weitere Ergebniszeilen in der Ausgabe werden
nicht gewertet, aber in den Hinweisen gemeldet.

**Grenze:** Steuerung und Engine laufen im selben Prozess. Wer gezielt den
Speicher der Engine verändert oder Bibliotheksfunktionen durch eigene
ersetzt, kann das Ergebnis verfälschen, ohne dass der Testlauf es sicher
erkennt. Dagegen hilft nur der Blick in den Quelltext und das Gespräch.

Ergebnisse sind auf demselben Rechner wiederholbar. Zwischen Plattformen
können sie leicht abweichen; große Unterschiede zum Rechner der Studierenden
deuten auf undefiniertes Verhalten hin, etwa eine nicht initialisierte
Variable.

## Sicherheit und Datenschutz

- **Fremder Code:** Die Programme laufen mit den Rechten der aufrufenden
  Person. Sie können deren Dateien lesen und verändern und das Netz nutzen;
  die Grenzen des Werkzeugs fangen Fehler ab, keine Angriffe. Empfohlen ist
  eine virtuelle Maschine oder ein Container ohne Netz, mindestens ein eigenes
  Benutzerkonto ohne Zugriff auf persönliche Daten. Administratorrechte sind
  nur in einer virtuellen Maschine oder einem Container ohne Netz vertretbar.
- **Eingebaute Grenzen:** Zeit und Ausgabemenge auf allen Systemen; unter
  Linux und macOS zusätzlich Rechenzeit, Speicher, Größe geschriebener Dateien
  und Kindprozesse, soweit das System sie durchsetzt. Jeder Flug beginnt in
  einem leeren temporären Ordner, ohne Tastatureingabe und ohne Shell.
- **Abbruch:** Strg+C beendet alle Flüge und löscht die temporären Ordner,
  ebenso unter Linux und macOS `kill` und ein geschlossenes Terminal. Wird das
  Werkzeug hart beendet, etwa mit `kill -9`, bleibt im temporären Ordner des
  Systems ein Ordner `testlauf_…` mit Kopien der Abgaben liegen; bitte löschen.
- **Personendaten:** Pseudonyme als Ordnernamen verwenden und die Zuordnung
  getrennt aufbewahren. Namen können trotzdem in Kommentaren und Ausgaben
  stehen. Abgaben und Ergebnisse nach den Vorgaben der Hochschule aufbewahren
  und löschen.
- **Öffentliches Repository:** Startliste, Abgaben und Ergebnisordner gehören
  nicht hinein. `.gitignore` schließt in diesem Ordner alles außer den drei
  versionierten Dateien aus, dazu überall `startzustaende*.json`, `abgaben/`
  und `testat_ergebnis*/`. Andere Namen an anderen Orten erfasst die Regel
  nicht.
- **Highscore zeigen:** nur mit Pseudonymen und nur `highscore.html`. Die Seite
  endet nach Rang 5; das Fehlen einer Kennung sagt damit nichts aus, solange
  mindestens fünf Personen gelandet sind. Sind es weniger, verrät es, dass
  diese Person nie gelandet ist.

## Prüfstand

`tests/test_testat.py` prüft jedes Ergebnis der Tabelle mit kleinen
Steuerungen, die Störung nachgestellt. Ausgeführt ist das Werkzeug unter Linux
mit Python 3.12, GCC 13.3 und Clang 18, die Tests auch mit Python 3.11 und
3.13. Für Windows ist nur das eingebundene Hauptprogramm mit MinGW-GCC 13
übersetzt, nicht ausgeführt; macOS ist nicht geprüft.
