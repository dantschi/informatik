# Kursglossar

Dieses Glossar hält die in Informatik I (T4EIT1002) verwendeten Begriffe und ihre
Bedeutung fest. Es ergänzt die [Terminologieregeln](AGENTS.md#präzise-terminologie)
und gilt für Folien, Lernnotizen, Übungen, Laboranleitungen, Musterlösungen,
Quizfragen und Codeerläuterungen. Kurskontext, Sprache und Plattform stehen in
[README.md](README.md), Lernziele und Terminplanung im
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
| Modul | Zusammengehörige Funktionen in einer Quelldatei mit eigener Header-Datei als Schnittstelle | module | `lander_physik.c` mit `lander_physik.h` | T5, L5 |
| Include-Guard | Präprozessor-Rahmen aus `#ifndef`, `#define` und `#endif`, der verhindert, dass ein Header in derselben Übersetzungseinheit zweimal verarbeitet wird; schützt nicht vor doppelten Definitionen in verschiedenen Dateien | header guard | `#ifndef LANDER_PHYSIK_H` | T5 |
| Übersetzungseinheit | Eine Quelldatei mit allen per `#include` eingefügten Texten, wie sie der Compiler nach dem Präprozessor sieht | translation unit | `gcc -E datei.c` | T5 |
| Deklaration mit `extern` | Macht eine globale Variable aus einer anderen Datei bekannt, ohne Speicher anzulegen; die Definition steht genau einmal in einer `.c`-Datei | extern declaration | `extern Point terrain[];` | T5, L6 |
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
| Bit | Kleinste Informationseinheit mit den Werten 0 und 1; jeder Wert im Speicher ist ein Bitmuster, dessen Bedeutung erst der Datentyp festlegt | binary digit | — | T2 |
| Byte | Kleinste adressierbare Speichereinheit, auf allen Kursplattformen 8 Bit | — | `sizeof` liefert Größen in Byte | T2 |
| Stellenwertsystem | Zahldarstellung, in der jede Ziffer mit einer Potenz der Basis $B$ gewichtet wird | Positionssystem; positional notation | — | T2 |
| Dualsystem | Stellenwertsystem zur Basis 2 mit den Ziffern 0 und 1; Stellen nach dem Komma haben die Gewichte $2^{-1}, 2^{-2}, \ldots$ | Binärsystem; binary | Literal `0b…` erst ab C23 bzw. als GCC-Erweiterung, im Kurs nicht verwendet | Digitaltechnik T1; hier T2 (Wiederholung) |
| Divisionsrestverfahren | Umrechnung einer ganzen Dezimalzahl in eine andere Basis durch wiederholte Ganzzahldivision; die Reste ergeben die Ziffern, der erste Rest ist die niederwertigste Stelle. Bezeichnung wie in der Digitaltechnik | Restwertmethode | — | Digitaltechnik T1; hier T2 |
| Multiplikationsverfahren | Umrechnung eines dezimalen Nachkommateils ins Dualsystem: wiederholt mit 2 multiplizieren, die Vorkommastelle als nächste Dualstelle notieren und mit dem Rest fortfahren; die Stellen werden in der Reihenfolge ihrer Entstehung gelesen. Bezeichnung wie in der Digitaltechnik | — | — | Digitaltechnik T1 (Ausblick); hier T2 |
| Hexadezimalsystem | Stellenwertsystem zur Basis 16 mit den Ziffern 0–9 und A–F; eine Ziffer entspricht vier Bit | Sedezimalsystem, „hex“; hexadecimal | Literal `0xB2`, Ausgabe mit `%x` bzw. `%X` | Digitaltechnik T1; hier T2 (Wiederholung, Literale in C) |
| Zweierkomplement | Darstellung negativer ganzer Zahlen: alle Bits invertieren und 1 addieren; das höchstwertige Bit hat das Gewicht $-2^{n-1}$. Für C17 Kursannahme, ab C23 vorgeschrieben | two's complement | `signed char`, `short`, `int` | Digitaltechnik T2 (mit Addition und Überlaufbits); hier T2 (Deutung durch den Datentyp) |
| Bitmaske | Bitmuster mit Einsen genau an den Bits, die gelesen, geprüft, gesetzt oder gelöscht werden sollen; die Maske für Bit $n$ hat den Wert $2^n$. Bits werden ab 0 beim niederwertigsten Bit nummeriert | Maske; bit mask | `0x08` für Bit 3; Bitoperatoren wie UND `&` und Komplement `~` ab T10 | T10 |
| Datentyp | Legt Wertebereich, Darstellung und zulässige Operationen eines Werts fest. Die Breite von `int` ist implementierungsabhängig. | data type | `int`, `double`, `char`, `uint8_t` | T2 |
| Variable | Benannter Speicherplatz mit festem Datentyp, dessen Wert sich zur Laufzeit ändern kann | variable | `double hoehe = 2700.0;` | T2 |
| Deklaration | Führt einen Bezeichner mit seinem Typ ein; eine Variablendeklaration im Block legt im Kurs zugleich den Speicherplatz an (Definition) | declaration | `int stufe;` | T2 |
| Initialisierung | Erster Wert, den eine Variable bei ihrer Definition erhält; von der späteren Zuweisung zu unterscheiden. Lokale Variablen ohne Initialisierung haben einen unbestimmten Wert. Ausnahme im Sprachgebrauch: Der erste Teil eines `for`-Kopfs heißt auch dann Initialisierung, wenn er nur zuweist (`i = 0`) | initialization | `int stufe = 0;` | T2; `for`-Kopf T4 |
| Bezeichner | Name einer Variablen, Funktion oder eines Typs; Groß- und Kleinschreibung werden unterschieden | Name; identifier | `hoehe`, `boden_y` | T2 |
| Literal | Wert, der unmittelbar im Quelltext steht | Konstante (im C-Standard: constant); literal | `178`, `0xB2`, `2.5`, `'A'` | T2 |
| Wertebereich | Menge der Werte, die ein Datentyp darstellen kann | range | `INT_MIN`, `INT_MAX` aus `<limits.h>` | T2 |
| Überlauf | Ergebnis liegt außerhalb des Wertebereichs. Bei vorzeichenbehafteten Ganzzahlen (`int`, `long`) undefiniertes Verhalten, bei vorzeichenlosen Rechnung modulo $2^n$. Bei `signed char` und `short` wird zunächst in `int` gerechnet; erst die Rückwandlung eines zu großen Werts ist implementierungsabhängig. In der Digitaltechnik bezeichnet Überlauf (Flag $V$) die Bereichsüberschreitung im Zweierkomplement bei Addition oder Subtraktion, getrennt vom Übertrag ($C$) | overflow | `INT_MAX + 1` | T2 |
| Gleitkommazahl | Zahl in der Form $(-1)^s \cdot m \cdot 2^e$ mit Vorzeichen $s$, Mantisse $m$ (im Standard: Signifikand, significand) und Exponent $e$; normalisiert gilt $1 \le m < 2$. Im Kurs nach IEEE 754; viele Dezimalbrüche wie 0,1 sind nur näherungsweise darstellbar. Nicht Gegenstand der Digitaltechnik | Fließkommazahl; floating-point number | `double` (64 Bit), `float` (32 Bit) | T2 |
| Exponentenfeld | Teil einer Gleitkommazahl nach IEEE 754, der den Exponenten $e$ verschoben speichert: 8 Bit mit $e + 127$ bei `float`, 11 Bit mit $e + 1023$ bei `double`. Nur Nullen oder nur Einsen kennzeichnen Sonderfälle wie Null, unendlich und NaN | Biased Exponent, Charakteristik; exponent field | — | T2 |
| Mantissenfeld | Teil einer Gleitkommazahl nach IEEE 754 mit den Nachkommabits der normalisierten Mantisse, 23 Bit bei `float`, 52 Bit bei `double`; die führende 1 wird nicht gespeichert | trailing significand field (IEEE 754-2019); fraction field | — | T2 |
| Array | Zusammenhängende Folge von Elementen gleichen Typs, Zugriff über Index 0 bis $n-1$ ohne automatische Grenzprüfung. Im Kurs nicht „Feld“, um Verwechslungen mit Feldbreite und Telemetriefeld zu vermeiden. Die Anzahl der Elemente heißt nicht „Länge“; „Größe“ meint den Speicherbedarf in Byte (`sizeof`) | Feld; array | `double hoehe[9];` | T6 (Folie „Ein Array anlegen“) |
| String | `char`-Array, dessen Zeichenfolge mit dem Nullzeichen `'\0'` endet; für $n$ Zeichen sind $n+1$ Elemente nötig. Länge: Zahl der Zeichen vor dem Nullzeichen (`strlen`); Größe des Arrays: `sizeof` | Zeichenkette; string | `char status[16];` | T6 |
| Index | Nummer eines Array-Elements; gibt den Abstand vom Anfang in Elementen an, daher 0 bis $n-1$. Adresse des Elements: Startadresse plus Index mal Elementgröße | subscript, index | `hoehe[i]` | T6 (Folie „Ein Array im Speicher“) |
| Grenzprüfung | Vergleich eines Index mit den Grenzen 0 und $n-1$ vor dem Zugriff; in C Aufgabe des Programms, weil die Sprache nicht prüft | bounds checking | `if (i >= 0 && i < n)` | T6 |
| Pufferüberlauf | Schreibzugriff über das Ende eines Arrays hinaus, das Daten zwischenspeichert (Puffer); undefiniertes Verhalten und häufige Sicherheitslücke | buffer overflow | `sprintf` ohne Größenangabe | T6 |
| Nullzeichen | Zeichen mit dem Code 0, das das Ende eines Strings markiert; nicht die Ziffer `'0'` (Code 48) | Endzeichen, Nullterminator; null character | `'\0'` | T6 |
| Stringliteral | Text in doppelten Anführungszeichen im Quelltext; der Compiler fügt das Nullzeichen an | string literal | `"Mars"` belegt 5 Byte | T6 |
| Struktur | Zusammengesetzter Datentyp aus benannten Komponenten, auch verschiedenen Typs | Struct (Termintitel der Gliederung), Verbundtyp; structure | `struct`, Zugriff mit `.` bzw. `->` | T8; vorgegebener Typ `Point` bereits in L6 |
| Aufzählungstyp | Typ mit benannten ganzzahligen Konstanten, im Kurs vor allem für Zustände | Enum; enumeration | `enum` | T8 |
| Komponente | Benannter Bestandteil einer Struktur mit eigenem Typ | Member; Element (nur in Zitaten, sonst für Arrays reserviert) | `s.fuel`, `p->fuel` | T8 |
| Punktoperator | Zugriff auf eine Komponente einer Strukturvariablen | dot operator | `a.fuel`, `terrain[i].y` | T8; Zugriff `terrain[i].y` bereits L6 |
| Initialisierung mit Komponentennamen | Initialisierung einer Struktur, bei der jede Komponente mit Namen genannt wird; nicht genannte Komponenten werden 0 | designated initializer | `{.y = 2000.0, .fuel = 1500}` | T8 |
| Pfeiloperator | Zugriff auf eine Komponente über einen Zeiger auf eine Struktur; `p->x` ist `(*p).x` | arrow operator | `->` | T8 |
| Füllbyte | Ungenutztes Byte, das der Compiler zur Ausrichtung zwischen oder hinter Komponenten einer Struktur einfügt | Padding; Ausrichtung = alignment | `sizeof` statt Addition der Komponentengrößen | T8 |
| Undefiniertes Verhalten | Verhalten, für das der C-Standard keine Anforderungen stellt; das Ergebnis ist nicht vorhersagbar, und kein Compilerlauf belegt ein „richtiges“ Ergebnis | undefined behavior | Indexüberschreitung, Überlauf bei vorzeichenbehafteten Ganzzahlen | T2, T6 |

## Ausdrücke, Bedingungen und Verzweigungen, Ein- und Ausgabe

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Ausdruck | Verknüpfung von Operanden durch Operatoren, die einen Wert mit einem Typ liefert | expression | `strecke / zeit` | T2 |
| Operator | Zeichen für eine Verknüpfung; einstellig (Vorzeichen, Cast) oder zweistellig (`+`, `-`, `*`, `/`, `%`, `=`) | operator | Vorrang und Assoziativität laut Vorrangtabelle | T2 |
| Vorrang | Legt fest, welcher Operator stärker bindet, wenn verschiedene Operatoren ohne Klammern nebeneinanderstehen; bestimmt die Klammerung, nicht die zeitliche Reihenfolge der Operandenauswertung | Priorität, Rangfolge; precedence | `2 + 3 * 4` bedeutet `2 + (3 * 4)` | T2 |
| Assoziativität | Richtung, in der Operatoren gleichen Vorrangs zusammengefasst werden; arithmetische Operatoren von links nach rechts, Zuweisungen von rechts nach links | associativity | `10 - 4 - 3` bedeutet `(10 - 4) - 3` | T2 |
| Zuweisung | Berechnet zuerst den Ausdruck rechts und speichert das Ergebnis dann in der Variablen links; kein mathematisches Gleichheitszeichen | assignment | `h = h - 10.0;`, `h -= 10.0;` | T2 |
| Ganzzahldivision | Division zweier ganzzahliger Operanden; der Nachkommaanteil wird in Richtung 0 abgeschnitten | integer division | `7 / 2` ergibt 3, `-17 / 5` ergibt −3 | T2 |
| Restoperator | Rest der Ganzzahldivision; für `b ≠ 0` (und darstellbares `a / b`) gilt `(a / b) * b + a % b == a`, ein Rest ungleich 0 hat das Vorzeichen des Dividenden | Modulo-Operator (umgangssprachlich); remainder operator | `-17 % 5` ergibt −2 | T2 |
| Implizite Umwandlung | Vom Compiler selbstständig ausgeführte Typumwandlung: in gemischten Ausdrücken zum größeren Typ (`int` → `double`), bei der Zuweisung in den Typ der Zielvariablen, nach `int` unter Abschneiden der Nachkommastellen | implicit conversion; die Umwandlungen in gemischten Ausdrücken heißen im Standard „übliche arithmetische Umwandlungen“ (usual arithmetic conversions) und sind ein Teilfall | `double v = 7 / 2;` ergibt 3.0 | T2 |
| Cast | Explizite Typumwandlung durch den Zieltyp in runden Klammern; einstelliger Operator, der nur den Wert für diesen Ausdruck umwandelt | explizite Typumwandlung, Typumwandlungsoperator; cast | `(double)summe / n` | T2 |
| Escape-Sequenz | Folge aus Rückstrich und Zeichen für ein Zeichen, das sich nicht direkt in eine Zeichenkette schreiben lässt | escape sequence | `\n` Zeilenende, `\t` Tabulator, `\0` Nullzeichen | T1 (`\n`), T2 |
| Formatstring | Erstes Argument von `printf` bzw. `scanf`: gewöhnlicher Text und Umwandlungsangaben | Formatzeichenkette; format string | `"H = %7.1f m\n"` | T2 |
| Umwandlungsangabe | Platzhalter im Formatstring, beginnend mit `%`, der Typ und Darstellung eines Arguments festlegt; muss zum Typ des Arguments passen | Formatangabe, Formatelement; conversion specification | `%d`, `%f`, `%x`, `%c`; in `scanf` für `double` `%lf` | T2 |
| Standardfehlerausgabe | Zweiter Ausgabekanal eines Programms neben der Standardausgabe, für Fehlermeldungen und Protokolle; getrennt umleitbar mit `2>` | stderr; standard error | `fprintf(stderr, …)`, `./lander 2> blackbox.csv` | L8 |
| Feldbreite | Mindestanzahl der ausgegebenen Zeichen; kürzere Ausgaben werden links mit Leerzeichen aufgefüllt, längere nicht abgeschnitten | field width | `%7.1f`: Breite 7 | T2 |
| Genauigkeit | Bei `%f` die Anzahl der Nachkommastellen; gerundet wird nur die Darstellung, nicht der gespeicherte Wert | precision | `%.1f` | T2 |
| Rückgabewert | Wert, den eine Funktion an den Aufrufer zurückgibt. Bei `scanf` die Anzahl der erfolgreich eingelesenen Werte oder `EOF`; bei `main` der Status an das Betriebssystem | return value | `if (scanf("%lf", &h) != 1)` | T2; Funktionen T5 |
| Bedingung | Ausdruck, dessen Wert über eine Verzweigung oder Schleife entscheidet: 0 gilt als falsch, jeder andere Wert als wahr | condition | `if (vs < -20.0)` | T3 |
| Wahrheitswert | Ergebnis eines Vergleichs oder einer logischen Verknüpfung; in C vom Typ `int` mit 1 (wahr) oder 0 (falsch). Seit C99 auch Typ `bool` aus `<stdbool.h>` | boolescher Wert; truth value | `fuel > 100` ergibt 1 oder 0 | T3 |
| Vergleichsoperator | Operator, der zwei Werte vergleicht und einen Wahrheitswert liefert; `==` vergleicht, `=` weist zu | relationaler Operator bzw. Gleichheitsoperator; relational/equality operator | `<`, `<=`, `>`, `>=`, `==`, `!=` | T3 |
| Logischer Operator | Verknüpft bzw. verneint Wahrheitswerte: UND (`&&`), ODER und NICHT (`!`); von den Bitoperatoren zu unterscheiden | logical operator | `fuel > 0 && vs < -20.0` | T3 |
| Kurzschlussauswertung | UND und ODER werten den linken Operanden zuerst aus und den rechten nur, wenn das Ergebnis noch nicht feststeht; schützt etwa vor einer Division durch 0. Gilt nicht für `&` und das bitweise ODER | short-circuit evaluation | `n != 0 && summe / n > 50` | T3 |
| De-Morgan-Regeln | Verneinung einer UND-Verknüpfung ist das ODER der Verneinungen und umgekehrt; bei Vergleichen kehrt sich jeder Operator um (`<` zu `>=`), was für alle Zahlen außer NaN gilt. Boolesche Algebra in der Digitaltechnik | De Morgan's laws | `!(a && b)` gleichwertig `!a` ODER `!b` | Digitaltechnik T3; in Informatik I nicht eingeführt (Entscheidung vom 16.12.2026) |
| Verzweigung | Anweisung, die abhängig von einer Bedingung bzw. einem Wert einen von mehreren Programmteilen ausführt | Auswahl, Selektion; selection statement | `if`/`else`, `else if`, `switch` | T3 |
| Hängendes `else` | Ein `else` gehört zum nächsten vorangehenden `if` ohne `else`, unabhängig von der Einrückung; im Kurs deshalb immer geschweifte Klammern | dangling else | — | T3 |
| Durchfallen | In `switch` laufen ohne `break` die Anweisungen der folgenden Marken weiter; beabsichtigt nur bei aufeinanderfolgenden Marken ohne Anweisung | fall-through | `case 1: case 2:`; GCC-Warnung mit `-Wextra` | T3 |
| Schleife | Anweisung, die einen Rumpf wiederholt, solange eine Bedingung gilt; mit Verzweigung und Folge eine der drei Grundstrukturen | Wiederholung, Iteration; loop | `while`, `do`-`while`, `for` | T4 |
| Kopfgesteuerte Schleife | Prüft die Bedingung vor jedem Durchlauf und kann keinmal laufen | Wiederholung mit vorausgehender Prüfung (DIN 66261); pre-test loop | `while`, `for` | T4 |
| Fußgesteuerte Schleife | Prüft die Bedingung nach jedem Durchlauf und läuft mindestens einmal | Wiederholung mit nachfolgender Prüfung (DIN 66261); post-test loop | `do { … } while (…);` | T4 |
| Zählschleife | Kopfgesteuerte Schleife mit Startwert, Bedingung und Schritt eines Zählers im Schleifenkopf; in C meist mit `for` geschrieben, doch nicht jede `for`-Schleife zählt | – | `for (int i = 0; i < n; i++)` | T4 |
| Schleifenbedingung | Bedingung, unter der eine Schleife einen weiteren Durchlauf ausführt (Fortsetzungsbedingung); ihre Verneinung ist das Abbruchkriterium. Nicht „Abbruchbedingung“ nennen | Fortsetzungsbedingung | `while (fuel >= 4)` | T4 |
| Wertetabelle | Tabelle mit einer Zeile je Prüfung der Schleifenbedingung: Werte vor der Prüfung, Ergebnis, Werte nach dem Durchlauf; Werkzeug zum Verfolgen von Schleifen. Kurzform (T12): eine Zeile je Durchlauf mit den Werten danach, dazu Startzeile und letzte Prüfung | Ablauftabelle; trace table | — | T4 |
| Off-by-one-Fehler | Grenzfehler um eins: Eine Schleife läuft genau einmal zu oft oder zu selten, meist durch Verwechseln von `<` und `<=` oder des Startwerts; bei Arrays etwa `i <= n` über $n$ Elemente oder ein Nachbarvergleich bis `i < n` statt `i < n - 1` | Zaunpfahlfehler; off-by-one error | `for (i = 0; i <= n; i++)` | T4; Arrays T6, L6 |
| Abnehmende Größe | Ganzzahliger Ausdruck, der nicht negativ ist, solange die Schleife läuft, und in jedem Durchlauf um mindestens 1 sinkt; begründet die Terminierung | Variante; loop variant | — | T4 |
| Inkrement, Dekrement | Erhöhen bzw. Verringern um 1. Postfix (`i++`) liefert den alten, Präfix (`++i`) den neuen Wert. Im Kurs nur als eigene Anweisung oder im `for`-Kopf; `i = i++` ist undefiniert | increment, decrement | `++`, `--` | T4 |
| Berechnungsschleife | Schleife, die etwas ausrechnet und enden muss, ob sie vor dem Flug oder innerhalb eines Simulationsschritts läuft; Gegenstück zur Simulationsschleife. Nicht „innere Schleife“ nennen; das ist die innere Schleife einer Verschachtelung | – | Vorflugprognose in `student_init()`, vor der Simulationsschleife | T4, L4 |
| Vorflugprognose | Vorhersage, die die Steuerung einmal vor dem Flug in `student_init()` mit Berechnungsschleifen erstellt: ob der Treibstoff für 10 s Vollgas reicht, Brenndauer bei Vollgas, freier Fall bis zum Boden | Simulation in der Simulation (Umschreibung) | `student_init()` | T4 (angekündigt), L4 |
| Programmablaufplan | Grafische Darstellung eines Ablaufs mit Rechtecken (Anweisungen), Rauten (Entscheidungen) und Pfeilen; genormt in DIN 66001 | Flussdiagramm (Modulhandbuch); flowchart | — | T3 |
| Struktogramm | Grafische Darstellung strukturierter Abläufe aus Blöcken mit je einem Eingang und einem Ausgang; Verzweigung als Rechteck mit zwei Diagonalen, leerer Zweig ∅; genormt in DIN 66261 | Nassi-Shneiderman-Diagramm | `if`/`else`, `else if`; Schleifen ab T4 | T3, T4 |

## Funktionen, Zeiger und Parameterübergabe

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Funktion | Benannter Programmteil mit Parametern, Rumpf und gegebenenfalls Rückgabewert, der an mehreren Stellen aufgerufen werden kann | Unterprogramm; function | `double fallzeit(double h) { … }` | T5; Aufrufe ab T1 |
| Parameter | Variable im Kopf einer Funktion, die beim Aufruf eine Kopie des zugehörigen Arguments erhält; lebt wie eine lokale Variable einen Aufruf lang. Bei einem Array-Parameter wird nicht das Array kopiert, sondern nur die Angabe, wo es beginnt; die Funktion arbeitet auf dem Original (T6, Zeiger: T7) | formaler Parameter; parameter | `h` in `double fallzeit(double h)` | T5 |
| Argument | Wert bzw. Ausdruck, der beim Aufruf übergeben wird; Zuordnung zu den Parametern nach der Reihenfolge, nicht nach dem Namen | aktueller Parameter; argument | `100.0` in `fallzeit(100.0)` | T5 |
| Rückgabetyp | Typ des Werts, den eine Funktion mit `return` liefert; `void` bei Funktionen ohne Rückgabewert | return type | `double`, `void` | T5 |
| Spezifikation | Vertrag einer Funktion als Kommentar über der Funktion bzw. ihrem Prototyp: Parameter mit Bedeutung und Einheit, Rückgabewert mit Einheit, Vorbedingungen, Verhalten bei verletzter Vorbedingung | specification | Kommentar über dem Prototyp | T5, L5 |
| Vorbedingung | Bedingung an die Eingaben, die vor dem Aufruf erfüllt sein muss, damit die Funktion ein sinnvolles Ergebnis liefert | precondition | `h >= 0` | T5, L5 |
| Fehlerwert | Rückgabewert, den eine Funktion laut Spezifikation bei verletzter Vorbedingung liefert; muss sich von jedem gültigen Ergebnis unterscheiden | error value | `-1.0`; `EOF` bei `scanf` | T5, L5 |
| Funktionsdeklaration | Kopf einer Funktion mit Semikolon statt Rumpf; macht Name, Parametertypen und Rückgabetyp vor dem Aufruf bekannt; beliebig oft zulässig | Prototyp (Deklaration mit Parametertypen); function prototype | `double fallzeit(double h);` | T5; Grundidee T1 |
| Funktionsdefinition | Vollständige Funktion mit Rumpf; im ganzen Programm genau einmal | definition | `double fallzeit(double h) { … }` | T5; Grundidee T1 |
| Aufrufstapel | Speicherbereich, auf dem jeder Funktionsaufruf seinen Stack-Frame ablegt und nach `return` wieder entfernt; übliches Implementierungsmodell | call stack | — | T5 |
| Lokale Variable | In einer Funktion oder einem Block definierte Variable; nur dort sichtbar, lebt einen Aufruf bzw. Blockdurchlauf lang; ohne Initialisierung unbestimmter Wert | local variable | `double e = …;` im Rumpf | T5; Vorgriff T2 |
| Globale Variable | Außerhalb jeder Funktion definierte Variable; ab ihrer Definition in der Datei sichtbar, lebt den ganzen Programmlauf; ohne Initialisierung 0. Sparsam verwenden | global variable | `double flugzeit = 0.0;` | T5; Vorgriff L3 |
| Statische lokale Variable | Lokale Variable mit `static`: nur in ihrer Funktion sichtbar, lebt den ganzen Programmlauf, einmal initialisiert. Außerhalb von Funktionen verhindert `static`, dass andere Dateien den Namen erreichen (keine Bindung über Dateigrenzen) | static local variable | `static int n = 0;` | T5 |
| Verdeckung | Eine Variable eines inneren Gültigkeitsbereichs macht eine gleichnamige äußere Variable dort unerreichbar | shadowing | Parameter `n` verdeckt globales `n` | T5; beobachtet in L4 |
| Gültigkeitsbereich | Bereich des Quelltexts, in dem ein Name sichtbar ist; von der Lebensdauer zu unterscheiden | Sichtbarkeit; scope | Block (lokal), Datei (global) | T5; Vorgriff in L3 (Variable außerhalb der Funktion) und T4 (Zählvariable im `for`-Kopf, Variable im Rumpf einer `do`-`while`-Schleife) |
| Lebensdauer | Zeitraum der Programmausführung, in dem ein Objekt Speicher belegt | lifetime (bestimmt durch die Speicherdauer, storage duration) | automatisch (lokal), statisch (global, `static`) | T5; Vorgriff in L3 (Variable außerhalb der Funktion) |
| Stack-Frame | Speicherbereich auf dem Aufrufstapel für einen Funktionsaufruf mit Parametern, lokalen Variablen und Rücksprunginformation. Übliches Implementierungsmodell; der C-Standard schreibt keinen Stapel vor. Vom Stapel als Datenstruktur zu unterscheiden. | Frame; Aufrufrahmen; stack frame | — | T5 |
| Zeiger | Variable, deren Wert die Adresse eines Objekts ist | Pointer | `double *p = &v;` | T7; als Vorgabe `*out_power` bereits in L1 |
| Adressoperator | Einstelliger Operator, der die Adresse eines Objekts liefert. Zweistellig ist `&` das bitweise UND. | address-of operator | `&v` | T7; bei `scanf` bereits T2 |
| Dereferenzierung | Zugriff auf das Objekt, auf das ein Zeiger verweist. In einer Deklaration kennzeichnet `*` einen Zeigertyp, zweistellig die Multiplikation. | Indirektion; dereference | `*p` | T7 |
| Wertübergabe | Der Parameter erhält eine Kopie des Arguments; Änderungen am Parameter wirken nicht auf den Aufrufer. In C die einzige Übergabeart. | Call-by-Value | `void f(int x)` | T5 |
| Referenzübergabe | Die Funktion greift auf das Objekt des Aufrufers zu. In C nachgebildet, indem die Adresse als Wert übergeben und dereferenziert wird; C++ kennt zusätzlich Referenzparameter. | Call-by-Reference (Gliederung, Termin 7) | C: `void f(int *x)`; C++: `void f(int &x)` | T7 |
| Nullzeiger | Zeigerwert, der garantiert auf kein Objekt zeigt; darf verglichen, aber nicht dereferenziert werden | null pointer | `NULL` (aus `<stdio.h>` u. a.) | T7 |
| Ausgabeparameter | Zeigerparameter, über den eine Funktion ein Ergebnis in eine Variable des Aufrufers schreibt; oft zusammen mit einem Status als Rückgabewert. Abgrenzung: Eingabeparameter werden nur gelesen, Ein- und Ausgabeparameter (Zeiger) gelesen und geschrieben | output parameter, out-Parameter | `int *out_power`, `&stufe` bei `scanf` | T7; vorgegeben seit L1 |
| Speicherbild | Darstellung von Variablen mit Name, Adresse und Wert; ein Pfeil führt von einem Zeiger zu der Variablen, auf die er zeigt | memory diagram | — | T5 (Stack-Frames), T6, T7 |

## Steuerung und Projekt „Mars Lander“

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Zustandsautomat | Modell mit endlich vielen Zuständen, festgelegtem Anfangszustand und Übergängen bei Ereignissen bzw. Bedingungen. Dasselbe Konzept beschreibt in Digitaltechnik Schaltwerke. | State Machine; endlicher Automat | `enum` und `switch` | T8, L9 |
| Übergangstabelle | Tabelle mit einem Folgezustand für jede Kombination aus Zustand und Ereignis bzw. Bedingung; dient der Prüfung eines Automaten auf Vollständigkeit | Zustandsübergangstabelle; state transition table | — | T8 |
| Zustandsdiagramm | Grafische Darstellung eines Zustandsautomaten: Zustände als Knoten, Übergänge als beschriftete Pfeile, Anfangszustand durch einen Pfeil ohne Quelle | state diagram | — | T3 (Hysterese), T8 |
| Aktion | Was ein Automat in einem Zustand oder bei einem Übergang tut, etwa einen Stellwert setzen; hängt sie nur vom Zustand ab, spricht man vom Moore-, sonst vom Mealy-Automaten | action; Ausgabe | — | T8 |
| Zweipunktregler | Regler mit nur zwei Stellwerten, etwa Schub aus oder Vollgas; vergleicht eine Messgröße mit einem Schwellwert, mit Hysterese mit zwei | Bang-Bang-Regler (Gliederung); on-off controller | `if`/`else` | T3, L3 |
| Schwellwert | Grenzwert, bei dessen Über- bzw. Unterschreiten ein Regler schaltet. Mit Hysterese: Einschaltschwelle und Ausschaltschwelle | Schwelle; threshold | `vs < -30.0` | T3, L3 |
| Bremsweg | Weg in m, den die Sonde braucht, um mit Schubstufe $p$ von der Sinkgeschwindigkeit $v$ auf 0 abzubremsen: $v^2 / (2\,(p - g))$; nur für $p > g$ definiert (Stufen 4 und 5). Im Reiseflug waagerecht $v^2 / (2\,\lvert a_x \rvert)$ mit $\lvert a_x \rvert = p \sin\lvert\alpha\rvert$; dafür gilt `bremsweg` nicht | — | `bremsweg(v, stufe)` | L5; waagerecht L10 |
| Bremspunkt | Zeitpunkt bzw. Höhe, ab der der Regler bremst: Der Abstand über Grund unterschreitet den Bremsweg plus Sicherheitsabstand | — | — | L5 |
| Sicherheitsabstand | Zuschlag zum berechneten Bremsweg, der Modellfehler und die Schrittweite der Simulation abdeckt | Reserve | `100.0` m in Labor 5 | L5 |
| Flattern | Schnelles Hin- und Herschalten eines Zweipunktreglers, wenn der Messwert um einen einzelnen Schwellwert schwankt. Nicht zu verwechseln mit dem Prellen mechanischer Schalter | chattering | — | T3, L3 |
| Schaltzustand | Gespeicherter Stellwert eines Reglers mit Hysterese, der im Bereich zwischen den Schwellwerten erhalten bleibt; im Projekt die zuletzt gültige Schubstufe in `*out_power` | Zustand; state | `heizung`, `*out_power` | T3, L3 |
| Hysterese | Schaltverhalten mit zwei Schwellwerten: Im Bereich zwischen ihnen hängt der Ausgang vom bisherigen Schaltzustand ab. Verhindert das Flattern eines Zweipunktreglers. Mit „Hysterese-Problemen“ meint die Gliederung in Labor 3 das Flattern ohne Hysterese. | hysteresis | gespeicherter Zustand und zwei Vergleiche | T3, L3 |
| Simulationsschleife | Beabsichtigte Endlosschleife, die die Simulation Zeitschritt für Zeitschritt fortschreibt; von Berechnungsschleifen zu unterscheiden | Game Loop (Gliederung); Hauptschleife | Schleife in `run_simulation` (`mars_lander_engine.c`) | T4 |
| Vertikalgeschwindigkeit | Senkrechte Geschwindigkeitskomponente der Sonde, positiv nach oben; negative Werte bedeuten Sinken | vertical speed; „V-Speed“ in der Engine-Ausgabe | Parameter `vs` | L1, T2 |
| Sinkgeschwindigkeit | Betrag der Abwärtsbewegung, positiv nach unten: $v = -v_s$. Nur verwenden, wo dieses Vorzeichen ausdrücklich gemeint ist | – | `double v = 0.0 - vs;` | L2 |
| Schubstufe | Stellwert 0 bis 5 der Steuerung; Stufe $p$ beschleunigt die Sonde mit $p\,\mathrm{m/s^2}$ in Richtung ihrer Längsachse und verbraucht $p$ Liter Treibstoff pro Sekunde | Schub; power | `*out_power` | L1 |
| Telemetriezeile | Eine Ausgabezeile der Steuerung je Simulationsschritt mit festem Format; die Felder aus Labor 2 (Zeit, Höhe, Abstand, Vertikalgeschwindigkeit) stehen dauerhaft vorn, spätere Labore hängen Felder an (Schub L3, Reserve L3, Phase L9, Weite, Horizontalgeschwindigkeit, Neigung und Warnungen L10) | Telemetrie | `printf` in `student_control_logic` (L2 bis L7), `telemetrie_ausgeben` (ab L8) | L2 |
| Landezone | Ebener Abschnitt des Geländes, mindestens `LANDEZONE_MIN_BREITE` (500 m) breit, auf dem die Sonde aufsetzen darf; ab Labor 6 bestimmt die Steuerung sie selbst aus `terrain[]` | landing zone | `zone_links`, `zone_rechts`, `zone_hoehe` (L6 bis L8); `abschnitte[zone]` (ab L9) | Szenario 0 ab L1; Suche L6; nächstgelegene L9 |
| Ebener Abschnitt | Strecke zwischen zwei benachbarten Geländepunkten gleicher Höhe; Kandidat für eine Landezone | flat segment | `terrain[k].y == terrain[k + 1].y`; Typ `Abschnitt`, Array `abschnitte` (L9) | L6, L9 |
| Abstand über Grund | Höhe der Sonde über dem Boden darunter: bis Labor 5 über der festen Höhe der Landezone ($y - 100\,\mathrm{m}$), ab Labor 6 über der Geländehöhe an der Stelle $x$ | altitude above ground | `abstand_ueber_grund(y)` (L5), `y - gelaende_hoehe(terrain, terrain_points, x)` (L6) | L2, L5, L6 |
| Lineare Interpolation | Wert zwischen zwei Stützstellen auf ihrer Verbindungsgeraden: $y = y_1 + (y_2 - y_1)\,(x - x_1)/(x_2 - x_1)$ | linear interpolation | `gelaende_hoehe` | L6 |
| Aufholstand | Pflichtstand des vorherigen Labors im Startcode-Paket der Labore 3 bis 8, für den Fall, dass der eigene Stand unvollständig ist; der Normalfall ist die eigene Datei | — | `starter/student_control.c` | L3 |
| Schubrampe | Begrenzung der Änderung der Schubstufe auf höchstens eine Stufe je Simulationsschritt; Funktion mit Zeigerparameter auf die Stufe | ramp, rate limiter | `void schubrampe(int *stufe, int ziel)` | L7 |
| Analog-Digital-Umsetzer | Wandelt eine Spannung in einen ganzzahligen Rohwert um; bei $n$ Bit gibt es $2^n$ Stufen | ADU; Analog-Digital-Wandler; ADC | `int roh` von 0 bis 1023 bei 10 Bit | L7 |
| Ringpuffer | Array fester Größe, in das zyklisch geschrieben wird: Der Schreibindex läuft mit dem Restoperator wieder auf 0, die ältesten Einträge werden überschrieben; dazu die Anzahl gültiger Einträge | Ringspeicher; circular buffer, ring buffer | `puffer[schreib] = …; schreib = (schreib + 1) % N;` | L8 |
| Gleitender Mittelwert | Mittelwert der letzten $n$ Messwerte, mit jedem neuen Wert neu gebildet | moving average | Array mit Verschieben (L6) oder Ringpuffer (L11) | L6 (Zusatz), L11 (Zusatz) |
| Blackbox | Speicher der letzten 50 s eines Flugs als Ringpuffer aus Strukturen, nach dem Flug als CSV ausgegeben | Flugschreiber; flight recorder | `blackbox[500]` | L8 |
| Sondenzustand | Struktur mit den Messgrößen der Sonde zu einem Zeitpunkt (Zeit, Position, Geschwindigkeiten, Treibstoff, Abstand, Schub), ab Labor 9 mit einer Kopie der Phase für Telemetrie und Blackbox, ab Labor 10 mit Neigung und Warnungen; nicht zu verwechseln mit dem Zustand eines Zustandsautomaten, den die Zustandsvariable `phase` enthält | — | `Sondenzustand` in `steuerung.h` | L8, L9 |
| Phase | Zustand des Zustandsautomaten der Steuerung: Suche (`SEARCH`), Reiseflug (`CRUISE`) oder Landung (`LAND`); nicht zu verwechseln mit dem Typ `Flugphase` aus Labor 8, Zusatz Level 1. In Termin 8 heißt der Beispieltyp ebenfalls `Phase`, dort mit `FALLING`, `BRAKING`, `LANDING` | phase | Typ `Phase`, Zustandsvariable `phase`, `phase_name` | T8 (Beispiel), L9 |
| Neigung | Winkel der Sonde gegen die Senkrechte in Grad: negativ nach rechts, positiv nach links, 0 gerade. Der Schub wirkt in Richtung der Längsachse: $a_x = -p \sin\alpha$, $a_y = p \cos\alpha - g$ | Neigungswinkel; tilt angle | `*out_angle`, `sonde.neigung` | L10 |
| Reiseflug | Phase `CRUISE`: Flug zur gewählten Landezone bei annähernd gleicher Höhe, mit Beschleunigen und rechtzeitigem Bremsen | cruise | `reiseflug_neigung`, `reiseflug_stufe` | L9 (Platzhalter), L10 |
| Sollgeschwindigkeit | Geschwindigkeit, die eine Regelung im Augenblick anstrebt, etwa in Abhängigkeit von der Strecke zum Ziel; zu unterscheiden von der gemessenen Geschwindigkeit | target speed | `hs_soll` in der Musterlösung | L10 |
| Aufsetzpunkt | Stelle $x$, an der die Sonde den Boden erreicht; vorausberechnet aus Position, Horizontalgeschwindigkeit und Dauer des Sinkens | touchdown point | — | L10 |
| Abstimmparameter | Zahlenwert eines Regelverfahrens, den man durch Rechnung wählt und an Läufen anpasst; als symbolische Konstante mit Einheit und Begründung angelegt | tuning parameter | `NEIGUNG_REISE` | L10 |
| Statusregister | Register, in dem jedes Bit eine Ja/Nein-Aussage über den Zustand eines Geräts ist | status register | `uint8_t status` mit Bitmasken | L10; Register T10 |

## Algorithmen

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Algorithmus | Endliche Folge eindeutiger, ausführbarer Schritte, die eine Aufgabe löst; dazu gehören die Voraussetzungen, unter denen er funktioniert. Ein Programm ist ein Algorithmus in einer Programmiersprache | Verfahren; algorithm | — | T1; vertieft T9 |
| Lineare Suche | Vergleicht die Elemente der Reihe nach bis zum Treffer oder Ende; braucht keine Sortierung, $n$ Vergleiche im schlechtesten Fall | sequenzielle Suche; linear search | Ergebnis Index oder −1 | T9; Vorstufe T6, L6 |
| Binäre Suche | Halbiert den Suchbereich mit jedem Vergleich; Vorbedingung: sortierte Daten; höchstens $\lfloor \log_2 n \rfloor + 1$ Vergleiche | binary search | `while (l <= r)`, `m = l + (r - l) / 2` | T9 |
| Suchbereich | Teil des Arrays, in dem der gesuchte Wert noch stehen kann; bei der binären Suche die Indizes `l` bis `r` einschließlich | search range | `l`, `r` | T9 |
| Bubble Sort | Sortierverfahren, das benachbarte Elemente in falscher Reihenfolge tauscht; $\frac{n(n-1)}{2}$ Vergleiche ohne vorzeitigen Abbruch | — | zwei verschachtelte `for`-Schleifen | T9 |
| Durchlauf | Bei Sortierverfahren ein Gang der äußeren Schleife über den noch nicht sortierten Teil; bei Schleifen allgemein eine Ausführung des Rumpfs | pass; Iteration | — | T4, T9 |
| Schleifeninvariante | Aussage, die vor dem ersten und nach jedem Schleifendurchlauf gilt; dient der Begründung der Korrektheit | loop invariant | — | T9 |
| Terminierung | Eigenschaft, für jede zulässige Eingabe nach endlich vielen Schritten zu enden; bei Schleifen begründet mit einer abnehmenden Größe | termination | — | T1; abnehmende Größe T4; T9 |
| Aufwand | Anzahl der Schritte eines Verfahrens in Abhängigkeit von der Eingabegröße $n$; immer mit Kostenmodell und betrachtetem Fall angeben. Nicht gleichbedeutend mit gemessener Laufzeit | Komplexität; complexity, cost | — | T9 |
| Kostenmodell | Festlegung, was als ein Schritt zählt; im Kurs Vergleiche mit Elementen des Arrays, ein Durchlauf der binären Suche zählt als ein Vergleich | cost model | — | T9 |
| Schlechtester Fall | Eingabe, die für gegebenes $n$ den größten Aufwand verursacht; Gegenstück: bester Fall | worst case; best case | — | T9 |
| O-Notation | Obere Schranke für das Wachstum des Aufwands ohne konstante Faktoren und langsamer wachsende Terme; angegeben wird die kleinste passende Klasse, im Kurs $O(1)$, $O(\log n)$, $O(n)$, $O(n^2)$ | Landau-Notation; big O | — | T9 |
| Stapel | Datenstruktur, die den zuletzt abgelegten Wert zuerst wieder herausgibt (LIFO). Als Datenstruktur vom Aufrufstapel mit seinen Stack-Frames zu unterscheiden | stack; Kellerspeicher | Array mit Anzahl belegter Elemente | T9 (Übungsblatt); Aufrufstapel T5 |
| Queue | Datenstruktur, die den zuerst eingereihten Wert zuerst herausgibt (FIFO); meldet „voll“, statt wie der Ringpuffer der Blackbox zu überschreiben | Warteschlange; queue | Array mit Leseindex, Anzahl und Restoperator | T9 (Übungsblatt) |

## Qualität und Ausblick

| Bevorzugter Begriff | Bedeutung und Kontext | Zulässige Synonyme bzw. englisch | C-Bezug | Einführung |
|--------------------|----------------------|----------------------------------|---------|------------|
| Bitoperator | Verknüpft bzw. verschiebt die einzelnen Bits ganzzahliger Operanden; von den logischen Operatoren UND (`&&`), ODER und NICHT (`!`) zu unterscheiden, die Wahrheitswerte verknüpfen | bitwise operator | UND `&`, ODER, XOR `^`, Komplement `~`, Schieben `<<` und `>>` | T10 |
| Register (Hardware) | Speicherstelle, deren Bits mit der Hardware verbunden sind, etwa Ausgänge schalten oder Zustände melden. Im Kurs als gewöhnliche Variable nachgebildet; echte Peripherieregister können Nebenwirkungen haben. Zu unterscheiden vom Register des Prozessors (T1) | Arten: Steuerregister, Statusregister (siehe dort); hardware register | `uint8_t reg` | T7 (Ausblick), T10 |
| Typ fester Breite | Ganzzahltyp, dessen Name die Bitbreite nennt; für Bitmuster immer ohne Vorzeichen | fixed-width integer type | `uint8_t`, `uint16_t`, `uint32_t`, `int8_t` aus `<stdint.h>` | T10 |
| Bitfeld | Benachbarte Bits eines Werts, die zusammen eine kleine Zahl bilden; gelesen durch Schieben und Maskieren. Die gleichnamige C-Syntax in Strukturen verwendet der Kurs nicht | bit field | `(status >> 4) & 0x07` | T10 |
| Heraufstufung | Umwandlung kleiner Ganzzahltypen wie `uint8_t` und `char` in `int`, bevor C mit ihnen rechnet | integer promotion | `~a` hat den Typ `int` | T10 |
| Symbolische Konstante | Name, den der Präprozessor vor dem Übersetzen durch einen Text ersetzt; übliche Schreibweise in Großbuchstaben | Makro ohne Parameter; symbolic constant | `#define R_VOR 220` | T5 (Verwendung), T10 |
| Makro | Mit `#define` festgelegter Name, den der Präprozessor durch Text ersetzt; auch mit Parametern, dann werden jeder Parameter und der ganze Ausdruck eingeklammert. Für Berechnungen bevorzugt der Kurs Funktionen | macro | `#define QUADRAT(x) ((x) * (x))` | T10 |
| Übersetzungsfehler | Fehler, den Compiler oder Linker melden; es entsteht kein Programm | compile-time error, linker error | — | T1, T10 |
| Laufzeitfehler | Fehler, der erst bei der Ausführung auftritt, oft nur bei bestimmten Eingaben, etwa Division durch 0; das Verhalten kann undefiniert sein und unbemerkt bleiben | runtime error | — | T10 |
| Logikfehler | Das Programm wird übersetzt und läuft, liefert aber ein falsches Ergebnis; nur der Vergleich mit dem erwarteten Ergebnis deckt ihn auf | logic error | `>` statt `>=` | T10 |
| Testen | Ausführen eines Programms mit festgelegten Eingaben und erwarteten Ergebnissen, um Fehler zu finden; weist Fehler nach, aber keine Fehlerfreiheit | test | — | T10; Integrationstest L12 |
| Testfall | Festgelegte Eingabe mit erwartetem Ergebnis, etwa in einer Testfalltabelle; gewöhnliche Fälle, Randfälle und verletzte Vorbedingungen | Fall (Kurzform in L11); test case | `bremsweg(40, 5)` ≈ 620,6 m | T5, L5 |
| Testprotokoll | Liste von Testfällen mit Start, Rechnung und erwartetem Ergebnis (vor dem Lauf) sowie Urteil (nach dem Lauf); in Labor 11 kurz „Protokoll“. Nicht zu verwechseln mit dem KI-Protokoll des Entwurfs und mit gespeicherten Programmausgaben (Protokolldateien) | test log | `testprotokoll.txt` | L11 |
| Grenze (des Entwurfs) | Einordnung einer Abweichung im Testprotokoll: Der Code setzt den Entwurf richtig um, der Entwurf reicht für diesen Start nicht. Gegenstück zum Fehler, bei dem der Code vom Entwurf abweicht | — | Einträge `Grenze` und `Fehler` im Testprotokoll | L11 |
| Code-Review | Gegenseitiges Durchgehen von Quelltext: Eine Person erklärt ihren Code, die andere stellt Fragen dazu. Im Entwurf wird Code dabei nur gezeigt, nicht weitergegeben | code review | — | L11 |
| Testatgespräch | Gespräch von rund 5 min zum Entwurf: einen Flug erklären, die Stelle im Code zeigen, die Wirkung einer kleinen Änderung vorhersagen | — | — | L11, L12 |
| Testlauf | Integrationstest zu Beginn von Labor 12: automatisches Übersetzen und Fliegen aller abgegebenen Steuerungen mit derselben Startliste; stellt Ergebnisse fest und bewertet nicht | — | `tools/testat/testlauf.py` | L12 |
| Startliste | Liste der Startzustände für den Testlauf; bis dahin nicht veröffentlicht | — | JSON-Datei außerhalb des Repositorys | L12 |
| Highscore | Rangfolge der Steuerungen nach der Summe des Resttreibstoffs aller Landungen; gezeigt werden nur die ersten fünf Plätze; keine Bewertung | — | — | L12 |
| Unit-Test | Prüfung einer einzelnen Funktion durch Aufrufe mit festen Eingaben und Vergleich mit erwarteten Ergebnissen, bei Gleitkommawerten mit Toleranz | Modultest; unit test | Funktionen mit festen Werten aufrufen und mit Handrechnung vergleichen, ab L5 | T5, L5 |
| Kontrollausgabe | Vorübergehende Ausgabe von Zwischen- oder Funktionswerten mit `printf`, um ein Ergebnis mit einer Handrechnung oder erwarteten Ausgabe zu vergleichen; wird danach wieder entfernt oder mit `#ifdef DEBUG` abgeschaltet | Debug-Ausgabe; debug print | `printf` in `student_init()` | L5; `#ifdef DEBUG` T10 |
| Refactoring | Umbau der Struktur eines Programms, etwa durch Auslagern wiederholter Rechnungen in Funktionen oder Module, ohne sein Verhalten zu ändern; abgesichert durch Regressionstests | Umstrukturierung | — | T5, L5 |
| Regressionstest | Prüfung, dass sich nach einer Änderung, etwa einem Umbau in Funktionen, das bisherige Verhalten nicht verändert hat; etwa durch Vergleich der Ausgaben vor und nach dem Umbau; in Labor 11 über alle Fälle des Testprotokolls | regression test | `diff` bzw. `fc.exe` auf zwei Protokolldateien | L5 |
| Randwertanalyse | Auswahl von Testfällen an den Grenzen der Eingabebereiche: der letzte Wert vor und der erste nach jeder Grenze, dazu ein Wert aus der Mitte jedes Bereichs mit gleichem Verhalten (Äquivalenzklasse) | boundary value analysis | Testfalltabelle als Array von Strukturen | T3 (Name), T10, L11 |
| Debugging | Eingrenzen und Beheben der Ursache eines gefundenen Fehlers, etwa mit Ausgaben („Logging“) oder schrittweiser Ausführung | Fehlersuche | `printf`-Ausgaben, Debugger | L2 (Logging), T10 |
| Debugger | Werkzeug, das ein Programm an Haltepunkten anhält, schrittweise ausführt und Variablen anzeigt | debugger; Haltepunkt: breakpoint | Übersetzen mit `-g`; `gdb`, `lldb`, VS Code | T10 |
| Paritätsbit | Zusätzliches Bit, das die Anzahl der Einsen gerade (gerade Parität) oder ungerade macht; erkennt eine ungerade Anzahl gekippter Bits | parity bit | — | T10 (Übungsblatt) |
| Klasse | Typ, der Daten (Attribute) und die zugehörigen Funktionen (Methoden) zusammenfasst; Bauplan für Objekte. In C++ unterscheiden sich `class` und `struct` nur im voreingestellten Zugriffsrecht | class | C++: `class Netzgeraet { … };` | T11 |
| Objekt (OOP) | Exemplar einer Klasse mit eigenen Attributwerten; entspricht einer Strukturvariablen in C. Ohne den Zusatz OOP heißt in C jeder Speicherbereich, der einen Wert aufnehmen kann, Objekt, auch eine `int`-Variable (siehe Zeiger, Lebensdauer) | Instanz; object, instance | `Netzgeraet labor(30.0);` | T11 |
| Attribut | Wert, der zu einem Objekt gehört; in C heißt er Komponente einer Struktur | Datenelement; data member | `double u_soll;` in einer Klasse | T11 |
| Methode | Funktion, die zu einer Klasse gehört und mit den Attributen des Objekts arbeitet, für das sie aufgerufen wird; mit `const` hinter der Parameterliste ändert sie das Objekt nicht | Elementfunktion; member function; Getter und Setter: Methoden zum Lesen bzw. Setzen | `labor.einstellen(12.0)` | T11 |
| Konstruktor | Besondere Methode mit dem Namen der Klasse und ohne Rückgabetyp; läuft beim Anlegen jedes Objekts und stellt einen gültigen Anfangszustand her | constructor | `Netzgeraet(double hoechstwert)` | T11 |
| Invariante (Klasse) | Bedingung, die für ein Objekt nach dem Konstruktor und nach jedem Aufruf einer öffentlichen Methode gilt; verwandt mit der Schleifeninvariante (T9) | Klasseninvariante; class invariant | $0 \le u_\text{soll} \le u_\text{max}$ | T11 |
| Kapselung | Daten sind nur über definierte Methoden zugänglich, die gültige Zustände (Invarianten) sichern. In C durch Konvention, `static` im Modul oder einen unvollständigen Typ nachgebildet | encapsulation | C++: `class` mit `private` und `public` | T11 |
| Unvollständiger Typ | Strukturtyp, dessen Name im Header steht, dessen Komponenten aber nur die Quelldatei kennt; andere Dateien können nur Zeiger darauf verwenden | incomplete type; opaque type | `typedef struct Netzgeraet Netzgeraet;` | T11 |
| Vererbung | Beziehung „ist ein“ zwischen Klassen: Eine besondere Klasse übernimmt Attribute und Methoden einer allgemeinen | inheritance | — | T11 (nur Begriff) |
| Polymorphie | Derselbe Methodenaufruf führt je nach Klasse des Objekts verschiedenen Code aus | polymorphism | — | T11 (nur Begriff) |

In den Tabellen sind die Operatorzeichen für bitweises und logisches ODER nicht
als Code gesetzt, weil der senkrechte Strich in Markdown-Tabellen als
Spaltentrenner gilt: Das bitweise ODER ist `|`, das logische ODER `||`.
