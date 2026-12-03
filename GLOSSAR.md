# Kursglossar

Dieses Glossar hält die in Informatik I (T4EIT1002) verwendeten Begriffe und ihre
Bedeutung fest. Es ergänzt die [Terminologieregeln](AGENTS.md#präzise-terminologie)
und gilt für Folien, Lernnotizen, Übungen, Laboranleitungen, Musterlösungen,
Quizfragen und Codeerläuterungen. Kurskontext, Sprache und Plattform stehen in
[README.md](README.md#kursrahmen-und-lernziele), die Terminplanung im
[Kursplan](KURSPLAN.md).

## Pflege im konkreten Kurs

- Dokumentieren Sie je Eintrag den bevorzugten Begriff, Bedeutung und Kontext,
  zulässige Synonyme bzw. englische Namen und gegebenenfalls die Zuordnung zu
  einem C-Sprachmittel.
- Die Spalte „Einführung“ nennt den geplanten Termin (T) bzw. Labortermin (L).
  Sobald Folien vorliegen, ergänzen Sie den Folientitel und eine geprüfte
  fachliche Fundstelle. Erfinden Sie keine bereits erfolgte Einführung oder
  Quellenangabe.
- Verwenden Sie die festgelegte Bezeichnung durchgängig. Erklären Sie benötigte
  abweichende Namen bei der Einführung und halten Sie ihre Zuordnung hier fest.
- Erhalten Sie tatsächliche Schlüsselwörter, Bibliotheksnamen und Bezeichner aus
  dem Starter-Kit. Ein Glossareintrag rechtfertigt keine pauschale Umbenennung
  von Code.

Die Gliederung des Vorjahres verwendet teils englische oder umgangssprachliche
Bezeichnungen, etwa in Termintiteln wie „Structs & Zeiger Teil II“. Diese Titel
bleiben erhalten; Folien und Übungen führen den bevorzugten Begriff ein und
ordnen den Titelbegriff zu.

Die Aussagen zur Sprachsemantik beziehen sich auf C nach ISO/IEC 9899 (Kursannahme
C17, siehe [Kursplan](KURSPLAN.md#sprach--und-plattformannahmen)). Fundstellen in
der zentralen Literatur werden ergänzt, sobald deren Auflage festgelegt ist.

## Rechneraufbau

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Von-Neumann-Architektur | Rechneraufbau aus Prozessor, Arbeitsspeicher, Ein-/Ausgabe und Bus; Befehle und Daten liegen binär codiert im selben Speicher | Von-Neumann-Rechner; von Neumann architecture | — | T1 |
| Prozessor | Steuerwerk, Rechenwerk und Register; führt Maschinenbefehle aus | CPU; central processing unit | — | T1 |
| Zentraleinheit | Prozessor, Arbeitsspeicher und Bus zusammen; alles zusätzlich Angeschlossene ist Peripherie. Nicht mit „central processing unit“ (nur der Prozessor) verwechseln | — | — | T1 |
| Rechenwerk | Teil des Prozessors für arithmetische und logische Operationen | ALU; arithmetic logic unit | — | T1 |
| Befehlszähler | Register mit der Adresse des nächsten Befehls; wird beim Holen erhöht | PC; program counter, instruction pointer | — | T1 |
| Befehlsregister | Register mit dem gerade bearbeiteten Befehl | IR; instruction register | — | T1 |
| Akkumulator | Arbeitsregister des Modellrechners für Rechenwerte | ACC; accumulator | — | T1 (Modellrechner) |
| Befehlszyklus | Holen, Decodieren, Ausführen eines Befehls, wiederholt bis zum Anhalten | fetch – decode – execute | — | T1 |
| Befehlssatz | Festlegung der Maschinenbefehle, Register und Datenformate einer Prozessorfamilie, z. B. x86-64, AArch64; Schnittstelle zwischen Hardware und Software | Befehlssatzarchitektur; ISA, instruction set architecture | — | T1 |
| Von-Neumann-Flaschenhals | Engpass durch den gemeinsamen Bus für Befehle und Daten | von Neumann bottleneck | — | T1 |

## Werkzeugkette und Programmaufbau

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Quelltext | Vom Menschen geschriebener Programmtext in Quelldateien und Header-Dateien | Quellcode; source code | `.c`, `.h` | T1 |
| Präprozessor | Textuelle Vorverarbeitung vor dem Übersetzen: Einfügen von Dateien, Ersetzen von Makros, bedingte Übersetzung | preprocessor | `#include`, `#define`, `#ifdef` | T1; Makros T10 |
| Compiler | Übersetzt eine Quelldatei nach der Vorverarbeitung in Assemblersprache bzw. Maschinencode; im weiteren Sinn das Steuerprogramm `gcc` für die ganze Werkzeugkette | Übersetzer | `gcc -S`, `gcc -c datei.c` | T1 |
| Linker | Verbindet Objektdateien und Bibliotheken zu einem ausführbaren Programm und löst Verweise auf Funktionen und globale Variablen auf | Binder | Von `gcc` beim Erzeugen des Programms aufgerufen | T1, L1 |
| Header-Datei | Datei mit Deklarationen (Prototypen, Typen, `extern`-Deklarationen), die mehrere Quelldateien einbinden; bildet die Schnittstelle eines Moduls | Header; header file | `#include "datei.h"` | T1 (Grundidee), T5 |
| Maschinencode | Bitmuster der Maschinenbefehle, die ein Prozessor direkt ausführt; die Gesamtheit dieser Befehle heißt Maschinensprache, ein Programm daraus Maschinenprogramm | machine code | — | T1 |
| Assembler | Übersetzt Assemblersprache in Maschinencode und legt ihn in einer Objektdatei ab | assembler | `gcc -c` (über `.s`) | T1 |
| Objektdatei | Maschinencode einer Quelldatei mit noch offenen Verweisen; nicht startbar | object file | `.o` (Windows auch `.obj`) | T1 |
| Ausführbare Datei | Vom Linker erzeugte, startbare Datei im Format des Betriebssystems (PE, ELF, Mach-O) | Programm; executable | `gcc … -o lander` | T1 |
| Übersetzen und Binden | Gesamter Weg vom Quelltext zur ausführbaren Datei; umgangssprachlich oft „kompilieren“ genannt | kompilieren und linken; build | `gcc datei.c -o programm` | T1 |
| Bibliothek | Sammlung fertig übersetzter Funktionen; statisch in die ausführbare Datei kopiert oder dynamisch beim Start geladen | library; statisch `.a` (Microsoft: `.lib`), dynamisch `.so`/`.dll`/`.dylib` | C-Standardbibliothek, `-lm` | T1 |
| Lader | Teil des Betriebssystems, der eine ausführbare Datei in den Speicher bringt, dynamische Bibliotheken nachlädt und das Programm startet | loader | — | T1 |
| Startroutine | Code der C-Laufzeitbibliothek, der nach dem Laden ausgeführt wird und `main` aufruft; nicht zu verwechseln mit dem Startcode-Paket eines Labors | startup code, C runtime start-up | `main` | T1 |
| Interpreter | Führt ein Programm zur Laufzeit aus, ohne vorab eine eigenständige ausführbare Datei zu erzeugen | interpreter | — (z. B. Python) | T1 |
| Cross-Compiler | Compiler, der Code für einen anderen Befehlssatz oder ein anderes Betriebssystem erzeugt als das, auf dem er läuft | cross compiler | z. B. `aarch64-linux-gnu-gcc` | T1 |

## Daten und Speicher

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Datentyp | Legt Wertebereich, Darstellung und zulässige Operationen eines Werts fest. Die Breite von `int` ist implementierungsabhängig. | data type | `int`, `double`, `char`, `uint8_t` | T2 |
| Array | Zusammenhängende Folge von Elementen gleichen Typs, Zugriff über Index 0 bis $n-1$ ohne automatische Grenzprüfung | Feld; array | `double hoehe[7];` | T6 |
| String | `char`-Array, dessen Zeichenfolge mit dem Nullzeichen `'\0'` endet; für $n$ Zeichen sind $n+1$ Elemente nötig | Zeichenkette; string | `char status[16];` | T6 |
| Struktur | Zusammengesetzter Datentyp aus benannten Komponenten, auch verschiedenen Typs | Struct (Termintitel der Gliederung), Verbundtyp; structure | `struct`, Zugriff mit `.` bzw. `->` | T8; vorgegebener Typ `Point` bereits in L6 |
| Aufzählungstyp | Typ mit benannten ganzzahligen Konstanten, im Kurs vor allem für Zustände | Enum; enumeration | `enum` | T8 |
| Undefiniertes Verhalten | Verhalten, für das der C-Standard keine Anforderungen stellt; das Ergebnis ist nicht vorhersagbar, und kein Compilerlauf belegt ein „richtiges“ Ergebnis | undefined behavior | Indexüberschreitung, Überlauf bei vorzeichenbehafteten Ganzzahlen | T2, T6 |

## Funktionen, Zeiger und Parameterübergabe

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Gültigkeitsbereich | Bereich des Quelltexts, in dem ein Name sichtbar ist; von der Lebensdauer zu unterscheiden | Sichtbarkeit; scope | Block (lokal), Datei (global) | T5 |
| Lebensdauer | Zeitraum der Programmausführung, in dem ein Objekt Speicher belegt | lifetime; storage duration | automatisch (lokal), statisch (global, `static`) | T5 |
| Stack-Frame | Speicherbereich auf dem Aufrufstapel für einen Funktionsaufruf mit Parametern, lokalen Variablen und Rücksprunginformation. Übliches Implementierungsmodell; der C-Standard schreibt keinen Stapel vor. Vom Stapel als Datenstruktur zu unterscheiden. | Aufrufrahmen; stack frame | — | T5 |
| Zeiger | Variable, deren Wert die Adresse eines Objekts ist | Pointer | `double *p = &v;` | T7; als Vorgabe `*out_power` bereits in L1 |
| Adressoperator | Einstelliger Operator, der die Adresse eines Objekts liefert. Zweistellig ist `&` das bitweise UND. | address-of operator | `&v` | T7 |
| Dereferenzierung | Zugriff auf das Objekt, auf das ein Zeiger verweist. In einer Deklaration kennzeichnet `*` einen Zeigertyp, zweistellig die Multiplikation. | Indirektion; dereference | `*p` | T7 |
| Wertübergabe | Der Parameter erhält eine Kopie des Arguments; Änderungen am Parameter wirken nicht auf den Aufrufer. In C die einzige Übergabeart. | Call-by-Value | `void f(int x)` | T5 |
| Referenzübergabe | Die Funktion greift auf das Objekt des Aufrufers zu. In C nachgebildet, indem die Adresse als Wert übergeben und dereferenziert wird; C++ kennt zusätzlich Referenzparameter. | Call-by-Reference (Gliederung, Termin 7) | C: `void f(int *x)`; C++: `void f(int &x)` | T7 |

## Steuerung und Projekt „Mars Lander“

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Zustandsautomat | Modell mit endlich vielen Zuständen, festgelegtem Anfangszustand und Übergängen bei Ereignissen bzw. Bedingungen. Dasselbe Konzept beschreibt in Digitaltechnik Schaltwerke. | State Machine; endlicher Automat | `enum` und `switch` | T8, L8 |
| Zweipunktregler | Regler mit nur zwei Stellwerten, etwa Schub aus oder Vollgas | Bang-Bang-Regler (Gliederung); on-off controller | `if`/`else` | T3, L3 |
| Hysterese | Schaltverhalten mit zwei Schwellwerten: Im Bereich zwischen ihnen hängt der Ausgang vom bisherigen Schaltzustand ab. Verhindert das Flattern eines Zweipunktreglers. Mit „Hysterese-Problemen“ meint die Gliederung in Labor 3 das Flattern ohne Hysterese. | hysteresis | gespeicherter Zustand und zwei Vergleiche | T3, L3 |
| Simulationsschleife | Beabsichtigte Endlosschleife, die die Simulation Zeitschritt für Zeitschritt fortschreibt; von inneren Berechnungsschleifen zu unterscheiden | Game Loop (Gliederung); Hauptschleife | Schleife in `run_simulation` (`mars_lander_engine.c`) | T4 |
| Schubstufe | Stellwert 0 bis 5 der Steuerung; Stufe $p$ beschleunigt die Sonde mit $p\,\mathrm{m/s^2}$ in Richtung ihrer Längsachse und verbraucht $p$ Liter Treibstoff pro Sekunde | Schub; power | `*out_power` | L1 |

## Qualität und Ausblick

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Bitoperator | Verknüpft bzw. verschiebt die einzelnen Bits ganzzahliger Operanden; von den logischen Operatoren UND (`&&`), ODER und NICHT (`!`) zu unterscheiden, die Wahrheitswerte verknüpfen | bitwise operator | UND `&`, ODER, XOR `^`, Komplement `~`, Schieben `<<` und `>>` | T10 |
| Testen | Ausführen eines Programms mit festgelegten Eingaben und erwarteten Ergebnissen, um Fehler zu finden | test | — | T10; Integrationstest L10 |
| Randwertanalyse | Auswahl von Testfällen an und neben den Grenzen zulässiger Eingaben, etwa leerer Tank | boundary value analysis | — | T10 |
| Debugging | Eingrenzen und Beheben der Ursache eines gefundenen Fehlers, etwa mit Ausgaben („Logging“) oder schrittweiser Ausführung | Fehlersuche | `printf`-Ausgaben, Debugger | L2 (Logging), T10 |
| Kapselung | Daten sind nur über definierte Methoden zugänglich, die gültige Zustände (Invarianten) sichern | encapsulation | C++: `class` mit `private` und `public` | T11 |

In den Tabellen sind die Operatorzeichen für bitweises und logisches ODER nicht
als Code gesetzt, weil der senkrechte Strich in Markdown-Tabellen als
Spaltentrenner gilt: Das bitweise ODER ist `|`, das logische ODER `||`.
