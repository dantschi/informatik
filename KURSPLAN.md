# Kursplan Informatik I (T4EIT1002)

Planungsentwurf für Lehrende, Stand 01.12.2026. Die Kursstartseite ([README.md](README.md#kursübersicht)) zeigt die Terminfolge; die Lernziele stehen in diesem Dokument im Abschnitt [Prüfungsbezug](#prüfungsbezug). Dieses Dokument enthält die Verteilung der Themen auf 36 UE Vorlesung mit Übungen und 24 UE Labor sowie Ablauf, Lernziele, Einstiegsfragen, Übungen, Literatur- und Prüfungsbezug je Termin.

## Grundlagen der Planung

| Quelle bzw. Entscheidung | Inhalt | Status |
|--------------------------|--------|--------|
| Modulhandbuch T4EIT1002 „Informatik I“ (Computer Science I), Studienbereich Technik, Elektrotechnik und Informationstechnik, Studienrichtung Elektronik, DHBW Stuttgart | 1. Studienjahr, Moduldauer ein Semester; Lehrformen Vorlesung, Übung, Labor; kombinierte Prüfung (Entwurf 60 % und Klausur 40 %, benotet, Prüfungsumfang laut Prüfungsordnung); Workload 150 h (5 ECTS), davon Präsenz 60 h und Selbststudium 90 h; Qualifikationsziele, Inhalte, Laborbeschreibung, Literatur; Voraussetzungen: keine | Verbindliche Vorgabe; Fassung bzw. Stand im vorliegenden Auszug nicht angegeben |
| Angaben des Lehrenden | Von 60 Unterrichtseinheiten (UE) à 45 min entfallen 36 UE auf Vorlesung mit Übungsaufgaben und 24 UE auf das Labor mit praktischen Programmieraufgaben. Von der Gliederung des Vorjahres wird nicht abgewichen. Klausur: 60 min ohne Hilfsmittel. Das Labortestat (Entwurf, 60 % der Modulnote) ist eine Einzelleistung. Die Vorschläge zu den offenen Punkten der ersten Planungsfassung sind bestätigt (01.12.2026). | Verbindliche Vorgabe für diesen Kurs |
| Unterlagen des Vorjahres | Folien und Übungsaufgaben WS 25/26, Laboranweisung 1, häufige Fehlerquellen, Starter-Kit (`mars_lander.h`, `mars_lander_engine.c`, `student_control.c`) | Grundlage der Ausarbeitung; Inhalte aus Lehrbüchern für die Veröffentlichung als OER neu formuliert, Abbildungen neu erstellt |
| Gliederung des Vorjahres (Vorlesungsplan Informatik, Tabelle mit drei Blättern) | Blatt „Vorlesung“: 11 Termine „(3h)“ mit Themen, Inhalten, Bezug zum Projekt „Mars Lander“ und Kapiteln in Herold u. a. Blatt „Labor“: 10 Labortermine mit Aufgaben und didaktischem Ziel. Blatt „Labor_mit_Testat“: 10 Labortermine mit Projektphase und Testat. | Verbindliche Struktur; Themen, Inhalte und Reihenfolge unverändert übernommen |
| Zeitaufteilung, Wochenraster, Lernziele, Einstiegsfragen, Übungen, Selbststudium, Prüfungsbezug | Ausarbeitung in diesem Dokument | Didaktische Planung, anpassbar |

### Entscheidungen zur Umsetzung der Gliederung (bestätigt)

1. **Vorlesung:** Die Gliederung sieht 3 UE je Thema vor. Die elf Themen belegen damit unverändert 33 UE. Die verbleibenden 3 UE bilden Termin 12 „Wiederholung & Klausurvorbereitung“, weil die Klausur 40 % der Modulnote ausmacht. Dieser Termin ergänzt die Gliederung, ohne ihre Themen oder deren Reihenfolge zu verändern.
2. **Labor:** Grundlage ist das Blatt „Labor_mit_Testat“. Seine Projektphase mit Testat passt zur Prüfungsleistung „Entwurf“ (60 %). Die ausführlicheren Aufgabenbeschreibungen des Blatts „Labor“ werden übernommen, wo beide Blätter dieselbe Aufgabe beschreiben (Labor 1 bis 6). Die Zeigeraufgabe „Sanftes Aufsetzen“ aus Labor 7 des Blatts „Labor“ dient als Einstieg in Zeiger im zweiten Teil von Labor 6, den „Labor_mit_Testat“ als „Start Pointer-Intro“ vorsieht. Seit 04.12.2026 (durchgängiger Laborplan): Die beiden Doppeltermine (Labor 6 und 9 der Gliederung) werden auf je zwei Wochen mit eigener Aufgabenstellung verteilt; die Labore sind danach nach Wochen 1 bis 12 nummeriert, Inhalt und Reihenfolge der Gliederung bleiben (siehe [Durchgängiges Laborprojekt](#durchgängiges-laborprojekt-mars-lander)).
3. **Datenkorrektur:** Im Blatt „Vorlesung“ sind die Spalten von Termin 10 verschoben, vermutlich durch einen senkrechten Strich im Originaltext. Rekonstruiert: Inhalte „Bit-Manipulation (`|`, `&`, `<<`), Testen & Debugging, Präprozessor (`#define`)“, Projektbezug „Hardware-Register: Bits setzen wie auf einem Mikrocontroller. Randwertanalyse: Was passiert bei leerem Tank?“. Eine Kapitelangabe fehlt für diesen Termin.

## Zeitbudget

Die 60 UE Präsenz verteilen sich wie folgt:

| Lehrform | Termine | Umfang |
|----------|---------|-------:|
| Vorlesung mit Übungsaufgaben | 11 Themen der Gliederung à 3 UE und Termin 12 mit 3 UE | 36 UE |
| Labor | Labor 1–12 à 2 UE, ein Termin je Woche | 24 UE |
| **Summe** | | **60 UE** |

### Wochenraster

Planungsannahme: zwölf Vorlesungswochen mit je 3 UE Vorlesung und 2 UE Labor; innerhalb einer Woche liegt das Labor nach der Vorlesung. Labor $n$ setzt damit den Vorlesungstermin $n$ derselben Woche voraus. Ausnahmen ergeben sich aus der Gliederung: Der Zustandsautomat (Labor 9) stützt sich auf Termin 8 und nutzt die Suche aus Termin 9; die Projektwerkstatt (Labor 10 und 11) und das Testat (Labor 12) setzen alle bis dahin behandelten Inhalte voraus.

| Woche | Vorlesung mit Übungen (3 UE) | Labor (2 UE) | Labor setzt voraus |
|------:|------------------------------|--------------|--------------------|
| 1 | 1 Einführung & Architektur | 1 „Hello Mars“ & Toolchain | Termin 1 |
| 2 | 2 Daten & Operatoren | 2 Der freie Fall | Termin 2 |
| 3 | 3 Logik & Kontrollstrukturen | 3 Der Fallschirm | Termin 3 |
| 4 | 4 Schleifen (Loops) | 4 Treibstoff-Vorhersage | Termin 4 |
| 5 | 5 Funktionen & Modularisierung | 5 Refactoring: Der Flugcomputer | Termin 5 |
| 6 | 6 Arrays & Strings | 6 Scan the Planet | Termin 6 |
| 7 | 7 Zeiger (Pointers) Teil I | 7 Sanftes Aufsetzen | Termin 7 |
| 8 | 8 Structs & Zeiger Teil II | 8 Telemetrie-Paket und Blackbox | Termin 8 |
| 9 | 9 Algorithmen | 9 Zustandsautomat, Projektstart | Termine 8 und 9 |
| 10 | 10 Qualität & Hardwarenähe | 10 Projektwerkstatt 1: Horizontalflug | Termine 8–10 |
| 11 | 11 Ausblick OOP (C++) | 11 Projektwerkstatt 2: Testen und Feinabstimmung | Termin 10 (Testen) |
| 12 | 12 Wiederholung & Klausurvorbereitung | 12 Review & Testat | alle Labortermine |

Weicht der Stundenplan vom Wochenraster ab, etwa mit Laborblöcken zu 4 UE, bleiben die Voraussetzungen in der letzten Spalte maßgeblich; die Reihenfolge der Labortermine ändert sich nicht. Zwei Labore in einem Block sind dann möglich, wenn beide Vorlesungstermine vorher liegen.

## Ablauf eines Vorlesungstermins

Jeder Vorlesungstermin umfasst 3 UE = 135 min reine Lehrzeit; Pausen sind nicht eingerechnet (Annahme). Der Ablauf folgt dem Muster des Digitaltechnik-Kurses:

| Phase | Dauer | Inhalt |
|-------|------:|--------|
| Wiederholungsquiz | 10 min | Sieben kurze Quizfragen in QuizAcademy (30 s je Frage) zum vorherigen Termin (Datei `quizacademy/termin_NN.csv` des vorherigen Termins), mit kurzer Besprechung häufiger Fehler. In Termin 1 stattdessen Kursorganisation. |
| Einstiegsfrage | 10 min | Aktivierende Frage nach den [Folienregeln](vorlesungen/AGENTS.md#aktivierende-einstiegsfrage-je-vorlesung); Vermutungen mit Begründung sammeln, Auflösung im Verlauf oder im Abschluss |
| Theorie mit eingestreuten Übungen | 105 min | Zwei bis drei Blöcke aus Theorie und unmittelbar folgender Übungsaufgabe mit Besprechung |
| Abschluss | 10 min | Rückgriff auf die Einstiegsfrage, Zusammenfassung, Hinweis auf Übungsblatt und kommendes Labor |

Die Übungsaufgaben in der Vorlesung bereiten auf die Klausur (60 min, ohne Hilfsmittel) vor und werden ohne Rechner bearbeitet: Ausdrücke auswerten, Programmabläufe in Wertetabellen verfolgen, Speicherbilder zeichnen, kurze Funktionen schreiben und Fehler finden. Das Labor übernimmt die Arbeit an Rechner und Werkzeugen.

| Nr. | Thema | Quiz bzw. Organisation | Einstieg | Theorie | Übungen | Abschluss | Summe (min) |
|----:|-------|-----------------------:|---------:|--------:|--------:|----------:|------------:|
| 1 | Einführung & Architektur | 15 (Organisation) | 10 | 65 | 35 | 10 | 135 |
| 2 | Daten & Operatoren | 10 | 10 | 60 | 45 | 10 | 135 |
| 3 | Logik & Kontrollstrukturen | 10 | 10 | 55 | 50 | 10 | 135 |
| 4 | Schleifen (Loops) | 10 | 10 | 50 | 55 | 10 | 135 |
| 5 | Funktionen & Modularisierung | 10 | 10 | 55 | 50 | 10 | 135 |
| 6 | Arrays & Strings | 10 | 10 | 64 | 46 | 5 | 135 |
| 7 | Zeiger (Pointers) Teil I | 10 | 10 | 60 | 50 | 5 | 135 |
| 8 | Structs & Zeiger Teil II | 10 | 10 | 63 | 47 | 5 | 135 |
| 9 | Algorithmen | 10 | 10 | 61 | 49 | 5 | 135 |
| 10 | Qualität & Hardwarenähe | 10 | 10 | 66 | 44 | 5 | 135 |
| 11 | Ausblick OOP (C++) | 10 | 10 | 75 | 35 | 5 | 135 |
| 12 | Wiederholung & Klausurvorbereitung | 10 | 10 | 25 | 80 | 10 | 135 |
| | **Gesamt** | **125** | **120** | **699** | **586** | **90** | **1620** |

1620 min entsprechen 36 UE à 45 min. Die Übungsanteile sind bei den Terminen mit typischen Klausuraufgaben (Schleifen verfolgen, Zeiger, Suchen und Sortieren) höher, bei Termin 11 als Ausblick niedriger. Ab Termin 6 umfassen die Folien etwa 35 Inhaltsfolien mit Kurzfragen; dafür ist der Abschluss dort auf 5 min gekürzt und die Besprechung der Übungen etwas knapper.

## Ablauf eines Labortermins

Ein Labortermin zu 2 UE umfasst 90 min: Einführung in die Aufgabe 10 min, betreute Bearbeitung 70 min, Ergebnissicherung 10 min (kurze Vorführung, offene Punkte für das Selbststudium). Teil A ist in jedem Labor mit neuen Sprachthemen ein neues, einfaches, eigenständiges Programm zu den Themen des zugehörigen Vorlesungstermins (etwa 15–20 min, Vorbilder `hello.c` und `fallrechner.c`); erst die folgenden Teile wenden die Themen im Mars Lander an. Prüfprogramme (Selbsttests) gibt es nicht: Die Studierenden kontrollieren ihre Ergebnisse an erwarteten Ausgaben im Laborblatt, an Handrechnungen und an der Telemetrie. Die verbindlichen Regeln stehen in [Aufbau der Labore](#aufbau-der-labore-projekt-mars-lander). Jede Laborwoche hat genau einen Termin; Labor $n$ liegt in Woche $n$. Der Pflichtkern jedes Labors ist auf etwa 60 min Bearbeitung ausgelegt, Zusatzaufgaben füllen den Rest. In den Laboren 1–8 ist Pair Programming erlaubt; da das Testat eine Einzelleistung ist, arbeitet ab Labor 9 jede Person an ihrem eigenen Entwurf (Austausch über Ideen erlaubt).

## Abdeckung des Modulhandbuchs

| Inhalt laut Modulhandbuch | Termin(e) bzw. Labor | Hinweis |
|---------------------------|----------------------|---------|
| Begrifflichkeiten, Ziele; Einführung in Rechnersysteme | T1 | |
| Software/Hardware, Betriebssystem, Netzwerk | T1 | Hardware/Software-Schnittstelle laut Gliederung; Betriebssystem als kurzer Abschnitt in Termin 1 (bestätigter Vorschlag). Die Folie zu Rechnern im Netzwerk wurde am 08.12.2026 auf Wunsch des Lehrenden entfernt; Netzwerk ist damit nicht mehr abgedeckt |
| Grundprinzipien von Sprachen (Compiler/Interpreter), Beispiele | T1, L1 | |
| Datentypen, einfache Datenstrukturen | T2, T6, T8 | |
| Entwurfsmethodik, Spezifikation | T5, T8, L9–L12 | Spezifikation von Funktionen, Zustandsautomat als Entwurfsmodell |
| Sprachkonstrukte/Befehlssatz | T2–T8, T10 | |
| Ein- und Ausgabe (Konsole) | T2, L2 | |
| Programmkonstruktion – strukturierte Programmierung | T3–T5, L5 | |
| Einfache Algorithmen | T4, T9 | |
| Stapel, Queue, Sortier- und Suchalgorithmen | T5, T9 | Suchen und Sortieren in T9; Stapel als Aufrufstapel (Stack-Frame) in T5; Stapel und Queue als Array-Beispiel auf dem Übungsblatt zu Termin 9 (bestätigter Vorschlag) |
| Bibliotheken, Schnittstellen | T2, T5 | Standardbibliothek (`stdio.h`), Header-Dateien als Schnittstelle |
| Objektorientierung | T11 | Ausblick |
| Einfache Modellierung (Flussdiagramme, Struktogramme) | T3, T4, T8 | Struktogramme als Darstellungsform in den Übungen zu Termin 3 und 4 (bestätigter Vorschlag); Zustandsautomat in T8 und L9 als Modell |
| Entwicklungsumgebung (SDK/IDE) | L1 | VS Code und GCC |
| Test, Debugging | T10, L2, L5, L11, L12 | Debugging durch Ausgaben in L2, Unit-Tests in L5, Randwertanalyse in T10 und L11, Integrationstest in L12 |
| Hochsprache C und/oder C++ | gesamter Kurs | C; C++ im Ausblick T11 |
| Labor: Entwicklungsumgebung und Werkzeuge, einfache Problemstellungen mit 10–50 Codezeilen | L1–L12 | Die Laboraufgaben erweitern die Steuerung jeweils um kleine Abschnitte dieses Umfangs. |

Drei Inhalte des Modulhandbuchs kommen in der Gliederung nicht oder nur teilweise vor: Flussdiagramme und Struktogramme, die Queue sowie Betriebssystem und Netzwerk. Sie werden ohne zusätzliche Präsenzzeit innerhalb bestehender Termine behandelt, wie in der Tabelle angegeben, mit Ausnahme des Netzwerks (siehe Tabelle); Themen und Reihenfolge der Gliederung bleiben unverändert.

## Literatur, Werkzeuge und Sprachannahmen

### Literatur

- Herold, Helmut; Lurz, Bruno; Wohlrab, Jürgen; Hopf, Matthias: *Grundlagen der Informatik.* 4. Auflage. Pearson, 2023 (Angabe laut Folien des Vorjahres). Zentrale Literatur laut Modulhandbuch; die Gliederung verweist je Termin auf Kapitel dieses Buchs. Diese Kapitelangaben werden unten unverändert und nur zur Orientierung geführt; eine Kapitelzuordnung zum Lehrbuch ist laut Entscheidung vom 03.12.2026 nicht erforderlich und wird nicht geprüft. Folien, Übungen und Notizen übernehmen keine Texte oder Abbildungen aus dem Buch.
- Kernighan, Brian W.; Ritchie, Dennis M.: *Programmieren in C.* München: Hanser (laut Modulhandbuch; Ausgabe offen). Die verbreitete 2. Ausgabe beschreibt ANSI C (C89/C90); neuere Sprachmittel wie `<stdint.h>` oder `snprintf` (beide seit C99) sind dort nicht enthalten.
- Stroustrup, Bjarne: *Einführung in die Programmierung mit C++.* München: Pearson Studium (laut Modulhandbuch; Ausgabe offen) für den Ausblick in Termin 11.
- Weitere Literatur laut Modulhandbuch: Broy, *Informatik – eine grundlegende Einführung* (Springer); Kueveler/Schwoch, *Informatik für Ingenieure und Naturwissenschaftler 1* (Vieweg+Teubner); Levi/Rembold, *Einführung in die Informatik für Naturwissenschaftler und Ingenieure* (Hanser); Wirth, *Algorithmen und Datenstrukturen* (Teubner).

### Werkzeuge

- GCC als Compiler und Linker mit `-std=c17 -Wall -Wextra`, Visual Studio Code mit der Erweiterung „C/C++“ als Editor; Installation vor Labor 1 nach der Anleitung im Laborblatt 1 (Windows: w64devkit, macOS: Command Line Tools, Linux: Paket `gcc`). Die Programmierprojekte werden beim Build mit GCC 13 unter Ubuntu 24.04 geprüft (`scripts/setup.sh --system-deps` installiert `gcc`); Debugger ab Termin 10: VS Code mit der Erweiterung „C/C++“ oder im Terminal `gdb` (Windows: in w64devkit enthalten, Linux: Paket `gdb`), unter macOS `lldb`; übersetzt wird dafür mit `-g`.
- Starter-Kit „Mars Lander“ unter `code/labs/lab_01_hello_mars/`: `mars_lander_engine.c` (Simulation v2.0), `mars_lander.h` (Schnittstelle), `student_control.c` (Steuerung der Studierenden) und `hello.c`. Kanonische Quelle von Engine und Header ist `code/engine/`; jedes Laborpaket enthält eine unveränderte Kopie, was ein Test des Repositorys prüft. Übersetzen mit `gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm`. Die Engine korrigiert gegenüber dem Vorjahr (v1.1) die Anzahl der Geländepunkte (Zugriff hinter das Array-Ende), den Bodenkontakt (Geländehöhe statt $y = 0$), den Treibstoffverbrauch (Schubstufe $p$ entspricht $p$ Liter pro Sekunde statt pro 0,1-s-Schritt) und die Übersetzbarkeit mit `-std=c17`; die Änderungen stehen im Dateikopf.
- Schubstufen laut Schnittstelle 0 bis 5 (5 = Vollgas), Winkel $-90^\circ$ bis $+90^\circ$. Die Gliederung nennt in Labor 3 noch Vollgas als Stufe 4; maßgeblich ist die Schnittstelle.
- Wiederholungsquiz zu Beginn jedes Vorlesungstermins ab Termin 2 mit QuizAcademy (`quizacademy/termin_NN.csv`).
- Dateikonvention: Übungsblätter zur Vorlesung unter `labs/uebungen/lab_NN_<thema>.qmd` (NN = Vorlesungstermin), Laboranleitungen direkt unter `labs/lab_NN_<thema>.qmd` (NN = Labortermin) mit Startcode unter `code/labs/lab_NN_<thema>/`.

### Sprach- und Plattformannahmen

Diese Festlegungen setzen die [Fachregeln Informatik](FACHREGELN.md#informatik) für den Kurs um (bestätigt):

- **Sprache und Standard:** C nach ISO/IEC 9899 in der Fassung C17, übersetzt mit `gcc -std=c17 -Wall -Wextra`. Den Standard ausdrücklich anzugeben ist wichtig, weil GCC ab Version 15 ohne Angabe den Dialekt `gnu23` verwendet, in dem sich etwa die Bedeutung einer leeren Parameterliste `()` ändert. C++ nur im Ausblick, Standard dort ebenfalls angeben.
- **Plattform:** 64-Bit-Desktop-Systeme der Studierenden (Windows, macOS oder Linux). Die Breite von `int` ist implementierungsabhängig (mindestens 16 Bit, auf diesen Plattformen üblicherweise 32 Bit). Aufgaben, deren Ergebnis von Wortbreiten abhängt, nennen diese ausdrücklich; für Bitmanipulation in Termin 10 werden Typen fester Breite aus `<stdint.h>` verwendet, etwa `uint8_t`.
- **Gleitkommazahlen:** `double` als IEEE-754-Binärformat mit 64 Bit und `float` mit 32 Bit auf den genannten Plattformen (Annahme); Umrechnungen von Hand im 32-Bit-Format. Beispiele vermeiden Vergleiche auf exakte Gleichheit.
- **Undefiniertes Verhalten:** Für Indexüberschreitungen, Dereferenzieren ungültiger Zeiger, Überlauf vorzeichenbehafteter Ganzzahlen, falsche Umwandlungsangaben in `printf` oder mehrfache Änderung derselben Variablen in einem Ausdruck wie `i = i++` wird keine Ausgabe als „richtig“ angegeben. Beobachtete Compilerergebnisse gelten nicht als Semantiknachweis.
- **Begriff Call-by-Reference:** C übergibt Argumente stets als Wert. Die Referenzübergabe wird in C nachgebildet, indem eine Adresse als Wert übergeben und über Dereferenzierung auf das Objekt des Aufrufers zugegriffen wird. Die Gliederung verwendet „Call-by-Reference“; Folien und Übungen führen den Begriff mit dieser Präzisierung ein ([Kursglossar](GLOSSAR.md)).

## Vorlesungstermine im Detail

Themen, Inhalte, Projektbezug und Kapitelangaben stammen aus der Gliederung. Lernziele, Einstiegsfragen, Blockaufteilung, Übungen und Prüfungsbezug sind ergänzende Planung. Die Kapitelangaben zu Herold u. a. dienen nur der Orientierung (siehe [Literatur](#literatur)).

### Termin 1 – Einführung & Architektur

- **Materialien:** [Folien](vorlesungen/01_einfuehrung_architektur.qmd) (48 Inhaltsfolien), [Übungsblatt 1](labs/uebungen/lab_01_einfuehrung_architektur.qmd), [Quiz zu Termin 1](quizacademy/termin_01.csv) (Einsatz zu Beginn von Termin 2)
- **Ablauf:** Einstiegsfrage 10 · Kursorganisation mit KI-Regeln 15 · Theorie 65 · Übungen 35 · Abschluss 10 min. Die Einstiegsfrage ist die erste Inhaltsfolie; die Organisation folgt danach.
- **Inhalte:** Von-Neumann-Architektur; Hardware/Software-Schnittstelle; vom Quellcode zur ausführbaren Datei (Compiler, Linker); zusätzlich kurz Betriebssystem (bestätigter Vorschlag) und Programmierparadigmen (aus den Folien des Vorjahres)
- **Projektbezug:** Setup & Toolchain: verstehen, warum es `.c`- und `.h`-Dateien gibt und wie der Compiler (`gcc`) daraus ein Programm baut
- **Lernziele:** Die Studierenden können
  - den Aufbau eines Rechners nach dem Von-Neumann-Modell erklären und angeben, wo Programm und Daten während der Ausführung liegen;
  - die Ausführung eines kurzen Programms auf einem Modellrechner Befehl für Befehl verfolgen;
  - die Schritte Präprozessor, Compiler, Assembler und Linker beschreiben und Fehlermeldungen dem jeweiligen Schritt zuordnen;
  - begründen, warum ein übersetztes Programm an Prozessorarchitektur und Betriebssystem gebunden ist;
  - Compiler und Interpreter vergleichen und für einen Einsatzzweck begründet wählen.
- **Kursorganisation:** Aufteilung in Vorlesung mit Übungen und Labor, Projekt „Mars Lander“, Prüfung (Entwurf 60 % als Einzelleistung mit Testat in Labor 12, Klausur 40 % mit 60 min ohne Hilfsmittel), KI-Regeln aus dem Vorjahr (Phasen, acht Regeln, zwei Studien), Installation bis Labor 1.
- **Einstiegsfrage:** Ein Kommilitone schickt Ihnen sein auf dem Windows-Laptop übersetztes Programm `lander.exe`. Läuft es auf einem Raspberry Pi mit Raspberry Pi OS? Was müsste er Ihnen stattdessen schicken?
  - Auflösung in zwei Schritten: (1/2) nach dem Abschnitt „Hardware und Software“ – anderer Befehlssatz (x86-64 bzw. ARM), anderes Dateiformat (PE bzw. ELF), andere Bibliotheken; (2/2) am Ende von „Vom Quelltext zum Programm“ – Quelltext weitergeben und auf dem Zielsystem oder mit einem Cross-Compiler übersetzen; die Engine wählt mit `#ifdef _WIN32` betriebssystemspezifischen Code. Annahme: kein Emulator.
  - Typische Fehlvorstellung: Ein Programm sei eine rechnerunabhängige Datei; allein die Dateiendung entscheide.
- **Theorie mit eingestreuten Übungen:**
  1. Was ist Informatik (Teilgebiete, Kurzfrage Labyrinth, Algorithmus) und Aufbau eines Rechners (EVA, gespeichertes Programm, Von-Neumann-Architektur, Speicher, Register, Befehlszyklus, Modellrechner mit Beispiel) → Übung A, Aufgabe 1: Befehlszyklus von Hand, Speicherzugriffe zählen, Befehl oder Datum (15 min einschließlich Besprechung); danach Von-Neumann-Flaschenhals und Harvard-Architektur
  2. Hardware und Software: Schichtenmodell, Befehlssatz, Betriebssystem und Dateiformate, Auflösung (1/2)
  3. Vom Quelltext zum Programm: Problem bis Maschinenprogramm, Programmiersprachen, Paradigmen, Compiler und Interpreter, Werkzeugkette von GCC mit gemessenen Zwischenergebnissen, mehrere Quelldateien, Header, Bibliotheken und Lader, Fehlerarten → Übung B, Aufgabe 2: sechs echte GCC- bzw. MinGW-Meldungen, die nicht auf den Folien stehen, zuordnen; getrennte Übersetzung in einem anderen Projekt (20 min einschließlich Besprechung); Auflösung (2/2)
- **Selbststudium:** Übungsblatt 1, Aufgaben 3–7 etwa 2 h (Flaschenhals im Zeitmodell, Schichten und Kompatibilität, Compiler oder Interpreter, Compiler Explorer, Werkzeugkette ausprobieren), Vertiefung Aufgabe 8 (Modellrechner programmieren) etwa 25 min; Installation und Hello World vor Labor 1 (etwa 45 min)
- **Fachliche Festlegungen:** Modellrechner didaktisch erdacht (8 Bit, Adressen 00–0F, LOAD/ADD/STORE/HALT, PC wird beim Holen erhöht). Zahlen zu Präprozessor- und Assemblerausgabe, Dateigrößen und Maschinenbefehlen wurden mit GCC 13.3 unter Ubuntu 24.04 (x86-64) bzw. dem Cross-Compiler GCC 13.3 für AArch64 tatsächlich erzeugt und als systemabhängig gekennzeichnet.
- **Literatur (Gliederung):** Kap. 1 Einführung (Begriffe), Kap. 2 Rechnerarchitektur (Von-Neumann), Kap. 5 Programmiersprachen (Compiler/Interpreter-Prinzip); Schichtenmodell angelehnt an Tanenbaum/Austin, *Structured Computer Organization*, 6th ed., 2013
- **Prüfungsbezug:** Befehlszyklus verfolgen und Fehlermeldungen zuordnen als Klausuraufgaben; Kurzfragen zu Übersetzungsschritten.

### Termin 2 – Daten & Operatoren

- **Materialien:** [Folien](vorlesungen/02_daten_operatoren.qmd) (49 Inhaltsfolien), [Übungsblatt 2](labs/uebungen/lab_02_daten_operatoren.qmd), [Quiz zu Termin 2](quizacademy/termin_02.csv) (Einsatz zu Beginn von Termin 3)
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 60 · Übungen 45 · Abschluss 10 min
- **Inhalte:** Zahlensysteme (binär, hexadezimal); Datentypen (`int`, `double`); Ein- und Ausgabe (`printf`, `scanf`); ergänzt: IEEE 754 mit Umrechnung im 32-Bit-Format
- **Projektbezug:** Physik-Simulation: Warum brauchen wir `double` für Positionen? Wie geben wir Messwerte formatiert aus?
- **Lernziele:** Die Studierenden können
  - für eine physikalische oder zählende Größe einen geeigneten Datentyp wählen;
  - ganze Zahlen zwischen dezimal, dual und hexadezimal umrechnen und hexadezimale Literale in C schreiben;
  - eine Dezimalzahl in das 32-Bit-Format nach IEEE 754 umrechnen und erklären, warum 0,1 nicht exakt darstellbar ist;
  - Typ und Wert gemischter Ausdrücke einschließlich Ganzzahldivision und Rest vorhersagen;
  - Werte mit `printf` formatiert ausgeben und mit `scanf` einlesen, einschließlich passender Umwandlungsangaben und Prüfung des Rückgabewerts von `scanf`.
- **Einstiegsfrage (ohne Programmcode, weil ein Teil der Studierenden noch nie programmiert hat):** Ein in C programmierter Bordcomputer berechnet die Durchschnittsgeschwindigkeit aus 7 km in 2 h. Strecke und Zeit sind als ganze Zahlen gespeichert; das Programm teilt die gespeicherte Strecke durch die gespeicherte Zeit und legt das Ergebnis als Zahl mit Nachkommastellen ab. Was zeigt er an: 3,5 km/h, 3,0 km/h, 4,0 km/h oder eine Fehlermeldung? Vorwissen: Division mit Rest aus der Grundschule ($7 : 2 = 3$ Rest 1) und Taschenrechner (3,5).
  - Auflösung im Abschnitt „Rechnen mit Ausdrücken“, dort auch in C-Code: 3,0 km/h. Beide Operanden sind vom Typ `int`; die Division wird ganzzahlig ausgeführt (Ergebnis 3, der Rest entfällt), erst danach wird das Ergebnis bei der Zuweisung in `double` umgewandelt. Abhilfe: mindestens einen Operanden als `double` führen.
  - Typische Fehlvorstellung: Die gewünschte Form des Ergebnisses (Anzeige mit Nachkommastellen, Zieltyp `double`) bestimme die Art der Division.
- **Theorie mit eingestreuten Übungen:** drei Übungsblöcke statt der ursprünglich geplanten zwei, damit Ausdrücke erst nach der Einführung der Operatoren geübt werden. Variablen und Datentypen kommen vor der Speicherdarstellung, damit Studierende ohne Programmiererfahrung zuerst die Sicht des Programms kennenlernen (Entscheidung vom 04.12.2026).
  1. Variablen und Datentypen aus Sicht des Programms: Variable, Deklaration, Initialisierung, Bezeichner, Grundtypen `int`, `double` und `char`, Literale (8 min)
  2. Daten im Speicher: Bitmuster und Zeichencode, Dual- und Hexadezimalsystem mit Divisionsrestverfahren und Vierergruppen (Wiederholung aus der Digitaltechnik), hexadezimale Literale, Zweierkomplement, Ganzzahltypen, `sizeof` und `<limits.h>`, Überlauf, Gleitkommazahlen nach IEEE 754 (Aufbau von `float` und `double`, vollständige Umrechnung von −13,625 im 32-Bit-Format), Rundungsfehler, Typwahl (22 min) → Übung A, Aufgabe 1 a)–c): −0,75 im 32-Bit-Format (negativer Exponent) bis zum hexadezimalen Bitmuster, Umrechnungen, Zweierkomplement (15 min einschließlich Besprechung); Teilaufgabe d) Typwahl im Selbststudium
  3. Rechnen mit Ausdrücken: Zuweisung, arithmetische Operatoren, Ganzzahldivision und Rest, Vorrang, gemischte Ausdrücke, Umwandlung bei Zuweisung, Cast, Auflösung der Einstiegsfrage (15 min) → Übung B, Aufgabe 2: Typ und Wert von acht Ausdrücken (15 min)
  4. Ein- und Ausgabe: `printf` mit Feldbreite und Genauigkeit, unpassende Umwandlungsangaben, `scanf` mit Rückgabewert, Beispiel Brenndauer (15 min) → Übung C, Aufgabe 3: Formatstring für eine Telemetriezeile, Vorzeichen-Flag, vier Fehler in Ein- und Ausgabe finden, davon drei mit Compilerwarnung und einer ohne (15 min)
- **Zeitreserve:** Der Plan enthält keinen Puffer. Bei Zeitmangel werden die Folien „`sizeof` und `<limits.h>`“, „Beispiel: Messwerte als Tabelle“ und „Typische Fehler beim Einlesen“ nur kurz gezeigt und auf das Handout verwiesen; ebenso lassen sich „Hexadezimalsystem“ und „Ein Bitmuster, zwei Deutungen“ kurz halten. Die Gleitkommafolien werden nicht gekürzt.
- **Selbststudium:** Übungsblatt 2, Aufgabe 1 d) (Typwahl), 4 (Programm verfolgen) und 5 (Akkulaufzeit mit `scanf` und `printf` auf Papier), zusammen etwa 55 min auf Papier und 15 min zum Prüfen am Rechner; Startcode für Labor 2 laden und Teil A lesen (etwa 10 min)
- **Übungen:** bewusst wenige, klausurähnliche Aufgaben ohne Rechner (Wunsch der Modulverantwortung); Annahmen auf dem Blatt: 8/16/32 Bit für `char`/`short`/`int`, Zweierkomplement, IEEE 754
- **Fachliche Festlegungen:** Breite von `int` implementierungsabhängig, Wertebereiche über `<limits.h>`. Überlauf vorzeichenbehafteter Ganzzahlen ist undefiniert, vorzeichenlose Arithmetik rechnet modulo $2^n$. In `scanf` erfordert `double` die Angabe `%lf`, in `printf` genügt `%f`. Binärliterale wie `0b1010` gibt es erst ab C23 bzw. als GCC-Erweiterung; im Kurs werden hexadezimale Literale verwendet. `float` nach IEEE 754 (binary32): 1 Bit Vorzeichen, 8 Bit Exponentenfeld mit Verschiebung 127, 23 Bit Mantissenfeld ohne die führende 1; `double` (binary64): 1, 11 und 52 Bit, Verschiebung 1023; der C-Standard beschreibt dieses Format in Anhang F (F.2), die Kursplattformen setzen es um.
- **Abstimmung:** Digitaltechnik (T4EIT1010) behandelt Dual-, Oktal- und Hexadezimalsystem mit Divisionsrestverfahren (Termin 1, mit kurzem Ausblick auf Nachkommastellen), Zweierkomplement mit Addition, Subtraktion und Überlaufbits sowie BCD und ASCII (Termin 2) und den Gray-Code (Termin 3), aber keine Gleitkommazahlen (Angabe des Lehrenden vom 03.12.2026, abgeglichen mit dem Kursplan Digitaltechnik). Die Folien zu Dual- und Hexadezimalsystem sind deshalb eine Wiederholung mit Bezug zu C und verwenden die Bezeichnungen der Digitaltechnik (etwa Divisionsrestverfahren). Gleitkommazahlen werden nur hier eingeführt und erhalten die frei werdende Zeit. Bitmasken bleiben laut Gliederung in Termin 10 (Entscheidung vom 04.12.2026). Beide Module laufen wöchentlich (bestätigt am 03.12.2026); Digitaltechnik Termin 2 liegt damit in derselben Woche wie dieser Termin, möglicherweise erst danach. Die Folien führen das Zweierkomplement deshalb selbst ein; Rechnen im Zweierkomplement wird hier nicht verlangt.
- **Literatur (Gliederung):** Kap. 3 Datendarstellung (Zahlensysteme, ASCII), Kap. 6 Variablen & Datentypen, Kap. 6 Ein- und Ausgabe
- **Prüfungsbezug:** Typ und Wert von Ausdrücken bestimmen; Umwandlungsangaben korrigieren; eine Dezimalzahl in das 32-Bit-Format nach IEEE 754 umrechnen (von der Modulverantwortung am 04.12.2026 als klausurrelevant festgelegt).

### Termin 3 – Logik & Kontrollstrukturen

- **Materialien:** [Folien](vorlesungen/03_logik_kontrollstrukturen.qmd) (38 Folien), [Übungsblatt 3](labs/uebungen/lab_03_logik_kontrollstrukturen.qmd), [Quiz zu Termin 3](quizacademy/termin_03.csv) (Einsatz zu Beginn von Termin 4); Abbildungen aus `code/abbildungen/` (Schaltkennlinie mit Hysterese, Struktogramme)
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 55 · Übungen 50 · Abschluss 10 min
- **Inhalte:** Boolesche Logik und Algebra; Verzweigungen (`if`, `switch`); Hysterese und Schwellwerte
- **Projektbezug:** Der Fallschirm-Regler: Logik für das Zünden der Triebwerke; „Flattern“ durch saubere Bedingungen verhindern
- **Lernziele:** Die Studierenden können
  - Bedingungen mit Vergleichs- und logischen Operatoren formulieren, die Wahrheitswerte in C (0 und ungleich 0) sowie die Kurzschlussauswertung berücksichtigen;
  - Verzweigungen mit `if`/`else` und `switch` implementieren, als Struktogramm darstellen und den Ablauf für gegebene Eingaben vorhersagen;
  - eine Zweipunktregelung mit Hysterese (zwei Schwellwerte, gespeicherter Schaltzustand) entwerfen und ihr Verhalten an einer Folge von Messwerten prüfen.
- **Einstiegsfrage:** Eine Heizung schaltet ein, sobald die Raumtemperatur unter $20\,^\circ\mathrm{C}$ fällt, und aus, sobald sie $20\,^\circ\mathrm{C}$ erreicht. Was beobachten Sie in der Nähe von $20\,^\circ\mathrm{C}$, und wie würden Sie die Regel verbessern?
  - Auflösung: Schon kleine Schwankungen und Messrauschen überschreiten die Schwelle ständig; die Heizung schaltet in schneller Folge ein und aus („Flattern“). Mit zwei Schwellwerten, etwa ein unter $19{,}5\,^\circ\mathrm{C}$ und aus über $20{,}5\,^\circ\mathrm{C}$, hängt die Entscheidung im Zwischenbereich vom bisherigen Zustand ab (Hysterese); das Programm muss sich diesen Zustand merken.
  - Typische Fehlvorstellung: Eine einzelne `if`-`else`-Abfrage auf den aktuellen Messwert genüge für eine stabile Regelung.
- **Theorie mit eingestreuten Übungen:**
  1. Wahrheitswerte in C, Vergleichs- und logische Operatoren, Vorrang, Kurzschlussauswertung, Gleitkommavergleich (20 min) → Übung A: Bedingungen aus Textanforderungen formulieren, Wirkung versetzter Klammern beurteilen; Fehler wie `=` statt `==` und `&` statt `&&` finden (20 min)
  2. `if`/`else` mit Programmablaufplan, Verschachtelung und hängendes `else`, `else if`-Kette und Reihenfolge der Bedingungen, Struktogramm (DIN 66261), `switch` mit `break` und `default` (20 min) → Kurzübung: Ablauf eines `switch` ohne `break` vorhersagen (10 min)
  3. Schwellwerte, Flattern und Hysterese; Auflösung der Einstiegsfrage (15 min) → Übung B: Für eine Messwertfolge die Schaltzustände mit einem und mit zwei Schwellwerten tabellieren und den Code der Hysterese-Variante ergänzen (20 min)
- **Zeitreserve:** Bei Zeitmangel werden die Folien „Gleitkommazahlen vergleichen“ und „`if`-Kette oder `switch`?“ nur kurz gezeigt; der Einstieg mit Lernweg, Lernzielen und Projektbezug (5 min) geht vom Abschluss ab.
- **Selbststudium:** Übungsblatt 3, Aufgabe 1 d) (Ausdrücke mit Kurzschlussauswertung), 3 d) (Hysteresebreite beurteilen), 4 (Programm mit Verzweigungen verfolgen, hängendes `else` und Durchfallen finden) und 5 (Ladezustand einlesen, prüfen und bewerten, Struktogramm), zusammen etwa 65 min auf Papier und 15 min am Rechner; vor Labor 3 Startcode laden und die eigene `student_control.c` aus Labor 2 bereithalten
- **Übungen:** bewusst wenige, klausurähnliche Aufgaben ohne Rechner; Übung B überträgt die Hysterese von der Heizung der Folien auf einen Kühlregler mit umgekehrter Schaltrichtung. Struktogramme kommen als Darstellungsform in Aufgabe 5 d) vor (Abdeckung „Einfache Modellierung“ des Modulhandbuchs, Fortsetzung mit Schleifen in Termin 4).
- **Fachliche Festlegungen:** Die Gliederung spricht in Labor 3 von „Hysterese-Problemen“. Gemeint ist das Flattern eines Zweipunktreglers ohne Hysterese; Folien und Laboranleitung verwenden diese präzisere Formulierung.
- **Abstimmung:** Boolesche Algebra und De-Morgan-Regeln behandelt Digitaltechnik (T4EIT1010, Termin 3). Termin 3 geht auf die De-Morgan-Regeln nicht ein (entschieden am 16.12.2026) und konzentriert sich auf Bedingungen in C; Folien, Übungsblatt, Labor und Quiz verlangen sie nicht.
- **Literatur (Gliederung):** Kap. 3 Logische Werte & Operationen, Kap. 6 Operatoren & Ausdrücke, Kap. 7 Anweisungen & Kontrollstrukturen (Selektion)
- **Prüfungsbezug:** Ablauf von Verzweigungen für gegebene Werte bestimmen; Bedingungen formulieren und korrigieren.

### Termin 4 – Schleifen (Loops)

- **Materialien:** [Folien](vorlesungen/04_schleifen.qmd) (34 Folien), [Übungsblatt 4](labs/uebungen/lab_04_schleifen.qmd), [Quiz zu Termin 4](quizacademy/termin_04.csv) (Einsatz zu Beginn von Termin 5); Struktogramme aus `code/abbildungen/struktogramm_schleifen.py`
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 50 · Übungen 55 · Abschluss 10 min
- **Inhalte:** `while`, `do`-`while`, `for`; Inkrement/Dekrement; Endlosschleifen und Zählschleifen
- **Projektbezug:** Fuel-Check & Game Loop: Unterschied zwischen der äußeren Simulationsschleife (Zeit) und inneren Berechnungsschleifen
- **Lernziele:** Die Studierenden können
  - für eine Wiederholung die passende Schleifenform wählen und sie mit `while`, `do`-`while` oder `for` formulieren, auch verschachtelt, mit `break` und als Struktogramm;
  - die Ausführung einer Schleife in einer Wertetabelle verfolgen und Anzahl der Durchläufe sowie Endwerte bestimmen, einschließlich Off-by-one-Fehlern und `++` in Bedingungen;
  - die Terminierung einer Schleife mit einer abnehmenden Größe begründen und eine beabsichtigte Endlosschleife (Simulations- bzw. Hauptschleife) von einer fehlerhaften unterscheiden.
- **Einstiegsfrage:** Ein Tank enthält 50 l, die Steuerung verbraucht 4 l pro Sekunde. Ein Programm simuliert Sekunde für Sekunde und zieht jeweils 4 l ab, „solange der Tank nicht leer ist“. Wie viele Sekunden lang ist der volle Verbrauch gedeckt? Mit welcher Bedingung zählt das Programm genau diese Sekunden, und was geschieht mit der Bedingung „Tankinhalt ungleich 0“?
  - Auflösung: 12 s; danach sind 2 l übrig, die für eine weitere volle Sekunde nicht reichen. Die naheliegende Bedingung `fuel != 0` wird nie falsch, weil der Füllstand von 2 l direkt auf $-2$ l springt; die Schleife endet nicht regulär (bei einem vorzeichenbehafteten `int` würde schließlich der Wertebereich überschritten, was undefiniert ist). `fuel > 0` setzt „nicht leer“ wörtlich um, zählt aber 13 Sekunden und endet bei −2 l. Richtig ist die Bedingung, die die Anforderung „volle 4 l“ ausdrückt: `fuel >= 4`. Die Engine selbst rechnet in 0,1-s-Schritten; dort reichen 50 l bei Stufe 4 für 12,5 s.
  - Typische Fehlvorstellungen: 12,5 oder 13 s; eine Bedingung auf genau 0 erkenne einen leeren Tank zuverlässig.
- **Theorie mit eingestreuten Übungen:**
  1. `while` und `do`-`while`, Schleifenbedingung, abnehmende Größe als Terminierungsargument; Auflösung der Einstiegsfrage (20 min) → Übung A: Wertetabellen für drei Schleifen erstellen, einschließlich Präfix- und Postfix-Inkrement (20 min)
  2. `for` als Zählschleife (Einstieg mit der Zahlenreihe 0, 5, …, 100 und dem Countdown aus den Vorjahresfolien), Gleichwertigkeit mit `while`, typische Fehler beim Zählen, verschachtelte Schleifen unabhängig und abhängig, Schleifen als Struktogramm (15 min) → Übung B: Für vier Schleifenköpfe entscheiden, ob und nach wie vielen Durchläufen sie enden; zwei verschachtelte `for`-Schleifen schreiben, die ein abwärts zählendes Zahlenmuster ausgeben (20 min)
  3. Beabsichtigte Endlosschleife: Simulationsschleife der Engine mit `for (;;)`, `break` und `continue` einschließlich der `continue`-Falle beim Umschreiben in `while`, Berechnungsschleifen (vor dem Flug oder innerhalb eines Schritts), ungewollte Endlosschleifen (15 min) → Übung C: Eine Schleife schreiben, die die Summe einer Messreihe bis zu einem Abbruchwert bildet, Randfall (sofortiger Abbruch) prüfen und die Schleife als `for (;;)` mit `break` formulieren (15 min)
- **Bezug zu den Vorjahresfolien:** Übernommen sind die Begriffe kopf- und fußgesteuert, die Quersumme als Beispiel für eine Schleife mit unbekannter Durchlaufzahl, die typischen Fehler (Semikolon nach dem Schleifenkopf, vergessene Zustandsänderung, Zuweisung statt Vergleich, Off-by-one, `unsigned`-Countdown, Gleitkommazähler, Zähler im Rumpf verändert, `do`-`while` ohne Semikolon und mit Variable aus dem Rumpf), das Sternfeld, `for (;;)` mit weggelassenen Teilen des Kopfes, die Eingabeprüfung mit `do`-`while` sowie `break` und `continue` einschließlich `break` in verschachtelten Schleifen. Die Reihenfolge folgt dem Kursplan (`while` vor `for`), weil die Einstiegsfrage auf einer Zustandsschleife beruht.
- **Zeitreserve:** Bei Zeitmangel werden „`for` und `while` sind gleichwertig“, „Schleifen als Struktogramm“ und „Beispiel: Eingabe wiederholen“ nur kurz gezeigt, und Übung C c) geht ins Selbststudium; der Einstieg mit Lernweg, Lernzielen und Projektbezug (5 min) geht vom Abschluss ab. `break` und `continue` stehen im dritten Abschnitt direkt nach der Simulationsschleife, damit der zweite Abschnitt nicht überladen ist.
- **Selbststudium:** Übungsblatt 4, Aufgabe 4 (Einsen in der Dualdarstellung: Wertetabelle, Struktogramm, Terminierung; dazu eine ähnliche Schleife, die für 0 nicht endet) und 5 (Kondensatorentladung bis unter 1 V als Programm auf Papier, Terminierung einer Gleitkommarechnung begründen), zusammen etwa 60 min auf Papier und 15 min am Rechner; vor Labor 4 Startcode laden, die eigene `student_control.c` aus Labor 3 und das Programm aus Labor 2 bereithalten
- **Übungen:** bewusst wenige, klausurähnliche Aufgaben ohne Rechner; geschrieben werden `while` (Aufgaben 3 und 5), verschachtelte `for`-Schleifen (Aufgabe 2 b, nach der Sternfeld-Schreibübung der Vorjahresfolien) und `for (;;)` mit `break` (Aufgabe 3 c); Übung B prüft die Endlosschleifen-Muster der Folien an neuen Schleifenköpfen; Aufgabe 4 überträgt die Quersumme ins Dualsystem und lässt in e) das Terminierungsargument an einer fehlerhaften Schleife scheitern; Struktogramm in Aufgabe 4 b) (Abdeckung „Einfache Modellierung“). Das Quiz fragt nach der Wahl der Schleifenform, der `continue`-Falle in `while` und `break` in verschachtelten Schleifen.
- **Fachliche Festlegungen:** Inkrement und Dekrement nur als eigenständige Anweisung oder im Kopf einer `for`-Schleife; Ausdrücke wie `i = i++` sind undefiniert und werden nur als Fehlerbeispiel gezeigt.
- **Literatur (Gliederung):** Kap. 7 Anweisungen & Kontrollstrukturen (Iteration, Schleifen)
- **Prüfungsbezug:** Programmablauf mit Schleifen in einer Wertetabelle verfolgen; Schleifenbedingungen und Terminierung beurteilen; kurze Schleifen schreiben.

### Termin 5 – Funktionen & Modularisierung

- **Materialien:** [Folien](vorlesungen/05_funktionen_modularisierung.qmd) (34 Inhaltsfolien), [Übungsblatt 5](labs/uebungen/lab_05_funktionen.qmd), [Quiz zu Termin 5](quizacademy/termin_05.csv) (Einsatz zu Beginn von Termin 6); Abbildung zum Aufrufstapel aus `code/abbildungen/aufrufstapel.py`
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 55 · Übungen 50 · Abschluss 10 min
- **Inhalte:** Parameter und Rückgabewerte; Stack-Frame und Gültigkeitsbereich (lokal/global); Header-Dateien
- **Projektbezug:** Refactoring: Auslagern von Physik-Berechnungen in eigene Funktionen (`calc_distance`); Code aufräumen
- **Lernziele:** Die Studierenden können
  - Funktionen mit Eingaben, Rückgabewert und Vorbedingungen spezifizieren und implementieren;
  - Funktionsaufrufe mit Stack-Frames skizzieren und daraus Gültigkeitsbereich und Lebensdauer lokaler und globaler Variablen ableiten;
  - ein Programm in Quell- und Header-Dateien aufteilen und Deklaration (Prototyp) und Definition unterscheiden.
- **Einstiegsfrage:** Was gibt dieses Programm aus?
  `void verdopple(int x) { x = 2 * x; }` und in `main`: `int a = 5; verdopple(a); printf("%d\n", a);`
  - Auflösung: `5`. Der Parameter `x` ist eine eigene lokale Variable im Stack-Frame des Aufrufs und erhält eine Kopie des Werts von `a` (Wertübergabe); die Änderung betrifft nur diese Kopie. Wie eine Funktion trotzdem auf `a` wirken kann, zeigen der Rückgabewert (`a = verdopple(a);` mit passender Funktion) und in Termin 7 die Übergabe einer Adresse.
  - Typische Fehlvorstellung: `10`, weil der Name des Arguments keine Rolle spiele und die Funktion „dieselbe Zahl“ bearbeite.
- **Theorie mit eingestreuten Übungen:**
  1. Funktionen definieren und aufrufen, Parameter, Rückgabewert, Spezifikation (Eingaben, Ausgabe, Vorbedingungen) (20 min) → Übung A: Spezifikation und Funktion für eine Umrechnung m/s → km/h (ohne Vorbedingung) und für die Brenndauer eines Vorrats bei fester Schubstufe (Vorbedingung und Fehlerwert selbst festlegen, Stufe 0, Ganzzahldivision); Testaufrufe mit Rand- und Fehlerfall (15 min)
  2. Aufrufstapel und Stack-Frame, lokale und globale Variablen, Gültigkeitsbereich und Lebensdauer, `static`; Auflösung der Einstiegsfrage (20 min) → Übung B: Stack-Frames zu einem Programm mit zwei Funktionen und gleichnamigen lokalen Variablen zeichnen und die Ausgabe bestimmen (20 min)
  3. Deklaration und Definition, Header-Dateien, `#include`, Include-Guards, Deklaration globaler Variablen mit `extern` (15 min) → Übung C: Ein gegebenes Programm in `.c`- und `.h`-Datei aufteilen; beurteilen, was Definitionen im Header bewirken und ob ein Include-Guard davor schützt (15 min)
- **Bezug zu den Vorjahresfolien:** Übernommen sind die Ideen, nicht die Texte: Einstieg über dreifach kopierten Code mit einem Kopierfehler (Grundsatz „Don't repeat yourself“), Aufbau einer Funktion, Deklaration und Definition mit Prototyp, `void` und `return`, Stack-Frames als Momentaufnahmen eines Aufrufs, Lebensdauer und Gültigkeitsbereich mit Wertübergabe, globale und `static`-Variablen, Header und Quelldatei als Modul, `#include` als Textersetzung, Include-Guards und ein Physikmodul mit Header. Beispiele, Analogien und Formulierungen sind neu (Datenblatt statt Speisekarte, `lander_physik` statt `mars_physics`). Die Rekursion aus den Vorjahresfolien steht nicht in der Gliederung und entfällt; die Include-Guards werden fachlich genauer begründet (doppelte Prototypen sind zulässig, doppelte Typdefinitionen nicht).
- **Zeitreserve:** Bei Zeitmangel werden „Getrennt übersetzen“ und „Typische Fehler mit Modulen“ (Wiederholung aus Termin 1) sowie „Globale Variablen über Dateigrenzen: `extern`“ nur kurz gezeigt; „Eine Funktion prüfen“ bleibt, weil Übung A und Labor 5 darauf aufbauen; der Einstieg mit Lernweg, Lernzielen und Projektbezug (5 min) geht vom Abschluss ab.
- **Selbststudium:** Übungsblatt 5, Aufgabe 4 (LED-Vorwiderstand nach Spezifikation mit Testfällen und Fehlerwert) und 5 (Fehlersuche in einem Programm mit zwei Dateien, echte GCC-Meldungen), zusammen etwa 60 min auf Papier und 15 min am Rechner; vor Labor 5 Startcode laden und die eigene `student_control.c` aus Labor 4 bereithalten
- **Übungen:** bewusst wenige, klausurähnliche Aufgaben ohne Rechner; Übung B kombiniert gleichnamige lokale Variablen, eine globale und eine `static`-Variable in einem Programm; Übung C d) behandelt die Fehlvorstellung, ein Include-Guard verhindere doppelte Definitionen über Dateigrenzen, Aufgabe 5 c), wann ein fehlender Guard schadet. Refactoring und Regressionstest werden in den Notizen zum Einstieg eingeführt und in Labor 5 geübt. Das Quiz fragt nach Wertübergabe, `static`, der Wahl der Variablenart, Compiler- und Linkerfehlern bei Modulen, Fehlerwerten und der Zuordnung von Argumenten nach Reihenfolge.
- **Fachliche Festlegungen:** Der C-Standard schreibt keinen Stapel vor; Stack-Frames sind das übliche Implementierungsmodell und werden als solches eingeführt. `extern` wird hier behandelt, weil Labor 6 das Array `terrain[]` über eine Header-Datei mit `extern` bereitstellt. Der Aufrufstapel ist vom Stapel als Datenstruktur zu unterscheiden.
- **Literatur (Gliederung):** Kap. 8 Funktionen (Funktionsdefinition, Prototypen, Gültigkeitsbereiche)
- **Prüfungsbezug:** Ausgabe bei Funktionsaufrufen bestimmen; Funktion nach Spezifikation schreiben.

### Termin 6 – Arrays & Strings

- **Materialien:** [Folien](vorlesungen/06_arrays_strings.qmd) (35 Folien), [Übungsblatt 6](labs/uebungen/lab_06_arrays_strings.qmd), [Quiz zu Termin 6](quizacademy/termin_06.csv) (Einsatz zu Beginn von Termin 7); Abbildung zum Speicherlayout aus `code/abbildungen/array_speicher.py`
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 64 · Übungen 46 · Abschluss 5 min
- **Inhalte:** Speicherlayout von Arrays; Indizes und Grenzprüfung (Bounds Checking); Strings (`char`-Arrays)
- **Projektbezug:** Gelände-Scan: das Array `terrain[]` verstehen und durchsuchen; Strings für Statusmeldungen nutzen
- **Lernziele:** Die Studierenden können
  - Arrays deklarieren, initialisieren und mit Schleifen verarbeiten und dabei die Indexgrenzen 0 bis $n-1$ einhalten;
  - das zusammenhängende Speicherlayout eines Arrays skizzieren und begründen, warum ein Zugriff außerhalb der Grenzen in C nicht automatisch erkannt wird;
  - Strings als `char`-Arrays mit abschließendem Nullzeichen erklären, den benötigten Speicher bestimmen und Statusmeldungen sicher zusammensetzen.
- **Einstiegsfrage:** Ein Programm speichert die Höhen von 9 Geländepunkten lückenlos hintereinander, nummeriert von 0 bis 8 (Standardgelände der Engine). Durch einen Tippfehler liest es den Wert Nummer 9. Was passiert? (A Abbruch mit Fehlermeldung, B Wert 0, C kein Übersetzen, D etwas anderes)
  - Auflösung: In C ist das Verhalten undefiniert. Es gibt keine automatische Prüfung; das Programm kann einen zufälligen Wert lesen, abstürzen oder scheinbar korrekt laufen. Grenzprüfungen sind Aufgabe des Programms.
  - Typische Fehlvorstellungen: Es erscheine eine Fehlermeldung wie in Python oder Java; der Wert sei 0.
- **Theorie mit eingestreuten Übungen:**
  1. Arrays deklarieren und initialisieren, Indizes, Speicherlayout, Anzahl mit `sizeof`, Zugriffe außerhalb der Grenzen und Grenzprüfung, Kurzfrage zu Grenzfehlern an beiden Enden einer Schleife, Muster Maximum mit Index und Nachbarvergleich (Zaunpfahl), parallele Arrays, Arrays als Funktionsparameter mit Anzahl der Elemente, die Funktion arbeitet auf dem Original, das Gelände `terrain[]` der Engine; Auflösung der Einstiegsfrage (31 min) → Übung A: Für eine Messreihe der Batteriespannung Funktionen für die Anzahl der Werte unter einer Grenze und den Index des ersten Werts über einer Grenze (−1, wenn keiner) schreiben; in einer Funktion für den Index des Maximums die Schleifengrenze `n - 1` und `>=` bei gleichen Werten finden und mit selbst gewählten Messreihen belegen (23 min) → danach Muster Auswählen in ein zweites Array (Anzahl der Elemente und Anzahl belegter Elemente), aufbauend auf dem Zählen aus Übung A (3 min)
  2. Strings als `char`-Arrays, Nullzeichen, `sizeof` und `strlen`, Durchlaufen bis zum Nullzeichen, `%s`, Strings an Funktionen (lesend ohne Anzahl, schreibend mit Größe), keine Zuweisung und kein Vergleich mit `==`, `snprintf` mit Kürzung und Rückgabewert, nötige Arraygröße bestimmen (25 min) → Übung B: `sizeof` und `strlen` für fünf Definitionen bestimmen; Akkumeldung mit `snprintf`, nötige Größe und Kürzung vorhersagen; fehlendes Nullzeichen beim Kopieren finden (23 min)
- **Bezug zu den Vorjahresfolien:** Übernommen sind Ideen, nicht Texte oder Bilder: Speicherbild mit Adressrechnung Start plus Index mal Elementgröße, Index als Abstand vom Anfang, Grenzfehler mit realen Beispielen (Heartbleed, Absturz durch ein Treiberupdate 2024), Muster Maximum, Nullzeichen als Endmarke und die Falle Länge gegenüber Größe. Zweidimensionale Arrays, `strcpy`/`strcmp`, `scanf` mit `%s` und Kommandozeilenargumente des Vorjahres entfallen, weil sie weder Gliederung noch Labor brauchen; neu ist `snprintf`.
- **Zeitreserve:** Der Abschnitt Arrays ist mit 31 min für 16 Folien sehr knapp. „Grenzfehler in der Praxis“ wird im Vortrag nur mit einem Satz gezeigt (Details im Handout), „Muster: Nachbarn vergleichen“ und „Zusammengehörige Werte: parallele Arrays“ mit je 2 min; bei weiterem Zeitmangel geht Übung A b) ins Selbststudium. Die Kurzfrage, „Die Funktion arbeitet auf dem Original“, „Das Gelände der Engine“ und „Muster: Auswählen in ein zweites Array“ bleiben, weil Labor 6 darauf aufbaut.
- **Selbststudium:** Übungsblatt 6, Aufgabe 1 d) (Messwerte begrenzen, Änderung des Originals begründen), 3 (Programme mit Arrays und Strings verfolgen: Rotation, Laufrichtung, eingefügtes Nullzeichen) und 4 (Bauteilkennung Zeichen für Zeichen prüfen, Zahlenwert aus Ziffern), zusammen etwa 60 min auf Papier und 15 min am Rechner; vor Labor 6 Startcode laden und die eigenen Dateien aus Labor 5 bereithalten
- **Übungen:** bewusst wenige, klausurähnliche Aufgaben ohne Rechner; sie unterscheiden sich vom eigenständigen Programm in Labor 6, Teil A (Solarertrag mit Maximum, Teilsumme über Indizes, Balken aus Zeichen und im Programm erkannter Kürzung).
- **Fachliche Festlegungen:** Indexüberschreitungen sind undefiniertes Verhalten; Lösungen geben dafür keine konkrete Ausgabe an. Ein als Parameter übergebenes Array kennt die Anzahl seiner Elemente nicht; sie wird mit übergeben. Begriffe: „Anzahl der Elemente“ für Arrays, „Größe“ für den Speicherbedarf in Byte (`sizeof`), „Länge“ für die Zahl der Zeichen eines Strings (`strlen`). Labor 6 verwendet bereits den Strukturtyp `Point` mit Komponentenzugriff (`terrain[i].y`); der Zugriff wird hier (Folie „Das Gelände der Engine“) und in der Laboranleitung kurz gezeigt, die Strukturen selbst folgen in Termin 8. Arrays als Parameter: Die Folien sagen, die Funktion erhalte „die Angabe, wo das Array beginnt“, und verweisen für Zeiger auf Termin 7; `const` folgt in Termin 8. Im Kurs heißt der Datentyp Array, nicht Feld (Glossar).
- **Literatur (Gliederung):** Kap. 9 Arrays und Zeiger (Abschnitt Arrays), Kap. 9 Zeichenketten (Strings)
- **Prüfungsbezug:** Array-Verarbeitung mit Schleifen schreiben; Grenzfehler erkennen; Speicherbedarf von Strings bestimmen.

### Termin 7 – Zeiger (Pointers) Teil I

- **Materialien:** [Folien](vorlesungen/07_zeiger.qmd) (36 Folien), [Übungsblatt 7](labs/uebungen/lab_07_zeiger.qmd), [Quiz zu Termin 7](quizacademy/termin_07.csv) (Einsatz zu Beginn von Termin 8); Speicherbilder aus `code/abbildungen/zeiger_speicherbild.py`
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 60 · Übungen 50 · Abschluss 5 min
- **Inhalte:** Adressoperator (`&`) und Dereferenzierung (`*`); Schwerpunkt Call-by-Reference
- **Projektbezug:** Die Steuerung: Werte in der Engine ändern (`*out_power = 5`). Wie greife ich auf Speicher zu, der einem anderen Programmteil gehört?
- **Lernziele:** Die Studierenden können
  - Zeiger deklarieren, mit dem Adressoperator initialisieren und über Dereferenzierung lesen und schreiben sowie dazu Speicherbilder (Variable, Adresse, Wert) zeichnen;
  - Wertübergabe und die über Zeiger nachgebildete Referenzübergabe (Call-by-Reference) unterscheiden und Funktionen mit Ausgabeparametern implementieren;
  - typische Zeigerfehler erkennen: nicht initialisierter Zeiger, Nullzeiger, Zeiger auf eine lokale Variable nach Rückkehr der Funktion.
- **Einstiegsfrage:** Sie möchten, dass eine Kollegin einen Wert in Ihrer Tabelle korrigiert. Sie können ihr eine Kopie der Datei schicken oder einen Link auf die gemeinsame Datei. Was geschieht jeweils mit Ihrem Original, wenn sie etwas ändert? Welcher Variante entspricht die Zeile `*out_power = 5;` aus Ihrer Steuerung?
  - Auflösung: Mit der Kopie bleibt das Original unverändert (Wertübergabe, vgl. `verdopple` aus Termin 5). Mit dem Link ändert sie das Original. Ein Zeiger entspricht dem Link: Die Engine übergibt die Adresse ihrer Variablen, die Steuerung schreibt über `*out_power` dorthin. Auch der Link selbst wird kopiert; C übergibt also weiterhin einen Wert, nämlich die Adresse. Grenze der Analogie: Ein Zeiger kann ungültig sein oder auf ein nicht mehr existierendes Objekt verweisen.
  - Typische Fehlvorstellung: Ein Zeiger sei die Variable selbst bzw. C kenne eine echte Referenzübergabe.
- **Theorie mit eingestreuten Übungen:**
  1. Wozu Zeiger (Ergebnisse zurückgeben, Daten ohne Kopie weitergeben, Hardware-Register), Adressen und `%p`, Zeigervariablen, `&` und `*`, Kurzfrage zu Ziel ändern gegenüber Zeiger umhängen, Typ eines Zeigers, Bedeutungen von `*` und `&`, Speicherbild Schritt für Schritt, Nullzeiger und nicht initialisierter Zeiger (23 min) → Übung A: Speicherbild und Ausgabe zu einer Anweisungsfolge mit zwei Zeigern, Typen von Zuweisungen beurteilen, Deklaration `int *x, y` (22 min)
  2. Zeiger als Parameter: `verdopple` mit Zeiger, Stack-Frames beim Aufruf, Auflösung der Einstiegsfrage, Ausgabeparameter mit Status als Rückgabewert (`mittelwert`), `scanf` und `*out_power` (Variable `req_power` der Engine), Ausblick auf Hardware-Register mit `volatile` (nur benannt), Eingabe-, Ausgabe- sowie Ein- und Ausgabeparameter, Entscheidung Rückgabewert gegenüber Ausgabeparameter, typische Fehler: `&`/`*` vergessen, nicht initialisierter Zeiger, Nullzeiger, Adresse einer lokalen Variable (24 min) → Übung B: `tausche(int *a, int *b)` und `int teile(int a, int b, int *quotient, int *rest)` mit Status implementieren; Fehlersuche mit einem Fehler, den GCC nicht meldet (28 min)
  3. Zeiger und Arrays: Array-Parameter sind Zeiger, Arrayname als Adresse des ersten Elements, `werte[i]` gleich `*(werte + i)`, `sizeof` im Parameter, Kurzfrage zu einem Array-Parameter; Stringvergleich mit `==` vergleicht Adressen (beantwortet zwei offene Fragen aus Termin 6) (8 min)
- **Bezug zu den Vorjahresfolien:** Übernommen sind Ideen, nicht Texte oder Bilder: Kopie gegenüber Link als Einstieg (hier mit der Frage nach `*out_power`), Speicherbild mit Adressen, die Bedeutungen von `*`, Ausgabeparameter am Beispiel der Steuerfunktion, die Falle Adresse gegenüber Inhalt und eine Übung mit Zeigerausdrücken. Zeigerarithmetik über `+ i` hinaus, `void *` und `const` des Vorjahres entfallen bzw. folgen in Termin 8.
- **Zeitreserve:** Bei Zeitmangel werden „Wozu Zeiger?“, „Ausblick: Zeiger auf Hardware-Register“ und „Die Bedeutungen von `*` und `&`“ nur kurz gezeigt; die Übungen und die beiden Kurzfragen haben Vorrang, weil Zeiger als besonders schwierig gelten.
- **Selbststudium:** Übungsblatt 7, Aufgabe 3 (drei Zeigerfehler: Adresse einer lokalen Variable, ungeprüfter Nullzeiger, nicht initialisierter Zeiger bei `scanf`) und 4 (quadratische Gleichung mit zwei Ausgabeparametern und Anzahl der Lösungen als Rückgabewert), zusammen etwa 60 min auf Papier und 15 min am Rechner; vor Labor 7 Startcode laden, die eigenen Dateien aus Labor 6 übernehmen und das Speicherbild zu `*out_power` vorbereiten (ca. 25 min)
- **Fachliche Festlegungen:** Den Begriff Call-by-Reference wie unter [Sprachannahmen](#sprach--und-plattformannahmen) präzisieren. Die Zeichen `&` und `*` haben je nach Kontext verschiedene Bedeutungen (Adressoperator bzw. bitweises UND; Dereferenzierung, Zeigerdeklaration bzw. Multiplikation); das Glossar ordnet sie zu. Die Formulierung „fremder Speicher“ aus der Gliederung meint Speicher eines anderen Programmteils, nicht eines anderen Prozesses. `%p` wird im Kurs immer mit Cast `(void *)` verwendet. Ab GCC 14 (aktuelles w64devkit) sind Umwandlungen zwischen Ganzzahl und Zeiger ohne Cast Übersetzungsfehler; Folien und Lösungen nennen das neben den Warnungen von GCC 13.3.
- **Literatur (Gliederung):** Kap. 9 Arrays und Zeiger (Abschnitt Zeiger), Kap. 8 Funktionen (Parameterübergabe als Zeiger/Referenz)
- **Prüfungsbezug:** Speicherbilder und Ausgaben bei Zeigeroperationen bestimmen; Funktionen mit Ausgabeparametern schreiben. Erfahrungsgemäß einer der schwierigsten Inhalte; deshalb der höchste Übungsanteil.

### Termin 8 – Structs & Zeiger Teil II

- **Materialien:** [Folien](vorlesungen/08_structs_enum.qmd) (36 Folien), [Übungsblatt 8](labs/uebungen/lab_08_structs_enum.qmd), [Quiz zu Termin 8](quizacademy/termin_08.csv) (Einsatz zu Beginn von Termin 9); Zustandsdiagramm als Mermaid-Diagramm in den Folien
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 63 · Übungen 47 · Abschluss 5 min
- **Inhalte:** Definition von `struct`; `enum` für Zustandsautomaten; Pfeiloperator (`->`)
- **Projektbezug:** Zustandsautomat: den Lander als Objekt (`struct`) modellieren; Flugphasen mit `enum` steuern (`FALLING`, `LANDING`)
- **Lernziele:** Die Studierenden können
  - zusammengehörige Daten als Struktur modellieren, Variablen davon anlegen und auf Komponenten mit `.` bzw. über einen Zeiger mit `->` zugreifen;
  - Zustände mit einem Aufzählungstyp darstellen und einen Zustandsautomaten mit `switch` implementieren;
  - die Zustandsfolge eines Automaten für eine gegebene Ereignisfolge bestimmen und den Automaten auf Vollständigkeit prüfen.
- **Einstiegsfrage:** Ein Lander-Programm verwaltet Position, Geschwindigkeit, Treibstoff, Winkel und Schub in sieben einzelnen Variablen. Nun sollen zwei Lander gleichzeitig simuliert werden, und eine Funktion `aktualisiere(...)` soll den Zustand eines Landers ändern. Wie viele Parameter braucht sie, und wie ließe sich das besser organisieren?
  - Auflösung: Ohne Strukturen sieben Zeigerparameter je Lander. Eine Struktur bündelt die Werte zu einem Typ; die Funktion erhält einen Zeiger auf eine Struktur und greift mit `->` auf die Komponenten zu. Die Flugphase wird als weitere Komponente mit Aufzählungstyp geführt.
  - Typische Fehlvorstellung: Mehr Variablen oder globale Variablen lösen das Problem; Zustände ließen sich ebenso gut mit den Zahlen 0, 1, 2 kennzeichnen.
- **Theorie mit eingestreuten Übungen:**
  1. Sieben Einzelvariablen als Motivation, Strukturtyp definieren (Bauplan), Variablen und Punktoperator, Initialisierung mit Liste und mit Komponentennamen, Zuweisung kopiert alles (kein `==`), Größe und Füllbytes, `typedef` (Erklärung von `Point`), verschachtelte Strukturen, Arrays von Strukturen statt paralleler Arrays, Struktur als Wertparameter (Kopie), Zeiger auf Strukturen mit `(*s).x` und `->`, Kurzfrage Kopie gegenüber Zeiger, `const`-Zeiger für Lesezugriffe, Entscheidung Wert/Zeiger/`const`-Zeiger/Rückgabewert (32 min) → Übung A: Strukturtyp `Messwert` (Zeitpunkt, Wert, Gültigkeit) entwerfen; Ausgabe über `const`-Zeiger und Aktualisieren über Zeiger mit Begründung der Parameterwahl; zwei Fehler finden: Wertparameter ohne Wirkung (keine Compilermeldung) und `=` statt `==` über einen `const`-Zeiger (22 min)
  2. Aufzählungstypen statt magischer Zahlen, `enum` und `switch` mit `-Wswitch` und `default`, Begriffe des Zustandsautomaten (Zweipunktregler aus Labor 3 als Automat), Zustandsdiagramm (FALLING, BRAKING, LANDING mit Vorrang), Umsetzung mit `static`-Zustandsvariable und zwei `switch` (Übergänge, Aktionen), Zustandsfolge in einer Tabelle, Kurzfrage zur Zustandsfolge, Übergangstabelle zur Prüfung auf Vollständigkeit; Auflösung der Einstiegsfrage (26 min) → Übung B: Garagentor (geschlossen, öffnet, offen, schließt; Taste, Endschalter, Hindernis) aus einem Pflichtenheft in `enum` und `switch` umsetzen, Ereignisfolge verfolgen, mit der Übergangstabelle die sicherheitsrelevante Lücke Schließt/Hindernis finden (25 min)
- **Bezug zu den Vorjahresfolien:** Übernommen sind Ideen, nicht Texte oder Bilder: lange Parameterliste als Einstieg, Bauplan gegenüber Variable, verschachtelte Strukturen, Kosten der Wertübergabe großer Strukturen, Vorrang bei `(*p).x` und der Pfeiloperator, `typedef`, magische Zahlen gegenüber `enum`, Zustandsautomat mit `switch`. Verkettete Listen und Blockchain-Exkurs sowie `<stdint.h>` (Termin 10) entfallen in Termin 8.
- **Zeitreserve:** Bei Zeitmangel werden „Eine Struktur im Speicher“ und „Strukturen in Strukturen“ nur kurz gezeigt; die beiden Kurzfragen und die Übungen haben Vorrang. Übung A c) kann ins Selbststudium gehen.
- **Selbststudium:** Übungsblatt 8, Aufgabe 3 (Programm mit Strukturkopie, Zeiger und Array in einer Struktur verfolgen, Warnung `set but not used` deuten) und 4 (Automat zum Erkennen der Bitfolge 110 in einem String entwerfen, umsetzen, verfolgen und für ungültige Zeichen festlegen), zusammen etwa 60 min auf Papier und 15 min am Rechner; vor Labor 8 Startcode laden, die eigenen Dateien aus Labor 7 übernehmen und die Vorbereitung im Laborblatt bearbeiten (ca. 35 min)
- **Fachliche Festlegungen:** Bei Automaten Anfangszustand und Umgang mit nicht vorgesehenen Werten (`default`-Zweig) angeben. Die Zustandsnamen unterscheiden sich in der Gliederung: Vorlesung `FALLING`, `LANDING`; Blatt „Labor“ `FALLING`, `BRAKING`, `LANDING`; Blatt „Labor_mit_Testat“ `SEARCH`, `CRUISE`, `LAND`. Die Vorlesung verwendet `FALLING`, `BRAKING`, `LANDING` (Zweipunktregler aus Labor 3 als Automat mit Endanflug), das Projekt ab Labor 9 die Namen aus „Labor_mit_Testat“. Im `switch` über einen Aufzählungstyp stehen alle Konstanten als `case` und zusätzlich ein `default`-Zweig für unerwartete Werte; `-Wswitch-enum` wird als Option erwähnt, damit GCC auch mit `default` vor fehlenden Konstanten warnt.
- **Abstimmung:** Zustandsautomaten behandelt Digitaltechnik als Schaltwerke (T4EIT1010, Termine 11–12); hier als Softwarestruktur.
- **Literatur (Gliederung):** Kap. 10 Strukturen, Unionen und Bitfelder (Verbundtypen), Kap. 6 Aufzählungstypen (`enum`)
- **Prüfungsbezug:** Struktur und Funktionen mit Zeigerparameter schreiben; Zustandsfolge bestimmen; Automat aus Beschreibung implementieren.

### Termin 9 – Algorithmen

- **Materialien:** [Folien](vorlesungen/09_algorithmen.qmd) (35 Folien), [Übungsblatt 9](labs/uebungen/lab_09_algorithmen.qmd), [Quiz zu Termin 9](quizacademy/termin_09.csv) (Einsatz zu Beginn von Termin 10)
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 61 · Übungen 49 · Abschluss 5 min
- **Inhalte:** Suchen (linear, binär); einfaches Sortieren (Bubble Sort); Komplexität (Grundidee)
- **Projektbezug:** Navigation: einen Algorithmus schreiben, der im Array `terrain[]` den optimalen Landeplatz findet (Minimum- bzw. Maximumsuche)
- **Lernziele:** Die Studierenden können
  - lineare und binäre Suche anwenden, die Vorbedingung der binären Suche (sortierte Daten) benennen und die Suchschritte für eine gegebene Eingabe angeben;
  - Bubble Sort von Hand durchführen und implementieren sowie seine Korrektheit mit einer Schleifeninvariante begründen;
  - den Aufwand im schlechtesten Fall als Anzahl der Vergleiche in Abhängigkeit von $n$ angeben und Verfahren mit linearem, logarithmischem und quadratischem Aufwand vergleichen.
- **Einstiegsfrage:** In einer alphabetisch sortierten Liste mit 1 000 000 Namen suchen Sie einen bestimmten Namen. Wie viele Einträge müssen Sie höchstens ansehen, wenn Sie (a) vorne beginnen, (b) geschickt vorgehen? Was ändert sich, wenn die Liste unsortiert ist?
  - Auflösung: (a) bis zu 1 000 000. (b) Mit binärer Suche höchstens 20 Einträge, weil jeder Vergleich den Suchbereich halbiert: $\lfloor \log_2 1\,000\,000 \rfloor + 1 = 19 + 1 = 20$. Unsortiert bleibt nur die lineare Suche. Kostenmodell: Anzahl der betrachteten Einträge im schlechtesten Fall.
  - Typische Fehlvorstellungen: „Geschickt“ heiße 500 000; bei schnellen Rechnern sei der Unterschied unerheblich.
- **Theorie mit eingestreuten Übungen:**
  1. Drei Fragen an einen Algorithmus (endet er, ist er richtig, was kostet er), lineare Suche mit Ergebnis Index oder −1, Vergleiche zählen (bester und schlechtester Fall, Kostenmodell), Minimum unter einer Bedingung, binäre Suche (Idee, Schritt für Schritt, C-Code, Grenzen und Terminierung), Kurzfrage zu unsortierten Daten, Höchstzahl der Vergleiche; Auflösung der Einstiegsfrage (24 min) → Übung A: Binäre Suche von Hand an einem sortierten Array mit 15 Elementen, erfolgreich und erfolglos, Einfügestelle ablesen; Höchstzahl der Vergleiche für 15 und 16 Elemente begründen (18 min)
  2. Bubble Sort (Idee, Durchläufe, C-Code), Korrektheit mit Schleifeninvariante (nach $k$ Durchläufen stehen die $k$ größten Elemente am Ende in endgültiger Reihenfolge), vorzeitiger Abbruch, Kurzfrage zum besten Fall, Strukturen sortieren (18 min) → Übung B: Durchläufe protokollieren, Vergleiche zählen, eine nicht absteigend sortierte Eingabe ohne Ersparnis angeben, vorzeitigen Abbruch ergänzen (18 min)
  3. Warum nicht in Sekunden, Wachstum von $\lfloor \log_2 n \rfloor + 1$, $n$ und $\frac{n(n-1)}{2}$ im Vergleich, Grundidee der O-Notation als obere Schranke, Aufwand am Code ablesen (14 min) → Übung C: Drei Verfahren für 200 Messwerte und $k$ Suchanfragen vergleichen, Schwelle berechnen und eine Wahl begründen (13 min)
- **Bezug zu den Vorjahresfolien:** Übernommen sind Ideen, nicht Texte oder Bilder: schrumpfender Suchbereich der binären Suche, Vergleichstabelle für wachsende $n$, die Frage, warum Sekunden kein Maß sind, und das Verdoppeln von $n$ als Merkhilfe für die O-Notation. Berechenbarkeit und Turingmaschine, weitere Algorithmenklassen sowie exponentieller Aufwand entfallen. Ein Textvergleich mit den Vorjahresfolien hat vier zu nahe Formulierungen und eine Tabellenzeile gefunden; sie sind ersetzt.
- **Zeitreserve:** Bei Zeitmangel werden „Drei Fragen an einen Algorithmus“ und „Strukturen sortieren“ nur kurz gezeigt; im Notfall geht Übung C ins Selbststudium, weil das Übungsblatt sie vollständig enthält.
- **Selbststudium:** Übungsblatt 9, Aufgabe 2 d) (Sortierfunktion für Strukturen in umgekehrter Reihenfolge schreiben, Schleifeninvariante anpassen), 4 (Kennlinie eines NTC-Widerstands: Intervall mit angepasster binärer Suche, lineare Interpolation) und 5 (Aufwand an vier Codeausschnitten ablesen, Aufwand und Korrektheit unterscheiden), zusammen etwa 65 min auf Papier und 15 min am Rechner; Vertiefung Aufgabe 6 (Stapel und Queue als Array, Abgrenzung zum Ringpuffer aus Labor 8) etwa 20 min; vor Labor 9 Startcode laden, eigene Dateien aus Labor 8 übernehmen, Vorbereitung im Laborblatt (ca. 45 min)
- **Fachliche Festlegungen:** Bei Aufwandsangaben stets Eingabegröße, Kostenmodell (Vergleiche) und betrachteten Fall (schlechtester Fall) nennen. Gemessene Laufzeiten ersetzen keine Aufwandsanalyse. Ein Durchlauf der binären Suche zählt als ein Vergleich, auch wenn der C-Code dafür zwei Vergleichsoperatoren braucht.
- **Literatur (Gliederung):** Kap. 13 Algorithmen und Datenstrukturen (Suchen & Sortieren)
- **Prüfungsbezug:** Suchen und Sortieren von Hand durchführen; Vergleiche zählen; Such- oder Sortierfunktion schreiben.

### Termin 10 – Qualität & Hardwarenähe

- **Materialien:** [Folien](vorlesungen/10_qualitaet_hardware.qmd) (37 Folien), [Übungsblatt 10](labs/uebungen/lab_10_qualitaet_hardware.qmd), [Quiz zu Termin 10](quizacademy/termin_10.csv) (Einsatz zu Beginn von Termin 11)
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 66 · Übungen 44 · Abschluss 5 min
- **Inhalte (rekonstruiert):** Bit-Manipulation (`|`, `&`, `<<`); Testen und Debugging; Präprozessor (`#define`)
- **Projektbezug (rekonstruiert):** Hardware-Register: Bits setzen wie auf einem Mikrocontroller. Randwertanalyse: Was passiert bei leerem Tank? Warnungen der Steuerung als Bits in einem Byte und Abstimmparameter mit `#define` (Labor 10)
- **Lernziele:** Die Studierenden können
  - einzelne Bits mit Masken setzen, löschen, umschalten und prüfen und dabei Bitoperatoren von logischen Operatoren unterscheiden;
  - für eine Funktion Testfälle mit Normal- und Randwerten samt erwarteten Ergebnissen ableiten und Fehler mit Ausgaben und schrittweiser Ausführung eingrenzen;
  - symbolische Konstanten und einfache Makros mit `#define` einsetzen und die Folgen der Textersetzung, etwa fehlender Klammern, beurteilen.
- **Einstiegsfrage:** In einem 8-Bit-Register eines Mikrocontrollers schaltet Bit 3 eine Leuchtdiode; die übrigen Bits steuern Motor, Ventil und weitere Ausgänge. Sie möchten nur die Leuchtdiode einschalten und schreiben `REG = 8;`. Was passiert?
  - Auflösung: $8 = 2^3$ setzt Bit 3 (Zählung ab Bit 0 rechts), schreibt aber in alle anderen Bits eine 0 und schaltet damit Motor und Ventil ab. Richtig ist das Setzen mit Maske, `REG |= (1u << 3);`: Lesen, ODER-Verknüpfen, Zurückschreiben. Modellannahme: Das Register verhält sich wie eine gewöhnliche Speicherstelle; Nebenwirkungen realer Peripherieregister sind Thema der Mikrocomputertechnik.
  - Typische Fehlvorstellung: Eine Zuweisung verändere nur die Bits, die im Wert gesetzt sind.
- **Theorie mit eingestreuten Übungen:**
  1. Einstieg mit Lernweg, Lernzielen und Projektbezug (4 min). Register als acht Schalter, Typen fester Breite, Bitoperatoren und Abgrenzung zu logischen Operatoren, Schieben und Masken, Setzen, Löschen, Umschalten, Prüfen mit Vorrangfalle, Kurzfrage, Bitfelder lesen, Heraufstufung zu `int` bei `~`; Auflösung der Einstiegsfrage (23 min) → Übung A: Ausdrücke mit Masken an einem Steuerregister auswerten, Anweisungen zum Setzen, Löschen und Umschalten schreiben, ein Bitfeld neu beschreiben (20 min einschließlich der Kurzaufgabe zum Makro)
  2. Präprozessor: `#define` als Textersetzung, Masken und Parameter benennen, Makros mit Parametern und Klammerung, Kurzfrage, Makro oder Funktion (11 min) → Kurzaufgabe: Wirkung des Makros `BIT(n)` ohne Klammern bestimmen (Aufgabe 1 c, 5 min, in der Zeit von Übung A enthalten)
  3. Testen und Debugging: Fehlerarten, Testfall mit erwartetem Ergebnis, Randwertanalyse, Testfalltabelle als Array von Strukturen, Grenzen des Testens, Fehler eingrenzen, Kontrollausgaben mit `#ifdef DEBUG`, Debugger (28 min) → Übung B: Testfälle für eine Warnstufe nach Restbrenndauer ableiten (leerer Tank, Verbrauch 0, Grenzwerte), zwei Fehler im Code finden, Fehlerart bestimmen und eine falsche Fehlervermutung widerlegen (24 min)
- **Bezug zu den Vorjahresfolien:** Bits (vier Folien beim Thema Operatoren) und Präprozessor (beim Thema Header) kamen dort an anderer Stelle vor; übernommen sind die Ideen, `&` und `&&` an zwei wahren Operanden zu vergleichen und einzelne Bits mit Masken zu ändern. Auch zum Testen und Debugging sind nur Ideen übernommen, nicht Texte oder Bilder: Unterscheidung der Fehlerarten, Haltepunkt und Einzelschritt, automatisierte Wiederholung von Tests. Statistiken ohne Quelle, die Geschichte des Worts „Bug“, Test-Frameworks, testgetriebene Entwicklung und Continuous Integration entfallen.
- **Zeitreserve:** Bei Zeitmangel werden „Vorsicht: `~` rechnet mit `int`“ und „Der Debugger“ nur kurz gezeigt; von Übung B kann Teil d) ins Selbststudium gehen.
- **Selbststudium:** Übungsblatt 10, Aufgabe 3 (16-Bit-Messwort eines Temperatursensors zerlegen und zusammensetzen, Randwerte testen) und 4 (fünf fehlerhafte Codeausschnitte mit Fehlerart und Korrektur, eine Kontrollausgabe deuten), zusammen etwa 55 min auf Papier und 15 min am Rechner; Vertiefung Aufgabe 5 (Paritätsbit) etwa 20 min; vor Labor 10 Startcode laden, eigene Dateien aus Labor 9 übernehmen, Vorbereitung im Laborblatt
- **Fachliche Festlegungen:** Bitmanipulation mit vorzeichenlosen Typen fester Breite; Bitnummerierung ab 0 beim niederwertigsten Bit; Masken als `1u << n`. Operanden vom Typ `uint8_t` werden vor dem Schieben und vor dem Komplement zu `int` heraufgestuft; ein Schieben um mindestens die Breite des heraufgestuften Typs oder um einen negativen Betrag ist undefiniert. Berechnungen als Funktion, `#define` für Konstanten und Masken. Testfälle leiten sich aus der Spezifikation ab, nicht aus dem Code.
- **Abstimmung:** Die ursprünglich geplante Übung „Restflugzeit“ stimmte weitgehend mit `brenndauer` aus Übungsblatt 5 überein und ist durch die Warnstufe ersetzt.
- **Literatur (Gliederung):** keine Angabe (Spalte im Blatt „Vorlesung“ verschoben)
- **Prüfungsbezug:** Bitmasken auswerten und schreiben; Testfälle mit erwarteten Ergebnissen angeben; Fehlerart bestimmen.

### Termin 11 – Ausblick OOP (C++)

- **Materialien:** [Folien](vorlesungen/11_ausblick_cpp.qmd) (38 Folien), [Übungsblatt 11](labs/uebungen/lab_11_ausblick_cpp.qmd), [Quiz zu Termin 11](quizacademy/termin_11.csv) (Einsatz zu Beginn von Termin 12)
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Theorie 75 · Übungen 35 · Abschluss 5 min
- **Inhalte:** Klassen und Structs; Kapselung; Ausblick auf Informatik II
- **Projektbezug:** „Next Level“: Diskussion, wie man die Engine in C++ sicherer kapseln würde. Ausgangspunkt ist die Engine 2.0 selbst: Zustand als Kopie, begrenzte Stellwerte, `static`; die Lücke ist das beschreibbare Array `terrain[]`. Die Blackbox aus Labor 8 dient als Beispiel für eine Klasse mit Invariante.
- **Lernziele:** Die Studierenden können
  - den Unterschied zwischen einer C-Struktur und einer C++-Klasse mit privaten Daten und öffentlichen Methoden erklären;
  - eine kleine Struktur mit ihren Funktionen in eine Klasse übertragen;
  - an einem Beispiel begründen, wie Kapselung ungültige Zustände verhindert.
- **Einstiegsfrage:** In Ihrer Steuerung steht versehentlich `sonde.fuel = -100;`. Was sagt der Compiler dazu? Wie ließe sich verhindern, dass der Treibstoff jemals negativ wird, und zwar durch die Sprache statt durch Disziplin?
  - Auflösung: Der Compiler meldet nichts, −100 ist ein gültiger `int`-Wert. Verhindern lässt es sich durch Kapselung: Die Daten sind privat, Änderungen sind nur über öffentliche Methoden möglich, die die Bedingung „Treibstoff nicht negativ“ (Invariante) prüfen. C++-Klassen unterstützen dies mit `private` und `public`; in C ist es nur durch Konvention, `static` im Modul oder unvollständige Typen erreichbar.
  - Typische Fehlvorstellungen: `class` und `struct` seien in C++ grundsätzlich verschieden; tatsächlich unterscheiden sie sich nur im voreingestellten Zugriffsrecht. Und: `unsigned int` löse das Problem; aus 50 minus 100 wird dann eine Zahl über vier Milliarden.
- **Theorie mit eingestreuten Übungen:**
  1. Von der Struktur zur Klasse: Klasse und Objekt, Attribute, Methoden (mit Lernweg 24 min)
  2. Kapselung: `private` und `public`, `const`-Methoden, Konstruktor, Begründung der Invariante in drei Schritten (27 min) → Übung A: Struktur und Funktionen eines Tanks in eine C++-Klasse übertragen (Skizze auf Papier) und die Invariante begründen (20 min); danach Auflösung der Einstiegsfrage und Kapselung in C (6 min)
  3. C++ im Projekt: Blackbox als Klasse → Übung B: Welche Teile der Engine sollten privat sein? (15 min); danach Vergleich mit dem Schutz in der heutigen Engine, `std::string` und `std::vector`, Vererbung als Begriff, Grenzen der Kapselung (Theorie zusammen 18 min)
- **Bezug zu den Vorjahresfolien:** Übernommen sind Ideen, nicht Texte oder Bilder: der negative Tankinhalt als Einstieg, der Weg von Struktur und Funktionen zur Klasse, Kapselung in C mit unvollständigem Typ, Vererbung und Polymorphie als Begriffe. Neu sind die Beispiele (Netzgerät, Tank, Drehtisch, Impulszähler), die Begründung der Invariante in drei Schritten und die Betrachtung der Engine 2.0.
- **Zeitreserve:** Bei Zeitmangel werden „Kapselung in C“ und „Vererbung: ein Ausblick“ nur kurz gezeigt.
- **Fachliche Festlegungen:** C++17, übersetzt mit `g++ -std=c++17 -Wall -Wextra`; alle Beispiele sind mit GCC 13.3 und Clang 18 geprüft, die Klasse `Simulation` ist als Entwurfsskizze gekennzeichnet. Labore und Entwurf bleiben in C. Bevorzugte Begriffe: Attribut (C: Komponente), Methode, Konstruktor, Invariante ([Kursglossar](GLOSSAR.md)). Die Folien nennen keine Inhalte von Informatik II, weil dessen Modulbeschreibung hier nicht vorliegt; sie verweisen auf das Modulhandbuch.
- **Übungsblatt:** Selbststudium mit Aufgabe 3 (Klasse für Winkel, Vorzeichen von `%`) und 4 (Aussagen begründen), etwa 40 min auf Papier und 10 min am Rechner; Vertiefung 5 (Kapselung in C und C++). Kürzer als sonst, weil die Probeklausur und der Entwurf dazukommen.
- **Literatur (Gliederung):** Kap. 14 Grundlagen der OOP, Kap. 15 OOP mit C++ (Klassen & Objekte); ergänzend Stroustrup
- **Prüfungsbezug:** Verständnisfrage zu Kapselung mit geringem Gewicht; Programmieraufgaben der Klausur nur in C (Annahmen).

### Termin 12 – Wiederholung & Klausurvorbereitung (Ergänzung zur Gliederung)

- **Materialien:** [Folien](vorlesungen/12_wiederholung_klausurvorbereitung.qmd) (40 Folien), [Probeklausur](labs/probeklausur.qmd) mit Musterlösung und Selbstauswertung, [Übungsblatt 12](labs/uebungen/lab_12_wiederholung.qmd), [Quiz zu Termin 12](quizacademy/termin_12.csv) (sieben gemischte Fragen zur Selbstkontrolle vor der Klausur, kein Einsatz im Termin); Abbildungen Speicherbild und längste Folge
- **Ablauf:** Quiz 10 · Einstiegsfrage 10 · Wiederholung 25 · Besprechung der Probeklausur und Übungsaufgaben 80 · Abschluss 10 min
- **Inhalte:** Zentrale Aufgabentypen der Termine 1–11; Besprechung der vorab im Selbststudium bearbeiteten Probeklausur; Hinweise zur Klausur
- **Lernziele:** Die Studierenden können
  - typische Aufgabentypen mit einem festen Vorgehen und ohne Hilfsmittel bearbeiten;
  - ihre eigene Lösung mit einer Musterlösung vergleichen und Fehler ihrer Ursache zuordnen;
  - aus ihren Ergebnissen ableiten, was sie bis zur Klausur noch üben.
- **Einstiegsfrage:** Drei kurze Fehlerbilder: ein fehlendes Semikolon, ein Zugriff auf `a[10]` bei einem Array mit 10 Elementen, `if (x = 0)` statt `if (x == 0)`. Welcher Fehler wird beim Übersetzen gemeldet, welcher zeigt sich vielleicht erst zur Laufzeit, welcher womöglich gar nicht als Fehlermeldung?
  - Auflösung: Das fehlende Semikolon ist ein Syntaxfehler und verhindert das Übersetzen. Der Zugriff auf `a[10]` ist undefiniert und kann unbemerkt bleiben oder abstürzen. `if (x = 0)` übersetzt fehlerfrei (GCC warnt mit `-Wall`), die Bedingung ist stets falsch: ein Logikfehler. Nur Tests mit erwarteten Ergebnissen decken solche Fehler zuverlässig auf.
  - Typische Fehlvorstellung: Was der Compiler übersetzt, sei korrekt.
- **Aufbau:** Wiederholung und Besprechung wechseln sich ab. Jeder Abschnitt beginnt mit dem Vorgehen für einen Aufgabentyp (zusammen etwa 25 min mit Lernweg und Umfrage), danach folgen die Aufgabe der Probeklausur mit typischen Fehlern und, bei den beiden größten Abschnitten, eine neue Aufgabe (zusammen 80 min):
  1. Ausdrücke und Zahlen: Typ vor Wert, Vorrang, IEEE 754 → Probeklausur 2, Kurzfrage (19 min)
  2. Abläufe verfolgen: Wertetabelle, abnehmende Größe, Speicherbild → Probeklausur 3 und 4, Kurzfrage (19 min)
  3. Funktionen schreiben und testen: von der Spezifikation zum Code, fünf Muster für Arrays → Probeklausur 5 → Übung A: ersten Sprung in einer Messreihe finden (33 min, davon Übung 14)
  4. Fehler finden: Auflösung der Einstiegsfrage, fünf Fragen an fremden Code → Probeklausur 7 → Übung B: vier Fehler in einer String-Funktion (22 min, davon Übung 10)
  5. Kurz geprüft: Probeklausur 1, 6 und 8 (7 min)
- **Zeitreserve:** Die drei Folien „Kurz geprüft“ können entfallen, dann genügt der Verweis auf die Musterlösung; von den Kurzfragen genügt eine.
- **Probeklausur:** 60 min, 55 Punkte, acht Aufgaben, ohne Hilfsmittel; auf 55 min geschätzt, damit 5 min zum Lesen und Prüfen bleiben. Die letzte Seite ist eine Selbstauswertung mit Fehlerursache und passenden Übungsaufgaben. Ausgabe spätestens eine Woche vor dem Termin. Vertreten sind die Lernziele 1 bis 7 und 9; der Zustandsautomat gehört zum Entwurf. Aufgabenauswahl, Punkte und Zeiten sind eine Planungsannahme und legen die Klausur nicht fest; das steht auch auf dem Deckblatt.
- **Übungsblatt:** ergänzt Themen, die in der Probeklausur fehlen (Strings, `switch`, Struktogramm, Bits setzen, Funktionen mit Strukturen). Aufgaben 3 bis 5 im Selbststudium, etwa 45 min auf Papier.
- **Bezug zu den Vorjahresfolien:** Übernommen sind nur die Aufgabentypen (Code verfolgen, Fehler finden, kleine Programme schreiben). Alle Aufgaben und Beispiele sind neu gegenüber den Vorjahresfolien; eine Klausur des Vorjahres liegt nicht vor.
- **Selbststudium:** Selbstauswertung, gezielte Wiederholung der dort genannten Übungsaufgaben, Übungsblatt 12, Quiz zu Termin 12, Probeklausur nach einigen Tagen wiederholen
- **Prüfungsbezug:** Unmittelbare Klausurvorbereitung.

## Durchgängiges Laborprojekt „Mars Lander“

Planungsstand 04.12.2026. Am selben Tag von der Modulverantwortung bestätigt: Engine 2.0, Aufholstand bis Labor 8 und Seitenwind als Szenario-Parameter. Grundlage sind die Laborblätter der Gliederung, die Laboranweisungen 1, 2, 4, 5, 6 und 8 sowie die Testataufgabe des Vorjahres und die Vorlesungstermine 1–12 dieses Plans.

### Befunde aus dem Vorjahr

Die Laboranweisungen des Vorjahres zeigen, warum Änderungen während des Semesters rückgängig gemacht werden mussten:

- **Eingriffe in die Engine:** Studierende änderten `mars_lander_engine.c` selbst, etwa den Starttreibstoff („Zeile 165: `int fuel = 2500`“), die Schwerkraft und die Statuszeile, und mussten diese Änderungen später zurücknehmen.
- **Schnittstelle mitten im Semester erweitert:** `student_init()` kam erst in Labor 4 als „neue System-Architektur“ hinzu; Engine und Startcode mussten getauscht werden. Vorher behalf sich Labor 2 mit `static`-Variablen und einer Abfrage per `scanf` innerhalb der Steuerfunktion.
- **Inhalte vor der Vorlesung:** Labor 2 verlangte `if`, `&&`, `switch`, `static` und `sqrt`, die erst in den Terminen 3 und 5 behandelt werden.
- **Eingaben in der Simulation:** `scanf`-Abfragen, Menüs mit `strcmp` und `exit(0)` in `student_init()` verhindern automatische Testläufe und das Testat mit festen Szenarien.
- **Losgelöste Beispieldaten:** Labor 6 arbeitete mit erfundenen Strahlungswerten und einem 5×5-Raster statt mit dem Gelände `terrain[]`, das die Schnittstelle bereits bereitstellt.
- **Fachliche Unstimmigkeiten:** Die Bremswegformel in Labor 5 verwendete $a_\text{netto} = 5 \cdot \text{Stufe} - 3{,}711$; in der Engine beschleunigt Stufe $p$ aber mit $p\,\mathrm{m/s^2}$. Labor 4 nannte einen Aufruf „alle 50 ms“, die Physik rechnet in Schritten von 0,1 s.
- **Erneuter Tausch der Engine:** Labor 8 ersetzte Engine und Header durch eine „Arcade-Physik“ mit stärkeren Triebwerken, Atmosphäre, Wind, Zufallsgelände und neuen Abfragefunktionen. Schubstufen und Regler der früheren Labore passten danach nicht mehr.
- **Testat ohne Bezug zur eigenen Steuerung:** Für das Testat „Flight Recorder“ ersetzten die Studierenden ihren bisherigen Code vollständig durch einen neuen Startcode.
- **Wechsel des Beispiels:** Am Ende wechselte das Labor vom Mars Lander zu einem anderen Beispiel.

Erhaltenswert sind dagegen viele Aufgabenideen. Der Plan übernimmt sie an der Stelle, an der die Vorlesung die nötigen Sprachmittel bereitstellt:

| Idee aus dem Vorjahr | Ort im neuen Plan |
|----------------------|-------------------|
| Pair Programming mit Rollenwechsel | Labor 1–8 |
| Telemetriezeile mit Feldbreiten | Labor 2 |
| Zweipunktregler, Reserve-Warnung mit `&&`, Flugphase mit `switch` | Labor 3 |
| Treibstoffprognose mit `for`, Sturzsimulation mit `while`, Balkengrafik mit innerer Schleife | Labor 4 |
| Hilfsfunktionen mit Bodentest („Unit-Test“), Bremsweg, Modul mit Header und Include-Guard | Labor 5 |
| Landezone im Gelände suchen, Off-by-one-Fehler, Mindestbreite der Zone | Labor 6 und 9 |
| Flight Recorder: Ringpuffer aus Strukturen, chronologische CSV-Ausgabe mit Rückwärtszeit | Labor 8 |
| Flugphasen-Automat (Anflug, senkrechtes Sinken, Präzisionslandung) | Labor 9 und 10 |
| Speichersparender Datensatz mit `int8_t` und Begrenzung des Wertebereichs | Labor 10 (Zusatz) |
| Windausgleich mit gleitendem Mittelwert (Ringpuffer der Größe 5) | Labor 11 (Szenario 5) |
| KI-Nutzung mit Protokoll und Code-Review im Einzelgespräch | Entwurf ab Labor 9, Testat in Labor 12 |

### Leitlinien

1. **Ein Projekt für alle zwölf Termine.** Alle Labore einschließlich Entwurf und Testat arbeiten am Mars Lander. Neue Schwierigkeit entsteht durch Szenarien (Startposition, Treibstoff, Gelände), nicht durch ein neues Beispiel.
2. **Schnittstelle von Anfang an vollständig.** Engine und `mars_lander.h` werden vor Semesterbeginn als Version 2.0 festgelegt und enthalten alles, was ein späteres Labor braucht. Danach ändert sich die Engine nicht mehr, und Studierende ändern sie nie. Experimente wie eine andere Schwerkraft laufen über Kommandozeilenoptionen.
3. **Ausbaustufen statt Rücknahmen.** Jeder Pflichtkern hinterlässt eine Ausbaustufe, die in allen späteren Laboren erhalten bleibt (Übersicht unten). Spätere Labore strukturieren um (Funktionen, Module, Strukturen), nehmen aber keine Funktion zurück. Experimente, die nicht bleiben sollen (etwa Vollgas in Labor 1 oder `int` statt `double` in Labor 2), sind als Experiment gekennzeichnet und werden im selben Labor beendet.
4. **Keine interaktive Eingabe in der Simulation.** Die Steuerung liest keine Tastatureingaben; Startbedingungen kommen über Szenarien. `scanf` üben die Studierenden in den eigenständigen Programmen aus Teil A der Labore (etwa dem Fallrechner in Labor 2) und auf den Übungsblättern.
5. **Nur Vorausgesetztes verlangen.** Labor $n$ setzt höchstens die Vorlesungstermine bis $n$ voraus. Wo die Schnittstelle Sprachmittel früher zeigt (Zeiger in `*out_power` ab Labor 1, `Point` mit `.x` und `.y` in Labor 6), erklärt das Laborblatt die nötige Lesart lokal und verweist auf den späteren Termin.
6. **Aufholstand statt Selbsttests.** Jedes Laborpaket bis Labor 8 enthält den Pflichtstand des vorherigen Labors, damit niemand abgehängt wird; die eigene Datei bleibt der Normalfall. Ob der eigene Stand vollständig ist, zeigt eine im Laborblatt angegebene erwartete Ausgabe. Prüfprogramme (Selbsttests) enthalten weder Blätter noch Pakete (entschieden am 11.12.2026, weil sie die Studierenden eher verwirrten); die weiterhin gültigen Verträge früherer Labore (Telemetrieformat, Funktionen mit festgelegter Signatur) stehen als erwartete Ausgaben im Blatt.
7. **Feste Telemetriezeile.** Die Felder aus Labor 2 stehen dauerhaft am Anfang der Zeile; spätere Labore hängen Felder hinten an. So bleiben Ausgaben und Protokolldateien vergleichbar.
8. **Einstieg mit eigenständigem Programm.** Teil A jedes Labors mit neuen Sprachthemen ist ein neues, einfaches Programm ohne Mars Lander, das die Themen des Vorlesungstermins übt; erst die weiteren Teile wenden sie in der Steuerung an (siehe „Ablauf eines Labortermins“).

### Schnittstelle und Engine Version 2.0

Umgesetzt am 04.12.2026 in `code/engine/`; Schnittstelle, Optionen, Windmodell und Referenzregler beschreibt `code/engine/README.md`. Gegenüber dem ersten Entwurf v1.2 der Labore 1 und 2 kamen der Initialisierungs- und der Abschlussaufruf, die Szenarien, die Optionen und die Vorbelegung der Stellwerte hinzu. Die Physikzeilen, die Statuszeile und die Ergebnistexte sind unverändert; Szenario 0 liefert dieselben Zahlenwerte wie v1.2, nur die Startposition liegt jetzt in der Mitte der Landezone ($x = 3000\,\mathrm{m}$ statt am linken Rand).

| Element | Zweck | genutzt ab |
|---------|-------|-----------|
| `void student_init(double x, double y, double hs, double vs, int fuel)` | wird einmal vor dem ersten Schritt mit dem Startzustand aufgerufen; im Startcode leer. Im Animationsmodus wartet die Engine danach auf ENTER, damit Ausgaben lesbar bleiben. | Labor 1 (Zusatz), Labor 4 |
| `void student_control_logic(...)` mit unveränderten Parametern | wird alle 0,1 s Simulationszeit aufgerufen | Labor 1 |
| `*out_power` und `*out_angle` beim Aufruf mit den aktuellen Stellwerten vorbelegt | ohne Zuweisung bleibt ein Stellwert erhalten wie bei einem Stellglied; ermöglicht die Hysterese in Labor 3 ohne `static` | Labor 3 |
| `extern Point terrain[]`, `extern int terrain_points` | Geländeprofil als Punktliste, je Szenario verschieden | Labor 6 |
| `void student_finish(int ergebnis)` mit Ergebniskonstanten im Header | wird einmal nach Landung, Absturz, Signalverlust oder leerem Tank aufgerufen; im Startcode leer | Labor 8 (Blackbox) |
| Konstanten im Header: Fallbeschleunigung, Schrittweite, Grenzwerte für das Aufsetzen | gemeinsame Werte statt Zahlen im Code | Labor 3 |
| Option `--ohne-animation` | Protokoll und Endergebnis ohne Grafik, für Tests | Labor 1 |
| Option `--szenario N` | vorgegebene Startzustände und Gelände (siehe unten) | Labor 3 |
| Optionen `--start-x`, `--start-y`, `--start-hs`, `--start-vs`, `--treibstoff`, `--schwerkraft` mit Bereichsprüfung; Übersicht mit `--hilfe` | eigene Randfälle und Experimente ohne Eingriff in die Engine; sie überschreiben die Werte des gewählten Szenarios. Ein Startpunkt auf oder unter dem Gelände wird abgelehnt. `--schwerkraft` dient nur Experimenten (Labor 1): Die Steuerung kann die eingestellte Schwerkraft nicht abfragen, deshalb verwenden Testprotokoll und Testat die Marsschwerkraft (entschieden am 04.12.2026) | Labor 1 (Zusatz), Labor 11 |
| Option `--ergebnis-json`: Endergebnis zusätzlich als JSON-Zeile, mit `--ohne-animation` die letzte Zeile der Ausgabe (Ergebnis, Code, Szenario, Zeit, Endzustand); ungültige Optionen enden mit Rückgabewert 2 | automatischer Testlauf aller Steuerungen im Testat | Labor 11 |
| Seitenwind als Szenario-Parameter (`--wind W`) mit Messfunktion `wind_messen()`, standardmäßig 0 | Windbeschleunigung $0{,}05\,\mathrm{s^{-1}} \cdot w$ mit $w = w_0\,(1 + 0{,}25 \sin(2\pi t / 7\,\mathrm{s}))$ plus einer deterministischen Störung von höchstens $\pm 1\,\mathrm{m/s}$ je Schritt (vereinfacht: unabhängig von der Geschwindigkeit der Sonde). Ohne Wind ist die Physik unverändert; die Statuszeile zeigt den Wind nur, wenn er gesetzt ist | Labor 11 |

Öffentliche Szenarien (`--szenario N`), kalibriert mit den Referenzreglern in `code/engine/referenz/`:

| Nr. | Startzustand | Gelände | Zweck |
|----:|--------------|---------|-------|
| 0 | $x = 3000\,\mathrm{m}$ (Mitte der Landezone), $2700\,\mathrm{m}$, $1500\,\mathrm{l}$, in Ruhe | Standardgelände, Landezone 2500–3500 m in 100 m Höhe | Labor 1–8, Labor 2 mit den Werten des Laborblatts |
| 1 | wie 0, aber $300\,\mathrm{l}$ Treibstoff | Standardgelände | Reserve-Warnung, Bremsweg, sparsamer Regler (Labor 3–5) |
| 2 | $x = 1500\,\mathrm{m}$ (1000 m links der Landezone), in Ruhe | Standardgelände | Horizontalflug nach rechts (Labor 10) |
| 3 | $x = 5500\,\mathrm{m}$ (2000 m rechts der Landezone), $h_s = -30\,\mathrm{m/s}$ | Standardgelände | Horizontalflug mit Abbremsen (Labor 10) |
| 4 | wie 0 | drei ebene Abschnitte: 800–1100 m (300 m, zu schmal), 2200–2800 m in 300 m Höhe, 4300–5500 m in 200 m Höhe; Start über einem Hang | Geländeanalyse und Auswahl der Landezone (Labor 6, 9, 10) |
| 5 | wie 2, mit Seitenwind $w_0 = -6\,\mathrm{m/s}$ (von rechts) | Standardgelände | Windausgleich (Labor 11) |

Ergebnisse der Kalibrierung (GCC 13.3, Linux). Der Test `tests/test_mars_lander_engine.py` prüft Ergebnis, Flugzeit und Resttreibstoff aller Einträge sowie die Windfälle; er läuft mit den übrigen Tests in der CI und wird übersprungen, wenn kein `gcc` vorhanden ist:

| Regler | Sz. 0 | Sz. 1 | Sz. 2–5 |
|--------|-------|-------|---------|
| Fallschirm aus Labor 1 (Vollgas unter $-20\,\mathrm{m/s}$) | gelandet nach 131,9 s, 1030 l Rest | Treibstoff leer in 1019 m Höhe | – |
| Hysterese mit Schwellen $-38/-30\,\mathrm{m/s}$ (Labor 3, Zusatzaufgabe; Pflicht ist $-30/-20$) | gelandet, 1235 l Rest | gelandet, 35 l Rest | Absturz: Landezone verfehlt bzw. zu schnell horizontal |
| Bremsweg (Referenzregler; Parameter abweichend von der Musterlösung zu Labor 5) | gelandet, 1323 l Rest | gelandet, 123 l Rest | Absturz wie oben |
| Ausbau wie Labor 10/11 (Zonenwahl, Horizontalflug, Windvorsteuerung) | gelandet | gelandet, 103 l Rest | alle gelandet, 1143–1243 l Rest |

Szenario 1 trennt Regler nach der Flugdauer: Im senkrechten Flug beträgt der Verbrauch $V = g\,T - |v_\text{Aufsetzen}|$ (Liter, $T$ in s), unabhängig davon, wie der Regler schaltet. Wer wie der Fallschirm-Regler langsam sinkt, fliegt lange und verbraucht zu viel; wer lange schnell fällt und spät bremst, kommt mit 300 l aus. Eine Hysterese spart also keinen Treibstoff, sie verhindert das Flattern. Die Szenarien 2–5 verlangen Horizontalflug bzw. Zonenwahl. Ohne Windvorsteuerung landet der Ausbau-Regler in Szenario 5 ebenfalls (1163 l Rest), weil die Rückführung der Horizontalgeschwindigkeit den Wind ausregelt; ein Regler ohne diese Rückführung driftet dagegen ab (Hysterese in Szenario 0 mit `--wind -6`: Absturz bei $x = 2275\,\mathrm{m}$ mit $-20{,}8\,\mathrm{m/s}$ seitwärts). Die Referenzregler dienen nur der Kalibrierung und sind nicht die Musterlösungen der Labore. Für das Testat legt die Modulverantwortung weitere, nicht veröffentlichte Startzustände fest, die über dieselben Optionen gestartet werden.

### Ausbau der Steuerung über das Semester

| Labor | Woche | Vorlesung | Neue Ausbaustufe, die bleibt | Neue Dateien |
|------:|:-----:|-----------|-------------------------------|--------------|
| 1 | 1 | T1 | Projekt übersetzt; Steuerfunktion setzt den Schub | — |
| 2 | 2 | T2 | Telemetriezeile mit Zeit, Höhe, Abstand, Geschwindigkeit | `fallrechner.c` (eigenständig) |
| 3 | 3 | T3 | Zweipunktregler mit Hysterese, Reserve-Warnung | — |
| 4 | 4 | T4 | Vorflugprognose in `student_init()`: Reichweite des Treibstoffs, Aufprall ohne Bremsen | — |
| 5 | 5 | T5 | Physikfunktionen mit Spezifikation im Modul; Regler nach Bremsweg | `lander_physik.c`, `lander_physik.h` |
| 6 | 6 | T6 | Geländeanalyse: Landezone, Geländehöhe unter der Sonde; Statustext zur Landezone vor dem Flug (ab Labor 9 im ersten Schritt der Phase `SEARCH`) | — |
| 7 | 7 | T7 | Ausgabeparameter; Schubrampe „Sanftes Aufsetzen“ | — |
| 8 | 8 | T8 | Sondenzustand als Struktur, Übergabe per Zeiger; Blackbox als Ringpuffer | `steuerung.h` |
| 9 | 9 | T8, T9 | Zustandsautomat; ebene Abschnitte als Array von Strukturen, Auswahl der Landezone durch Suche; Entwurf beginnt | — |
| 10 | 10 | T9, T10 | Horizontalflug zur Landezone; Parameter als `#define`; Warnungen als Bits in einem Byte | — |
| 11 | 11 | T10 | Testprotokoll mit Randfällen; Feinabstimmung | eigenes Testprotokoll |
| 12 | 12 | alle | Testat | — |

Der Übersetzungsbefehl ändert sich nur einmal, in Labor 5 um die Datei `lander_physik.c`; das ist dort Lernziel (getrennte Übersetzung, Termin 5).

## Labortermine im Detail

Aufgaben und didaktische Ziele stammen aus den Blättern „Labor_mit_Testat“ und „Labor“ der Gliederung; die beiden Doppeltermine der Gliederung (Labor 6 und 9) sind auf je zwei Wochen verteilt, sodass jede Woche eine eigene Aufgabenstellung hat. Voraussetzungen, Ausbaustufen, Ergebnisse und Hinweise sind ergänzende Planung. Die Laboraufgaben werden am Rechner mit GCC bearbeitet; Zuordnung zur Gliederung: Labor 1–5 unverändert, Labor 6 und 7 der Gliederung → Labor 6 (Arrays) und Labor 7 (Zeiger, Aufgabe „Sanftes Aufsetzen“ des Blatts „Labor“), Telemetrie-Paket → Labor 8, Zustandsautomat → Labor 9, Projektwerkstatt → Labor 10 und 11, Review & Testat → Labor 12.

### Labor 1 – „Hello Mars“ & Toolchain (Woche 1, 2 UE)

- **Materialien:** [Laborblatt 1](labs/lab_01_hello_mars.qmd) mit Installationsanleitung, Hello World und Musterlösung; Startcode [code/labs/lab_01_hello_mars/](code/labs/lab_01_hello_mars/README.md)
- **Voraussetzung:** Termin 1; Installation von GCC und VS Code mit Hello World vorab im Selbststudium
- **Aufgabe:** Teil A „Hello World im Detail“ (eigenständiges Programm): Startmeldung über drei Zeilen mit zwei `printf`-Aufrufen, Werkzeugkette mit `-E`, `-S`, `-c` und Binden Schritt für Schritt, nur neu binden ohne neu zu übersetzen (alter Text erscheint), je ein Fehler im Präprozessor (`studio.h`), im Compiler (fehlendes Semikolon) und im Linker (`mian`) mit dem ersten scheiternden Schritt; Teil B Mars Lander übersetzen und binden (`gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm`), Absturz beobachten, zwei Linkerfehler durch eine fehlende Quelldatei; Teil C `*out_power = 5` setzen (Vollgas), Kontrolle am Endergebnis von `--ohne-animation` („Signal verloren“ nach 21,6 s); Teil D Zusatzaufgaben (Schwebeflug, Fallschirm mit `if`, andere Schwerkraft über `--schwerkraft`, Startmeldung in `student_init()`)
- **Pflichtkern:** A (20 min), B (20 min), C (15 min); die Handrechnung in C und Teil D sind „falls Zeit“ bzw. Zusatz
- **Didaktisches Ziel:** Die Werkzeugkette beherrschen; Fehlermeldungen dem Werkzeug zuordnen; verstehen, dass mehrere Dateien zu einem Programm gebunden werden (Modularisierung)
- **Arbeitsweise:** Teil A und B jede Person am eigenen Rechner, Teil C und D im Pair Programming; Übernahme auf den eigenen Rechner
- **Ergebnis:** Lauffähige Werkzeugkette; erweiterte Startmeldung; drei Fehlermeldungen ihrem Werkzeug zugeordnet; Absturz verhindert; Erklärung, warum beide Quelldateien im Befehl stehen müssen
- **Abgrenzung zum Übungsblatt 1:** Aufgabe 2 ordnet vorgegebene Meldungen zu, Aufgabe 7 deutet die Zwischendateien (Zeilenzahl, `puts`, Dateigrößen); Teil A fragt nach Kommentaren, veralteten Objektdateien und dem Schritt, an dem ein Fehler die Kette anhält
- **Ausbaustufe:** Projekt übersetzt, Steuerfunktion setzt den Schub; Vollgas ist ein Experiment, das Labor 2 bewusst durch den freien Fall ersetzt
- **Anpassung an Engine 2.0 (umgesetzt):** Startcode mit leeren Funktionen `student_init()` und `student_finish()`; Zusatzaufgabe Level 3 über `--schwerkraft` statt über einen Eingriff in die Engine, Level 4 als Startmeldung in `student_init()` statt einer geänderten Statuszeile
- **Hinweis:** Die Zeile `*out_power = 4` aus dem Vorjahreskommentar ist durch Vollgas 5 ersetzt (laut Laboranweisung des Vorjahres). Unter Windows (w64devkit, Terminal in VS Code) vom Lehrenden am 04.12.2026 ausgeführt: Startcode mit Startmeldung „Startklar“ läuft, Animation bei großem Terminal stabil. Als Linkerfehler dient `mian` statt eines falsch geschriebenen `printf`, weil ein unbekannter Funktionsaufruf ab GCC 14 (aktuelle w64devkit-Versionen) bereits ein Compilerfehler ist.

### Labor 2 – Der freie Fall (Woche 2, 2 UE)

- **Materialien:** [Laborblatt 2](labs/lab_02_freier_fall.qmd) mit Musterlösung; Startcode [code/labs/lab_02_freier_fall/](code/labs/lab_02_freier_fall/README.md)
- **Voraussetzung:** Termin 2
- **Aufgabe:** Die Sonde fällt ungebremst. Geschwindigkeit (`vs`) und Höhe (`y`) mit `printf` protokollieren („Telemetrie“) und die Distanz zum Boden (`y - boden_y`) berechnen
- **Umsetzung:** Teil A Fallrechner mit `scanf` und Rückgabewertprüfung als eigenständiges Programm (erwartete Ausgaben für `2600`, `100`, `0` und `abc` im Blatt); Teil B Telemetriezeile mit Feldbreite und Einheiten, Umleitung in eine Datei; Teil C Abstand und Flugzeit $t = -v_s/g$, Vergleich der Simulation mit dem Fallrechner aus Teil A ($37{,}43\,\mathrm{s}$, $138{,}9\,\mathrm{m/s}$); Teil D `int` statt `double` (Abschneiden gegenüber Runden, Gedankenexperiment „Sonde bleibt stehen“, Rückkehr zu `double`); Teil E Zusatzaufgaben (Vorhersage der Aufprallgeschwindigkeit, Fallrechner mit Anfangsgeschwindigkeit)
- **Pflichtkern:** A, B, C und D je etwa 15 min, Ergebnissicherung (10 min); der Animationslauf in B, die negative Null in C, die Formatwarnung in D sowie Teil E sind als „falls Zeit“ bzw. Zusatz gekennzeichnet
- **Kontrolle:** Vier Kontrollzeilen der Telemetrie (t = 0,0, 0,1, 0,2 und 10,0 s) im Blatt; stimmen sie Zeichen für Zeichen, ist der Stand vollständig für Labor 3
- **Didaktisches Ziel:** Debugging durch Logging; verstehen, dass `double` für physikalische Größen nötig ist
- **Arbeitsweise:** Pair Programming mit Rollenwechsel; Übernahme auf den eigenen Rechner
- **Ausbaustufe:** Telemetriezeile mit Zeit, Höhe, Abstand und Geschwindigkeit; ihr Format bleibt in allen späteren Laboren am Anfang der Zeile
- **Anpassung an Engine 2.0 (umgesetzt):** neue Engine und leere Funktionen `student_init()` und `student_finish()` im Startcode; Szenario 0 liefert dieselben Werte wie v1.2; Hinweis auf das Weiterarbeiten in der eigenen Datei und den Aufholstand
- **Ergebnis:** Fallrechner, der ungültige Eingaben abweist; formatierte Telemetrieausgabe mit Einheiten, die mit den Kontrollzeilen übereinstimmt; Begründung, warum `vs` nicht vom Typ `int` sein darf

### Labor 3 – Der Fallschirm (Woche 3, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_03_fallschirm.qmd), Startcode mit Programm `bodenkontakt.c` und Aufholstand (Pflichtstand Labor 2) unter `code/labs/lab_03_fallschirm/`
- **Voraussetzung:** Termin 3 (Bedingungen, `if`/`else`, `switch`, Hysterese)
- **Pflichtkern:** Zweipunktregler: „Wenn die Vertikalgeschwindigkeit unter einen Schwellwert fällt, Vollgas (Stufe 5; die Gliederung nennt 4), sonst 0“. Verhalten im Szenario 0 beobachten, das Flattern ohne Hysterese in der Telemetrie nachweisen (Wechsel der Schubstufe in etwa jedem zweiten Schritt) und mit zwei Schwellwerten beseitigen. Den Schaltzustand liefert die Vorbelegung von `*out_power`: Zwischen den Schwellwerten wird nichts zugewiesen, die Stufe bleibt. Reserve-Warnung: Unterschreitet `fuel` einen Grenzwert, hängt die Telemetrie „RESERVE“ an; Schub nur, solange Treibstoff vorhanden ist (`&&`).
- **Zusatz:** Flugphase nach Höhe über Grund mit `if`/`else if` bestimmen und mit `switch` als Text ausgeben; Szenario 1 (wenig Treibstoff) mit verschiedenen Schaltschwellen fliegen und den Verbrauch vergleichen: Im senkrechten Flug gilt $V = g\,T - |v_\text{Aufsetzen}|$ (in Litern, da Stufe $p$ je Sekunde $p$ Liter verbraucht und mit $p\,\mathrm{m/s^2}$ beschleunigt); wer langsam sinkt, verbraucht mehr.
- **Umsetzung:** Teil A Aufsetzerkennung `bodenkontakt.c` als eigenständiges Programm: Höhe über Grund und zwei Kontaktsensoren der Landebeine einlesen, Eingabeprüfung als eine Bedingung mit `||` (`scanf` links), Statuscode mit einer `else if`-Kette, deren Reihenfolge entscheidet, Ausgabe mit `switch`; Bezug zum Verlust des Mars Polar Lander 1999. Teil B Zweipunktregler mit einem Schwellwert (−25 m/s), Telemetrie um `Schub` erweitert, Flattern nachweisen (517 Schubwechsel, davon 259 Einschaltvorgänge in Szenario 0); dabei zeigt sich, dass die Flugzeit $t = -v_s/g$ aus Labor 2 nur im freien Fall gilt. Teil C Flugzeit als Variable außerhalb der Funktion zählen (`double flugzeit`, um `SCHRITTWEITE` erhöht); das Laborblatt erklärt die nötige Lesart lokal, Gültigkeitsbereich und Lebensdauer folgen in Termin 5 – bewusste Ausnahme von Leitlinie 5, weil die Zeit sonst falsch wäre. Teil D Hysterese mit Einschaltschwelle −30 m/s und Ausschaltschwelle −20 m/s über die Vorbelegung von `*out_power` (10 statt 259 Einschaltvorgänge, gleicher Verbrauch); Grenzfälle −30,0 und −20,0 am Code vorhersagen. Teil E Reserve-Warnung unter 100 l und Schub nur bei vorhandenem Treibstoff (`vs < -30.0 && fuel > 0` bzw. `vs > -20.0 || fuel <= 0`). In Szenario 1 endet der Flug mit dieser Bedingung als Absturz statt mit „Treibstoff leer“: Die Engine meldet bei 0,5 l Rest schon `fuel = 0` (ganze Liter), die Steuerung schaltet ab, und die Sonde fällt aus 574 m Höhe (474 m über der Landezone). Das Laborblatt nutzt den Effekt als Frage zum Abschneiden aus Labor 2. Teil F Zusatz.
- **Pflichtkern und Zeit:** A 18, B 12, C 8, D 12, E 12 min (zusammen etwa 62 min) und Ergebnissicherung; mehrere Fragen sind „falls Zeit“
- **Kontrolle:** erwartete Telemetriezeilen und Endergebnisse für jeden Teil im Blatt; Einschaltvorgänge werden mit der Suche nach dem regulären Ausdruck `Schub = 0.*\n.*Schub = 5` in VS Code gezählt
- **Ausbaustufe:** Regler in `student_control_logic`, Reserve-Warnung in der Telemetrie, gezählte Flugzeit
- **Didaktisches Ziel:** Erste Regelungstechnik; Bedingungen aus einer Anforderung formulieren; Flattern eines Zweipunktreglers erkennen und begründet beheben
- **Ergebnis:** Aufsetzerkennung, die alle Testeingaben des Blatts richtig einordnet; Landung im Szenario 0 mit zulässiger Geschwindigkeit; Telemetrieauszug, der das Flattern und seine Beseitigung zeigt
- **Bezug zum Vorjahr:** Reserve-Warnung, `&&` und `switch` aus dem früheren Labor 2 sind hierher verlegt, weil Termin 3 sie einführt. Die Reservegrenze kommt als Konstante statt per `scanf`.

### Labor 4 – Treibstoff-Vorhersage (Woche 4, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_04_treibstoff_vorhersage.qmd), Startcode mit Programm `verlustleistung.c` und Aufholstand (Pflichtstand Labor 3) unter `code/labs/lab_04_treibstoff_vorhersage/`
- **Voraussetzung:** Termin 4 (`while`, `do`-`while`, `for`, verschachtelte Schleifen); Programm aus Labor 2 für den Vergleich in Teil D
- **Pflichtkern:** In `student_init()` vor dem Flug eine Vorflugprognose ausgeben: (a) mit einer `for`-Schleife, ob der Treibstoff für 10 s Vollgas reicht, und mit einer `while`-Schleife, wie lange er bei Vollgas insgesamt reicht; (b) mit einer `while`-Schleife einen freien Fall im Schrittverfahren der Engine (0,1 s, erst Geschwindigkeit, dann Höhe) bis zum Boden simulieren und die Aufprallgeschwindigkeit vorhersagen. Die Vorhersage für Szenario 0 muss mit dem in Labor 2 beobachteten Wert übereinstimmen.
- **Umsetzung:** Teil A Verlustleistung eines Widerstands `verlustleistung.c` als eigenständiges Programm: Widerstand (10–1000 Ω) mit `do`-`while` und Rückgabewertprüfung einlesen, Tabelle von Strom und Leistung für 0–12 V mit `for` und `int`-Zähler, mit `while` die Spannung suchen, ab der 0,25 W überschritten werden (Grenzfall 16 Ω genau auf 2,0 V deckt `<` statt `<=` und einen Gleitkommazähler auf). Teil B `student_init()` füllen: Kopfzeile, Flugzeit zurücksetzen (Anfangszustand des Flugs statt Initialisierung beim Programmstart; heute ohne sichtbaren Unterschied, bereitet Lebensdauer in Termin 5 vor) und Zählschleife mit `break` über 100 Schritte zu je 0,5 l, Grenzfälle 50 l und 49 l. Teil C Brenndauer mit `while`, abnehmende Größe $2 \cdot$ `rest`; die Frage nach `do`-`while` am leeren Tank (`--treibstoff 0`) zeigt, warum die kopfgesteuerte Schleife richtig ist. Teil D freier Fall im Schrittverfahren der Engine bis 100 m; die Prognose stimmt exakt mit Labor 2 überein (37,4 s, 138,8 m/s, 374 Schritte). Geschätzt A 20, B 15, C 10, D 15 min; mehrere Fragen sind als „falls Zeit“ markiert.
- **Kontrolle:** Testeingaben mit Randfällen für Teil A, erwartete Prognosezeilen für Szenario 0, `--treibstoff 42`, 3 l, 0 l, Szenario 1 und `--start-y 1000`; die Entscheidung für den Aufholstand fällt am erwarteten Endergebnis des Labor-3-Stands
- **Zusatz:** Randfall leerer Tank in der Engine deuten (`--treibstoff 0`); mit `do`-`while` vorhersagen, wie viele Schritte Vollgas die Sonde braucht, um von −40 m/s auf 0 abzubremsen (mindestens ein Schritt); Höhenprofil der Prognose mit einer inneren Schleife als Balkendiagramm aus Zeichen
- **Ausbaustufe:** Vorflugprognose in `student_init()`
- **Didaktisches Ziel:** Simulation in der Simulation; Schleifen für Berechnungen nutzen, nicht nur für den Programmablauf; Schleifenbedingung und Randfall begründen
- **Ergebnis:** Tabelle und Grenzspannung für die Testwiderstände; Prognose mit geprüftem Randfall; Vergleich Prognose, Simulation und Fallrechner aus Labor 2
- **Bezug zum Vorjahr:** Die Startfreigabe mit `do`-`while` und `scanf` entfällt (keine Eingabe in der Simulation); `do`-`while` wird stattdessen im Pflichtteil am leeren Tank (als falsche Wahl) und in der Bremsprognose (als passende Wahl) geübt. `student_init()` gibt es seit Labor 1 (dort nur in einer Zusatzaufgabe genutzt) und wird hier erstmals im Pflichtteil gefüllt.

### Labor 5 – Refactoring: Der Flugcomputer (Woche 5, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_05_flugcomputer.qmd), Startcode mit Programm `heizung.c` und Modul `widerstand.h`/`widerstand.c` (Gerüst), vorgegebenem Header `lander_physik.h`, Gerüst `lander_physik.c` und Aufholstand (Pflichtstand Labor 4) unter `code/labs/lab_05_flugcomputer/`
- **Voraussetzung:** Termin 5 (Funktionen, Spezifikation, Gültigkeitsbereich, `static`, Header und Include-Guards)
- **Pflichtkern:** Hilfsfunktionen mit festgelegten Signaturen und kurzer Spezifikation (Eingaben mit Einheiten, Rückgabe, Vorbedingung) schreiben, etwa Gesamtgeschwindigkeit, Abstand über Grund und Bremsweg $s = v^2 / (2\,(p - g))$ für Schubstufe $p$ (nur für $p > g$ definiert; sonst Fehlerwert laut Spezifikation). Die Funktionen in das Modul `lander_physik.c` mit Header `lander_physik.h` verschieben und Labor 2–4 auf sie umstellen; Regressionstest: Telemetrie und Prognose bleiben gleich. Danach den Regler verbessern: Bremsen erst, wenn der Abstand über Grund den Bremsweg plus Sicherheitsabstand unterschreitet.
- **Umsetzung:** Teil A eigenes Modul am eigenständigen Programm `heizung.c`: Include-Guard, Prototyp aus vorgegebener Spezifikation und Definition von `parallelschaltung` (Vorbedingung $r_1, r_2 > 0$, Fehlerwert −1,0) in `widerstand.h`/`widerstand.c`, gemeinsam und getrennt übersetzen (`gcc -c`, Binden, Linkerfehler bei fehlender Objektdatei); erwartete Ausgabe zweier Heizwiderstände je 24 Ω an 28 V im Blatt. Teil B die drei Funktionen nach Spezifikation in `lander_physik.c` (Testfalltabelle mit Handrechnung, z. B. `bremsweg(40, 5)` ≈ 620,6 m, Fehlerwert −1,0 für Stufen 0–3), geprüft mit vorübergehenden Kontrollausgaben in `student_init()`; Teil C Steuerung auf `abstand_ueber_grund` umstellen und Regressionstest (Telemetrie vor und nach dem Umbau mit `diff` bzw. `fc.exe` vergleichen; nach dem Umbau byte-gleich; vergessene Kontrollausgaben fallen dabei auf); Teil D Regler nach Bremsweg mit Sicherheitsabstand 100 m; die Hysterese aus Labor 3 bleibt als zweite Phase ab dem Bremspunkt erhalten. Geschätzt A 20, B 15, C 10, D 20 min. Gemessen (GCC 13.3): Bremspunkt in Szenario 0 bei 18,7 s; Landung nach 66,3 s mit 1276 l Rest (Labor 4: 106,6 s, 1133 l), in Szenario 1 mit 76 l Rest (Labor 4 stürzt ab). Die Kalibrierungswerte „Bremsweg wie Labor 5“ (1323/123 l) stammen vom Referenzregler mit anderen Parametern.
- **Kontrolle:** erwartete Ausgabe von `heizung`, Testfalltabelle mit Handrechnung, `diff` der Telemetrie vor und nach dem Umbau, Endzustände des neuen Reglers; die Entscheidung für den Aufholstand fällt an den erwarteten Anfangs- und Endzeilen der Ausgabe vor dem Umbau
- **Zusatz:** Treibstoffverbrauch des neuen Reglers mit dem aus Labor 3 vergleichen (Szenarien 0 und 1); weitere Funktion `bremszeit` im Modul, geprüft mit Kontrollausgaben; Prognose des Bremspunkts
- **Ausbaustufe:** Modul `lander_physik.c/.h`; Regler nach Bremsweg. Der Übersetzungsbefehl enthält ab hier `lander_physik.c`.
- **Didaktisches Ziel:** Clean Code und Modularisierung; physikalische Formeln mit Einheiten in Funktionen kapseln; Verhalten durch Kontrollausgaben, Handrechnung und Regressionstest absichern
- **Ergebnis:** Lauffähiges Programm aus zwei Modulen, gemeinsam und getrennt übersetzt; Physikfunktionen, die die Werte der Testfalltabelle liefern; gleiches oder besseres Flugverhalten bei übersichtlicherer Struktur
- **Bezug zum Vorjahr:** Die Bremswegformel ist an das Schubmodell der Engine angepasst (Stufe $p$ beschleunigt mit $p\,\mathrm{m/s^2}$; nur die Stufen 4 und 5 bremsen). Der Header `lander_physik.h` ist vorgegeben, damit alle mit derselben Schnittstelle arbeiten. Teil A wiederholt die Formel $P = U^2/R$ aus Labor 4 bewusst nur als vorgegebenes Muster `leistung`; geübt wird das Modul, nicht die Formel.

### Labor 6 – Scan the Planet (Woche 6, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_06_scan_the_planet.qmd) mit Musterlösung; Startcode mit Programm `solarertrag.c`, ergänzter vorgegebener Header `lander_physik.h` (neue Funktion `gelaende_hoehe`) und Aufholstand (Pflichtstand Labor 5) unter `code/labs/lab_06_scan_the_planet/`
- **Voraussetzung:** Termin 6 (Arrays, Grenzen, Zeichenketten, `snprintf`); Zugriff auf `terrain[i].x` und `terrain[i].y` erklärt das Laborblatt lokal, Strukturen folgen in Termin 8
- **Teil A (eigenständiges Programm, 22 min):** `solarertrag.c`: 12 Stundenwerte der Leistung eines Solarmoduls (6 bis 18 Uhr, didaktische Annahme) in einem initialisierten Array; Anzahl mit `sizeof` selbst bestimmen, Spitzenstunde als Maximum mit Index, Tagesenergie 2387 Wh; Frage nach dem Anteil vor 12 Uhr (Indizes 0 bis 5, 981 Wh, etwa 41 %; mit `<=` 1308 Wh) als Off-by-one-Frage; eine Funktion `balken(char text[], int groesse, int laenge)` mit Grenzprüfung und Nullzeichen; eine Zusammenfassung mit `snprintf` in ein vorgegebenes Array mit 32 Elementen, das Programm erkennt die Kürzung selbst am Rückgabewert, die nötige Größe für die Werte dieses Tages ist 36
- **Pflichtkern (Mars Lander):** Teil B (21 min) in `student_init()`: Geländepunkte als Kontrollausgabe (falls Zeit), ebene Abschnitte (benachbarte Punkte mit gleicher Höhe, Schleifengrenze `terrain_points - 1`) in drei Arrays für linke und rechte Grenze und Höhe mit `GELAENDE_MAX` Elementen, breitesten Abschnitt als Landezone wählen und mit `LANDEZONE_MIN_BREITE` vergleichen; die Zone steht in globalen Variablen `zone_gefunden`, `zone_links`, `zone_rechts`, `zone_hoehe`, ein Statustext mit `snprintf` wird einmal vor dem Flug ausgegeben. Teil C (19 min): `gelaende_hoehe(Point gelaende[], int n, double x)` im Modul `lander_physik` (lineare Interpolation, Fehlerwert −1,0 außerhalb des Geländes) nach vorgegebener Spezifikation, Kontrollwerte aus einem Array `test_x[]` mit einer Schleife ausgeben; Abstand im Flug und Vorflugprognose rechnen damit; Regressionstest: Szenario 0 und 1 byte-gleich, Szenario 4 ändert sich (Bremsbeginn 17,0 s statt 18,7 s)
- **Zusatz (Teil D):** Entfernung zu den Zonen in Szenario 4; Geländeprofil als Zeichengrafik; gleitender Mittelwert der letzten Geschwindigkeiten durch Verschieben im Array
- **Kontrolle:** erwartete Ausgaben im Blatt (Programm aus Teil A vollständig, Geländeanalyse und Statustext für Szenario 0 und 4, Endzustände); die Aufholstand-Entscheidung fällt an der erwarteten Ausgabe des Labor-5-Stands (66,3 s, 1276 l bzw. 76 l). Der Off-by-one-Fehler `k < terrain_points` ist an keiner Ausgabe zu erkennen, weil `terrain` 32 Elemente hat; Frage B a) und die Ergebnissicherung decken ihn auf.
- **Ausbaustufe:** Geländeanalyse mit Landezone in globalen Variablen; Statustext zur Landezone vor dem Flug; Abstand über dem tatsächlichen Gelände. Die Telemetriezeile bleibt unverändert; `abstand_ueber_grund` und `LANDEZONE_HOEHE` verwendet die Lösung nicht mehr, sie bleiben im Header erhalten.
- **Didaktisches Ziel:** Datenanalyse an einem Array, das die reale Welt repräsentiert; Grenzfehler (Off-by-one-Fehler, „Zaunpfahlfehler“) vermeiden
- **Ergebnis:** Programm aus Teil A, das die Kürzung selbst meldet; Landezone 2500–3500 m (Szenario 0) und 4300–5500 m in 200 m Höhe (Szenario 4); gleiche Landung in Szenario 0 und 1 wie in Labor 5
- **Hinweis für spätere Labore:** Labor 7 baut die Suche auf eine Funktion mit Ausgabeparametern um und nutzt dafür die Variablen `zone_*`; Labor 9 macht aus den drei parallelen Arrays ein Array von Strukturen.
- **Bezug zum Vorjahr:** Echtes Gelände statt erfundener Strahlungs- und Rasterdaten. Das Kommandomenü mit `strcmp` entfällt; Zeichenketten werden für Statustexte genutzt.

### Labor 7 – Sanftes Aufsetzen (Woche 7, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_07_sanftes_aufsetzen.qmd) mit Musterlösung; Startcode mit Programm `adc.c`, vorgegebenem Header `lander_physik.h` (neue Deklaration `finde_landezone`) und Aufholstand (Pflichtstand Labor 6 mit TODOs für `finde_landezone` und `schubrampe`) unter `code/labs/lab_07_sanftes_aufsetzen/`
- **Voraussetzung:** Termin 7 (Adressen, `%p` mit `(void *)`, Zeigerparameter, Ausgabeparameter mit Status, Array-Parameter als Zeiger, `(*p)++` gegenüber `*p++`)
- **Vorbereitung zu Hause (ca. 25 min):** Stand aus Labor 6 übernehmen, Ausgaben von Szenario 0, 1 und 4 als Vergleich sichern; Pflichtkern (a): Speicherbild zu `*out_power = 5` an einem Ausschnitt der Engine (`req_power`)
- **Teil A (eigenständiges Programm, 19 min):** `adc.c`: `int adc_umrechnen(int roh, double *spannung, double *prozent)` für einen 10-Bit-Analog-Digital-Umsetzer (1024 Stufen, Referenzspannung 4,096 V als Annahme, eine Stufe 4 mV); ungültige Rohwerte liefern 0 und lassen die Ausgabeparameter unverändert; eine Funktion `zeige_adresse(double *p)` gibt `p` und `&p` mit `%p` aus und macht sichtbar, dass der Parameter eine Kopie der Adresse ist. Erwartete Ausgabe u. a. `512: 2.048 V, 50.0 %` und `1024: ungueltig, Anzeige bleibt 4.092 V`. Abweichung vom ursprünglichen Vorschlag `widerstaende.c`, weil Labor 5, Teil A bereits Reihen- und Parallelschaltung verwendet
- **Pflichtkern (Mars Lander):** Teil B (24 min): `int finde_landezone(Point gelaende[], int n, double *links, double *rechts, double *hoehe)` im Modul `lander_physik` ersetzt die Suche aus Labor 6; Rückgabewert 1 bei gefundener Zone, sonst 0 ohne Schreiben; eine im Blatt vorgegebene Kontrollschleife mit verkürztem `n` deckt typische Fehler auf (`terrain_points` statt `n`; `terrain` statt `gelaende` verrät nur die Warnung zum unbenutzten Parameter); Regressionstest: Szenario 0 und 4 unverändert gegenüber Labor 6. Teil C (21 min): `void schubrampe(int *stufe, int ziel)` in `student_control.c` (`stufe` als Ein- und Ausgabeparameter spezifiziert) führt die vorbelegte Stufe um höchstens eine Stufe je Schritt an das Ziel heran; der Regler weist eine globale Variable `zielstufe` zu und ruft `schubrampe(out_power, zielstufe)` ohne `&` auf. Pflicht zusammen 64 min
- **Messwerte mit Rampe (GCC 13.3):** Szenario 0 landet nach 64,7 s mit −26,1 m/s und 1286 l (Labor 6: 66,3 s, −22,0 m/s, 1276 l); Szenario 1 landet mit 86 l (Labor 6: 76 l); Szenario 4 stürzt wie in Labor 6 ab (58,4 s, −25,7 m/s). Die Rampe glättet den Schubverlauf, macht das Aufsetzen aber härter, weil der Bremspunkt sofortiges Vollgas annimmt (erstes Abschalten bei 183,1 m statt 235,7 m Abstand). Die Studierenden messen zuerst selbst; Pflicht ist die qualitative Erklärung, die Rechnung mit $v^2$ ist „falls Zeit“. Frage C c) (falls Zeit) passt die Auslegung an: Mit `bremsweg(v + 1.0, 5)` landet Szenario 0 nach 66,1 s mit −23,3 m/s und 1278 l. Ein wirklich sanftes Aufsetzen (−7,6 m/s) zeigt Zusatz Level 3
- **Zusatz (Teil D):** Level 1 Flugzeit über Ausgabeparameter in Minuten und Sekunden zerlegen; Level 2 Rampe mit wählbarer Schrittweite 1 bis 5; Level 3 sanfter Endanflug
- **Kontrolle:** erwartete Ausgaben im Blatt (Teil A vollständig, Kontrollausgaben von `finde_landezone`, Rampenzeilen der Telemetrie, Endzustände erst nach der eigenen Messung); Fehlerbilder, die Fragen beantworten würden, stehen nur in der Musterlösung; die Aufholstand-Entscheidung fällt an der erwarteten Ausgabe des Labor-6-Stands. Adressen in Teil A sind nicht vorhersagbar; ihre Deutung wird in der Ergebnissicherung erfragt. `lab.json` übersetzt `adc.c` und den Lander mit `-Werror -pedantic` und startet sie ohne Eingabe (Lander in Szenario 0, 1 und 4)
- **Ausbaustufe:** Landezonensuche als Funktion mit Ausgabeparametern; Schubrampe im Regler mit Schaltzustand in `zielstufe`
- **Didaktisches Ziel:** Speicheradressierung verstehen; über Adressen auf Speicher eines anderen Programmteils schreiben wie auf ein Hardware-Register; erleben, dass eine glattere Stellgröße nicht automatisch ein besseres Regelergebnis bedeutet
- **Ergebnis:** Programm aus Teil A mit erwarteter Ausgabe; unveränderte Landezone und Landung nach dem Umbau in Teil B; Landung mit Schubrampe in Szenario 0 und 1
- **Bezug zur Gliederung:** Teil 2 von Labor 6 der Gliederung („Start Pointer-Intro“) mit der Aufgabe „Sanftes Aufsetzen“ aus Labor 7 des Blatts „Labor“. Der Parametertyp ist `int *`, passend zu `out_power`.

### Labor 8 – Telemetrie-Paket und Blackbox (Woche 8, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_08_blackbox.qmd) mit Musterlösung; Startcode mit Programm `bauteile.c`, Gerüst `steuerung.h` (Typ `Sondenzustand` mit zu ergänzenden Komponenten, Funktionsdeklarationen) und Aufholstand (Pflichtstand Labor 7 mit TODOs) unter `code/labs/lab_08_blackbox/`
- **Voraussetzung:** Termin 8 (Strukturen, `typedef`, Initialisierung mit Komponentennamen, Arrays von Strukturen, `->`, `const`-Zeiger, Aufzählungstypen mit `switch`); Restoperator aus Termin 2, Schleifen aus Termin 4. Ringpuffer, `fprintf(stderr, …)` und die Umleitung mit `2>` erklärt das Laborblatt lokal.
- **Vorbereitung zu Hause (ca. 35 min):** Stand aus Labor 7 übernehmen und Ausgaben sichern; einen Ringpuffer mit 4 Plätzen auf Papier verfolgen, einschließlich des allgemeinen Index `(start + k) % N` des k-ten ausgegebenen Datensatzes; Teile A bis C vorab lesen
- **Teil A (eigenständiges Programm, 20 min):** `bauteile.c`: Aufzählungstyp `Bauart` und Struktur `Bauteil` (Kennzeichen als `char`-Array, Art, Nennwert, Toleranz) sind vorgegeben; die Studierenden ergänzen Array-Elemente mit Liste und mit Komponentennamen, geben die Art über `switch` mit `default` als Text aus, berechnen Grenzwerte über einen `const`-Zeiger und ersetzen ein Bauteil über `->`. Erwartete Ausgabe beginnt mit `Stueckliste: 6 Bauteile, je 32 Byte`.
- **Pflichtkern (Mars Lander):** Teil B (21 min): Typ `Sondenzustand` in `steuerung.h` mit `t`, `x`, `y`, `hs`, `vs`, `fuel`, `abstand` und `schub` (die Schubstufe ergänzt den Vorschlag, weil Telemetrie und Blackbox sie brauchen); `void zustand_aktualisieren(Sondenzustand *z, …)` aus den Parametern der Engine und `void telemetrie_ausgeben(const Sondenzustand *z)`; Regressionstest: die Standardausgabe bleibt byte-gleich zu Labor 7 (Pflicht Szenario 0, weitere Szenarien falls Zeit). Teil C (23 min): `void blackbox_speichern(const Sondenzustand *z)` mit einem statischen Array aus `BLACKBOX_PLAETZE` = 500 Strukturen als Ringpuffer (Schreibindex, Anzahl gültiger Einträge); in `student_finish()` chronologische CSV-Ausgabe mit Rückwärtszeit über `fprintf(stderr, …)`. Kontrolle: Szenario 0 liefert 501 CSV-Zeilen (Kopfzeile und 500 Datensätze), erste Datenzeile bei −49,9 s, letzte bei 0,0 s; ein Start mit `--start-y 1000` liefert einen kürzeren Flug mit 346 Zeilen. Pflicht zusammen 64 min.
- **Windows:** Die Umleitung erfolgt über `cmd /c ".\lander.exe --ohne-animation 2> blackbox_sz0.csv"`, weil Windows PowerShell 5.1 Umleitungen als UTF-16 schreibt und Zeilen der Fehlerausgabe als Fehlerdatensätze verpackt (nicht unter Windows ausgeführt, aus Dokumentation abgeleitet; PowerShell 7 unter Linux geprüft).
- **Zusatz (Teil D):** Flugphase als `enum` statt als Zahl; Blackbox-Datei in einer Tabellenkalkulation als Diagramm (Dezimaltrennzeichen bei deutscher Spracheinstellung beachten); Randfälle mit genau 500 und 501 Schritten
- **Ausbaustufe:** Zustandsstruktur und `steuerung.h`; Blackbox, die nach jedem Flug die letzten 50 s liefert. Ab Labor 9 enthalten die Pakete keinen Aufholstand mehr.
- **Didaktisches Ziel:** Komplexe Datenstrukturen; Übergabe großer Daten per Zeiger; Lese- und Schreibzugriff durch `const` unterscheiden; Ringpuffer mit Restoperator als typische Datenstruktur eingebetteter Systeme
- **Ergebnis:** Unveränderte Telemetrie und unverändertes Flugverhalten bei neuer Struktur (Regressionstest); die Blackbox gibt die erwarteten Datensätze in der richtigen Reihenfolge aus, auch für Flüge kürzer als 50 s
- **Bezug zum Vorjahr:** Der „Flight Recorder“ war im Vorjahr Testataufgabe mit eigenem Startcode. Hier wird er Teil der eigenen Steuerung und dient in Projektwerkstatt und Testat zur Analyse von Fehlversuchen.

### Labor 9 – Zustandsautomat, Projektstart (Woche 9, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_09_automat.qmd) mit Musterlösung; Startcode mit Programm `ampel.c`, Engine, Header und `steuerung_labor9.txt` (zwei Deklarationen mit Spezifikation und die fertige Funktion `phase_name` zum Einfügen) unter `code/labs/lab_09_automat/`. Kein Aufholstand: `student_control.c` und `lander_physik.c` im Paket sind leere Platzhalter, die sich beim Start bzw. beim Linken melden; die Studierenden ersetzen sie durch ihre Dateien aus Labor 8.
- **Voraussetzung:** Termin 8 (Aufzählungstypen, `switch` mit `default`, Zustandsautomat mit Übergängen und Aktionen, Übergangstabelle, Arrays von Strukturen); Termin 9 (lineare Suche, Minimum unter einer Bedingung) in derselben Woche; vollständiger eigener Stand aus Labor 8. Das Leerzeichen in `" %c"` und die Übergabe einer Eingabe mit `echo` und `|` erklärt das Laborblatt lokal.
- **Vorbereitung zu Hause (ca. 45 min):** eigenen Stand an Telemetrie und Blackbox prüfen und Ausgaben sichern; Zustandsdiagramm und Übergangstabelle der Steuerung aus einer Beschreibung aufstellen, Vollständigkeit prüfen; Phasenfolge für Szenario 0, 2 und 4 vorhersagen; Teile A bis C lesen
- **Teil A (eigenständiges Programm, 19 min):** `ampel.c`: Fußgängerampel mit vier Zuständen; Ereignisse Taste (`t`) und Zeit abgelaufen (`z`) als Zeichen bis zum Ende der Eingabe. Aufzählungstyp, Anzeige und `main` sind vorgegeben, die Studierenden schreiben die Funktion `schalten` und stellen die Übergangstabelle auf. Kontrolle mit `t z z z` und dem Randfall `z t z z z`.
- **Pflichtkern (Mars Lander):** Teil B (21 min): Die ebenen Abschnitte aus Labor 6 werden zu einem Array von Strukturen `Abschnitt` (`links`, `rechts`, `hoehe`); `int naechste_landezone(const Abschnitt abschnitte[], int n, double x)` liefert den Index des nächstgelegenen ausreichend breiten Abschnitts oder −1 (Abstand zur näheren Grenze, 0 über der Zone, bei Gleichstand der kleinere Index). Teil C (25 min): Automat mit `typedef enum { SEARCH, CRUISE, LAND } Phase;`, erste `switch`-Anweisung für die Übergänge, zweite für die Aktionen; `SEARCH` wählt die Zone und gibt Schub 0, `LAND` enthält den Regler aus Labor 5 und 7, unerwartete Werte führen nach `LAND`. Die Phase steht als neues Feld am Ende der Telemetriezeile und als Komponente in `Sondenzustand`. Pflicht zusammen 65 min.
- **Festlegung `CRUISE`:** In Labor 9 ein Platzhalter, der wie `LAND` nur senkrecht regelt. Der Reiseflug aus Labor 10 wird so nicht vorweggenommen, und der Regressionstest gegen Labor 8 bleibt scharf. `LAND` hat noch keinen Rückweg und beachtet die Horizontalgeschwindigkeit nicht; das Blatt benennt beides.
- **Kontrolle (GCC 13.3):** Vor dem neuen Telemetriefeld ist die Ausgabe von Szenario 0 byte-gleich zu Labor 8; in Szenario 4 ändert sich nur die Statuszeile (2200–2800 m statt 4300–5500 m). Danach: Szenario 0 `SEARCH`, `LAND`, Landung nach 64,7 s mit 1286 l; Szenario 1 ebenso mit 86 l; Szenario 2 und 4 bleiben in `CRUISE` und stürzen wie in Labor 8 ab; Szenario 3 wechselt bei 66,7 s nach `LAND` und stürzt mit zu großer Horizontalgeschwindigkeit ab. `lab.json` übersetzt mit `-Werror -pedantic` und startet die Ampel mit leerer Eingabe und den Lander in Szenario 0 bis 4 und mit `--treibstoff 0`.
- **Zusatz (Teil D):** Level 1 Phase in der Blackbox; Level 2 Notlandung ohne Landezone und unerwarteter Zustandswert; Level 3 Ampel mit Störung und `-Wswitch-enum`
- **Entwurf:** Beginn der bewerteten Projektarbeit; das Blatt nennt die Bewertungskriterien und die KI-Regeln mit Protokoll; ab hier Einzelarbeit. Gewichtung, Form des Protokolls und Termine gibt der Lehrende bekannt.
- **Ausbaustufe:** Automat als Gerüst der Steuerung
- **Didaktisches Ziel:** Architektur: weg vom „Spaghetti-Code“ hin zu strukturierter Zustandsverwaltung, wie in eingebetteten Systemen üblich
- **Ergebnis:** Zustandsdiagramm und Automat; Landung im Szenario 0 über die Phasen Suche und Landung

### Labor 10 – Projektwerkstatt 1: Horizontalflug (Woche 10, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_10_horizontalflug.qmd) mit Musterlösung; Startcode mit Programm `statusregister.c`, Engine, Header und `steuerung_labor10.txt` (Telemetriefelder und drei Deklarationen mit Spezifikation zum Einfügen) unter `code/labs/lab_10_horizontalflug/`. Kein Aufholstand, zwei Platzhalter wie in Labor 9.
- **Voraussetzung:** Termine 8–10; Automat und gewählte Landezone `abschnitte[zone]` aus Labor 9. In Szenario 4 ist das Ziel damit 2200–2800 m (300 m Höhe), 200 m links der Startposition.
- **Vorbereitung zu Hause (ca. 60 bis 75 min, zählt zum Selbststudium des Entwurfs):** Telemetrie um Weite, Horizontalgeschwindigkeit und Neigung erweitern; Handrechnung zur geneigten Sonde (bei 22° und Stufe 4 ist $4 \cdot \cos 22° \approx 3{,}71\,\mathrm{m/s^2}$, die Sonde hält die Höhe und beschleunigt seitlich mit $1{,}5\,\mathrm{m/s^2}$); eigenes Verfahren für den Reiseflug auf Papier entwerfen und an fünf Situationen prüfen
- **Teil A (eigenständiges Programm, 15 min):** `statusregister.c`: 8-Bit-Statusregister eines Akku-Ladegeräts mit Bitmasken als `#define`; Bits setzen, löschen, umschalten und prüfen, Inhalt mit einer eigenen Funktion binär ausgeben
- **Pflichtkern (Mars Lander):** Teil B (40 min): Funktionen `int reiseflug_stufe(double vs)` und `int reiseflug_neigung(double strecke, double hs)`, eigener Zweig für `CRUISE`, neue Landebedingung in den Übergängen aus `SEARCH` und `CRUISE` (über der Zone, langsam genug, Aufsetzpunkt über der Zone), Abstimmparameter als `#define`. Teil C (15 min): Warnungen `WARN_RESERVE`, `WARN_TEMPO`, `WARN_NEIGUNG` als Bits in einem `uint8_t` in `Sondenzustand` und als letztes Feld `W = 0x…` der Telemetriezeile. Pflicht zusammen 70 min, also die volle betreute Zeit; Teil C darf zu Hause fertig werden (Ausnahme vom Richtwert 60 min, weil die Studierenden ihr Verfahren selbst entwickeln).
- **Festlegung Verfahren:** Das Blatt gibt kein Flugverfahren vor und nennt Bedingungen, die jedes Verfahren erfüllen muss, statt erwarteter Zahlen. Die Musterlösung (Sollgeschwindigkeit proportional zur Strecke, Neigung proportional zur Abweichung) ist eines von drei geprüften Verfahren.
- **Kontrolle (GCC 13.3, Referenzlösung):** Szenario 0 und 1 unverändert gegenüber Labor 9 (64,7 s; 1286 bzw. 86 l). Szenario 2 landet nach 139,7 s mit 998 l, Szenario 3 nach 162,9 s mit 917 l, Szenario 4 nach 101,8 s mit 1143 l; der Start `--start-x 3400 --start-hs 15` am Rand der Zone landet bei 3489 m. Raster eigener Startzustände mit 1500 l: 89,6 % Landungen (Labor 9: 8,8 %); mit $x$ von 500 bis 6500 m, Starthöhen von 2100 bis 2900 m, höchstens 30 m/s seitwärts und $v_s = 0$ 100 %. `lab.json` übersetzt mit `-Werror -pedantic` und startet beide Programme ohne Eingabe.
- **Zusatz (Teil D):** Level 1 kompakter Datensatz der Blackbox mit `int8_t`, Begrenzung und Warnungen (32 statt 72 Byte); Level 2 Hindernis auf dem Weg überfliegen; Level 3 sparsamer fliegen, Kontrollausgabe mit `-DDEBUG`
- **Ausbaustufe:** Reiseflug zur gewählten Landezone; Warnungen als Bits in einem Byte
- **Didaktisches Ziel:** Problemlösung; Kombination aus Höhen- und Lageregelung (laut Gliederung anspruchsvoll); Lehrender als Coach
- **Ergebnis:** Landung in den Szenarien 0, 2 und 3 mit einem selbst entworfenen Verfahren

### Labor 11 – Projektwerkstatt 2: Testen und Feinabstimmung (Woche 11, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_11_testen_feinabstimmung.qmd) mit Musterlösung; Startcode mit Engine, Header, zwei Platzhaltern und der Vorlage `testprotokoll.txt` unter `code/labs/lab_11_testen_feinabstimmung/`. Kein Aufholstand. Die Referenzlösung enthält ein ausgefülltes Protokoll.
- **Voraussetzung:** Termin 10 (Testfälle, Randwertanalyse, Fehlerarten) und der eigene Stand aus Labor 10; Termin 11 in derselben Woche. Das Blatt ist auch ohne fertigen Reiseflug vollständig bearbeitbar.
- **Vorbereitung zu Hause (ca. 60 min, zählt zum Selbststudium des Entwurfs):** vier Handrechnungen (Rand der Welt, Treibstoff, Geschwindigkeitsgrenze, Wind), danach Erwartungen und zwei eigene Randfälle ins Protokoll
- **Kein eigenständiges Einstiegsprogramm:** Die Projektwerkstatt führt keine neuen Sprachmittel ein (Ausnahme nach [Aufbau der Labore](#aufbau-der-labore-projekt-mars-lander)). Die Teile sind deshalb anders belegt als in den übrigen Laboren.
- **Pflichtkern (60 min):** Teil A (18 min): zehn Fälle starten, Übersicht aus `--ergebnis-json` sammeln, jede Abweichung als „Fehler“, „Grenze“, „fehlt noch“ oder „Rechnung falsch“ einordnen. Teil B (30 min, feste Grenze): einen Fehlschlag mit Telemetrie und Blackbox eingrenzen, eine Sache ändern, Regressionstest über alle Fälle. Die Befehle stehen im Protokoll; es gibt weder Skript noch Testprogramm. Teil C (12 min): Code-Review in Paaren; Code wird nur am eigenen Bildschirm gezeigt, nicht weitergegeben.
- **Festlegung Erwartung:** Vor jedem Lauf steht fest, was geschehen soll. Eine Handrechnung trennt „keine Steuerung kann das landen“ von „meine reicht nicht“. Fälle 00 bis 05 sind die Szenarien, 06 (`--start-x 500 --start-hs -40`) und 07 (`--start-hs 7 --treibstoff 220`) sind vorgegeben, 08 und 09 liegen knapp unter und über einer selbst berechneten Grenze, 10 und 11 entstehen in Teil B und C.
- **Kontrolle (GCC 13.3):** Mit der Lösung aus Labor 10 scheitern 06, 07 und 08. Die Referenzlösung ändert je Fehlschlag eine Sache: `NEIGUNG_REISE` 30, `HS_LANDEN` 8 und eine Begrenzung der Gipfelhöhe. Danach landen Szenario 2 nach 129,0 s mit 1036 l, Szenario 3 nach 155,1 s mit 947 l, Szenario 4 nach 98,0 s mit 1155 l und Szenario 5 nach 130,2 s mit 1032 l; 06 bis 08 landen, 09 verliert wie erwartet das Signal. Szenario 0 und 1 bleiben unverändert. Raster aus Labor 10 mit 1500 l: 92,0 % statt 89,6 % Landungen.
- **Zusatz (Teil D):** Level 1 Grenze der eigenen Steuerung mit binärer Suche; Level 2 Windausgleich in der Landephase mit `wind_messen()`; Level 3 gleitender Mittelwert über einen Ringpuffer der Größe 5
- **Testat:** Die ersten Testatgespräche finden bereits in diesem Termin statt (bestätigt). Das Blatt ist unterbrechbar; die Ergebnissicherung findet im Plenum statt, weil die Betreuung durch die Gespräche gebunden ist.
- **Didaktisches Ziel:** Systematisch testen statt ausprobieren; Robustheit unter Randbedingungen
- **Ergebnis:** Testprotokoll, in dem jede Abweichung eingeordnet ist. Ziel bis zum Testat ist eine Steuerung, die alle öffentlichen Szenarien besteht; Szenario 5 braucht dafür je nach Verfahren den Windausgleich aus Level 2.

### Labor 12 – Review & Testat (Woche 12, 2 UE)

- **Materialien:** [Laborblatt](labs/lab_12_testat.qmd) mit Kontrollwerten zur Aufgabe über den fremden Flug, Musterlösung, Hinweisen zum Testatgespräch und Protokollbogen; Werkzeug für den automatischen Testlauf in [tools/testat](tools/testat/README.md) (nur für Lehrende). Kein Startcode und kein eigenständiges Einstiegsprogramm (Ausnahme nach [Aufbau der Labore](#aufbau-der-labore-projekt-mars-lander)); die Studierenden arbeiten im Paket von Labor 11 weiter.
- **Voraussetzung:** alle vorherigen Labortermine
- **Aufgabe:** „The Final Countdown“: Alle Steuerungen werden nacheinander mit nicht veröffentlichten Startzuständen automatisch getestet (über die Optionen der Engine, ohne Eingriff in den Code); Vorführung, Code-Erklärung und Highscore-Jagd: Wer landet mit dem meisten Resttreibstoff? Die Blackbox liefert zu jedem Testflug die letzten 50 s; im Gespräch dient sie zur Analyse eines Fehlversuchs. Zum Entwurf gehört das KI-Protokoll nach den Kursregeln (Prompt, eigene Änderungen am KI-Code).
- **Didaktisches Ziel:** Integrationstest und Code-Qualität; Funktioniert die Software unter allen Randbedingungen?
- **Vorbereitung zu Hause (ca. 2 h, zählt zum Selbststudium des Entwurfs):** Prüfliste vor der Abgabe; Übung 1: eigenen Code an drei Telemetriezeilen erklären; Übung 2: für drei kleine Änderungen Ort, erwartete Wirkung und neu zu startende Fälle nennen. Wer sein Gespräch schon in Labor 11 hat, erledigt außerdem Teil A aus Laborblatt 11 zu Hause.
- **Ablauf:** Testlauf 15 min, Testatgespräche 65 min, Highscore und Abschluss 10 min. Während der Gespräche arbeiten alle anderen still auf Papier: Blackbox eines fremden Fehlversuchs auswerten und eine Funktion dazu schreiben (25 min), eigener Fall (15 min), schwächste Aufgabe der Probeklausur wiederholen (20 min).
- **Startzustände:** Die Liste liegt außerhalb des öffentlichen Repositorys. Weder Laborblatt noch Werkzeug noch dieser Plan nennen Werte oder Bereiche; mitgeliefert ist nur eine Beispielliste mit den öffentlichen Szenarien 0 bis 5. In Labor 11 wird sie noch nicht verwendet.
- **Testlauf-Werkzeug:** übersetzt je Person vier Dateien mit der unveränderten Engine, fliegt alle Starts mit Zeit- und Ausgabegrenze und schreibt Übersicht, Highscore, Telemetrie und Blackbox. Zum Zeigen ist nur die Highscore-Seite mit den ersten fünf Plätzen gedacht, mit Pseudonymen. Es vergibt weder Note noch Punkte. Es führt fremden Code aus; die Sicherheitshinweise in der Anleitung sind zu beachten. Geprüft unter Linux mit GCC 13.3 und Clang 18 (`tests/test_testat.py`), nicht unter Windows und macOS.
- **Zeitbedarf:** Automatisierter Testlauf aller Steuerungen etwa 15 min; danach Testatgespräch je Person (Einzelleistung). Mit den Gesprächen aus Labor 11 (70 min Bearbeitung abzüglich kurzer Rundgänge) stehen insgesamt rund 125 min zur Verfügung, bei 25 Studierenden rund 5 min je Person einschließlich Wechsel. Für längere Gespräche (im Vorjahr 8 min Code-Review, ursprünglich 15–20 min geplant) reicht die Laborzeit nicht; siehe [Offene Punkte](#offene-punkte-und-nötige-entscheidungen).

## Selbststudium (90 h)

| Anteil | Umfang | Inhalt |
|--------|-------:|--------|
| Nachbereitung der Vorlesung und Übungsblätter | 30 h | 2,5 h je Vorlesungstermin |
| Vor- und Nachbereitung der Labortermine 1–8 | 16 h | 2 h je Labortermin: Installation, Fertigstellen der Laboraufgaben |
| Entwurf: Projektarbeit „Mars Lander“ | 24 h | Implementierung, Tests und Feinabstimmung zwischen Labor 9 und Labor 12, Vorbereitung des Testats |
| Klausurvorbereitung | 20 h | Probeklausur vor Termin 12, Wiederholung der Aufgabentypen |
| **Summe** | **90 h** | |

Die Aufteilung ist eine Planungsannahme und anhand tatsächlicher Bearbeitungszeiten zu kalibrieren.

## Prüfungsbezug

Laut Modulhandbuch wird das Modul mit einer kombinierten Prüfung aus Entwurf (60 %) und Klausur (40 %) benotet. Festgelegt sind: Klausur 60 min ohne Hilfsmittel; Entwurf als Einzelleistung mit Testat in Labor 12. Die Bewertungskriterien des Entwurfs sind ein bestätigter Vorschlag:

- **Entwurf (60 %, Einzelleistung):** Steuerung für das Projekt „Mars Lander“ (Labor 9–12) mit Testat in Labor 12. Bewertungskriterien: Funktion unter verschiedenen Startbedingungen, Struktur (Funktionen, Strukturen, Zustandsautomat), Tests und Codequalität, Code-Erklärung und kleine Änderung im Testatgespräch; KI-Nutzung nach den Kursregeln mit Protokoll.
- **Klausur (40 %):** 60 min, ohne Hilfsmittel, schriftlich ohne Rechner. Offene Aufgaben überwiegen: Ausdrücke auswerten, Abläufe verfolgen, kurze Funktionen schreiben, Fehler finden.

| Lernziel | Vorlesung | Labor | Prüfungsteil | Aufgabentyp |
|-------------------|-----------|-------|--------------|-------------|
| 1 Rechneraufbau und Werkzeugkette | T1 | L1 | Klausur | Übersetzungsschritte und Fehlermeldungen zuordnen |
| 2 Datentypen, Ausdrücke, Ein- und Ausgabe | T2 | L2 | Klausur | Typ und Wert von Ausdrücken bestimmen, Umwandlungsangaben, Dezimalzahl ins 32-Bit-Format nach IEEE 754 umrechnen |
| 3 Verzweigungen und Schleifen | T3, T4 | L3, L4 | Klausur, Entwurf | Ablauf in Wertetabelle verfolgen, Bedingungen und Schleifen schreiben |
| 4 Funktionen und Parameterübergabe | T5, T7 | L5, L7 | Klausur, Entwurf | Ausgabe bei Aufrufen bestimmen, Speicherbilder, Funktion nach Spezifikation |
| 5 Arrays, Strings, Strukturen, Aufzählungstypen | T6, T8 | L6, L8 | Klausur, Entwurf | Datenstruktur entwerfen, Array verarbeiten, Grenzfehler erkennen |
| 6 Suchen und Sortieren | T9 | L9 | Klausur | Verfahren von Hand ausführen, Vergleiche zählen, Funktion schreiben |
| 7 Testen und Bitoperationen | T10 | L10–L12 | Klausur, Entwurf | Testfälle mit Randwerten, Bitmasken |
| 8 Steuerung als Zustandsautomat | T8 | L9–L12 | Entwurf | Projekt mit Code-Erklärung im Testat |
| 9 Kapselung | T11 | — | Klausur | Verständnisfrage |

Die Übungen in der Vorlesung und auf den Übungsblättern verlangen dieselben offenen Lösungswege wie die Klausur; innerhalb jeder Übungsfolge nehmen die Hilfen ab. Wiederholungsquiz dienen der Begriffssicherung und ersetzen diese Aufgaben nicht. Die [Probeklausur](labs/probeklausur.qmd) bildet die meisten dieser Aufgabentypen ab und wird in Termin 12 besprochen; nicht enthalten sind zum Beispiel das Zählen von Vergleichen und eine Such- oder Sortierfunktion. Themenauswahl und Punkte sind ein Vorschlag.

## Kursspezifische Festlegungen

Diese Festlegungen weichen von den allgemeinen Regeln in [AGENTS.md](AGENTS.md), den Bereichsregeln wie [code/labs/AGENTS.md](code/labs/AGENTS.md) und den Skills ab oder schärfen sie für diesen Kurs. Sie stehen hier, damit die allgemeinen Regeldateien dem Template entsprechen und spätere Template-Aktualisierungen ohne Konflikte übernommen werden können. Fachliche Korrektheit, Quellenbelege und die Trennung von Lösungen gelten unabhängig davon.

| Bereich | Festlegung | Begründung und Herkunft |
|---------|------------|-------------------------|
| Labore | Es gilt der folgende Abschnitt „Aufbau der Labore (Projekt „Mars Lander“)“. Er geht den allgemeinen Regeln zu Tests in `code/labs/AGENTS.md` und im Skill `uebungsblatt-erstellen` vor; die Schritte zu öffentlichen Tests und JSON-Testprotokollen entfallen, `lab.json` prüft Übersetzen und Läufe ohne Eingabe. | Festlegung des Dozenten vom 11.12.2026; bisher in `AGENTS.md`, `code/labs/AGENTS.md` und im Skill `uebungsblatt-erstellen` |
| Quiz | Antwortzeit 30 s je Frage; es gelten die Template-Grenzen 120/60/300 Zeichen. Zusätzlich: keine längeren Codeausschnitte, Speicherbelegungen oder Befehlstabellen in der Frage, keine mehrschrittigen Rechnungen, ein Denkschritt je Frage. Die Hinweise „(␣ steht für ein Leerzeichen)“ und „(‖ steht für das logische ODER)“ am Fragenende zählen nicht mit und sind im Validator unter `FIXED_NOTATION_HINTS` eingetragen. | Bisher im Abschnitt „Bearbeitungszeit“ von `quizacademy/AGENTS.md` |
| Werkzeuge | `scripts/setup.sh --system-deps` installiert zusätzlich `gcc` und `libc6-dev`, damit der Build die C-Labore in Cloud und CI übersetzen kann. | Lehrsprache C, siehe [Literatur, Werkzeuge und Sprachannahmen](#literatur-werkzeuge-und-sprachannahmen) |

### Aufbau der Labore (Projekt „Mars Lander“)

Diese Festlegungen des Dozenten (11.12.2026) gelten für alle Labore des Projekts „Mars Lander“ und gehen den allgemeinen Abschnitten zu Tests vor.

- **Teil A ist ein neues, einfaches, eigenständiges Programm.** Jedes Labor mit neuen Sprachthemen beginnt mit einem kurzen C-Programm in einer eigenen Quelldatei mit `main` (ab Labor 5 gegebenenfalls mit einem kleinen eigenen Modul), das die neuen Themen des zugehörigen Vorlesungstermins ohne Mars Lander übt. Vorbilder sind `hello.c` (Labor 1) und `fallrechner.c` (Labor 2). Umfang etwa 15–20 min. Das Programm darf Eingaben mit `scanf` lesen, unterscheidet sich inhaltlich von den Aufgaben des Übungsblatts zum selben Termin und hat nach Möglichkeit einen Bezug zur Elektrotechnik oder zur Sonde. Der Startcode enthält ein übersetzbares Gerüst mit nummerierten TODOs, die Referenzlösung das vollständige Programm; das Laborblatt nennt erwartete Ausgaben für Testeingaben einschließlich Randfällen.
- **Erst danach folgt der Mars Lander.** Die weiteren Teile wenden die Themen in der Steuerung an. Teil A und die Pflichtteile am Lander umfassen zusammen etwa 60 min; weitere Fragen sind als „falls Zeit“ oder als Zusatzaufgabe gekennzeichnet.
- **Keine Prüfprogramme.** Laborblatt und Studierendenpaket enthalten keine Selbsttests oder sonstigen Testprogramme: kein Verzeichnis `tests/`, keine Testdateien in `student_files`, keine Aufforderung, einen Test auszuführen, und auch keine von Studierenden zu schreibenden separaten Testprogramme. Die Studierenden kontrollieren ihre Ergebnisse an erwarteten Ausgaben im Laborblatt (etwa Endergebnis eines Szenarios, erste Telemetriezeilen, Prognosezeilen), an Handrechnungen und an der Telemetrie. Vorübergehende Kontrollausgaben mit `printf` im eigenen Programm sind erlaubt. Ob der eigene Stand aus dem Vorlabor vollständig ist oder der Aufholstand verwendet werden sollte, entscheiden die Studierenden ebenfalls an einer im Blatt angegebenen erwarteten Ausgabe.
- **Prüfung für Lehrende über den Build.** `lab.json` prüft Startcode und Referenzlösung: Übersetzen aller Programme (Lander und Programm aus Teil A) mit `-Werror -pedantic` sowie Läufe ohne Eingabe, beim Lander mit `--ohne-animation` in den relevanten Szenarien, jeweils mit erwartetem Rückgabecode 0. Die Checks erhalten keine Standardeingabe; Programme, die mit `scanf` lesen, werden deshalb nur übersetzt, und ihre im Blatt angegebenen Ausgaben werden beim Erstellen von Hand mit GCC nachgeprüft und im Abschnitt „Prüfstand“ der Hinweise für Lehrende dokumentiert. Ausnahme: Ein Programm, das bis zum Ende der Eingabe liest und bei leerer Eingabe mit Rückgabecode 0 endet, darf mit leerer Eingabe (`< /dev/null`) gestartet werden, etwa `ampel.c` in Labor 9.
- **Ausnahmen:** Labore ohne neue Sprachthemen (Projektwerkstatt mit Testprotokoll in Labor 11, Testat in Labor 12) benötigen kein eigenständiges Einstiegsprogramm.

## Begriffe

Die bevorzugten Bezeichnungen, ihre Synonyme und die Zuordnung zu C-Sprachmitteln stehen im [Kursglossar](GLOSSAR.md). Gliederung, Modulhandbuch und Literatur verwenden teilweise unterschiedliche Bezeichnungen, etwa „Structs“ (Gliederung) und „Strukturen“ bzw. „Verbundtypen“ (Kapitelangabe Herold u. a.), „Strings“ und „Zeichenketten“, „Pointer“ und „Zeiger“ oder „Staple“ (Modulhandbuch, gemeint: Stapel) und „Stack-Frame“. Präzisierungsbedarf besteht bei „Call-by-Reference“ in C und bei „Hysterese-Problemen“ in Labor 3.

## Offene Punkte und nötige Entscheidungen

Am 01.12.2026 bestätigt und eingearbeitet: Laborplan nach „Labor_mit_Testat“, Termin 12 als Wiederholung, Wochenraster, Prüfungsrahmen (Klausur 60 min ohne Hilfsmittel, Testat als Einzelleistung), Behandlung der Lücken gegenüber dem Modulhandbuch, Werkzeuge und C17, Starter-Kit im Repository, Wiederholungsquiz mit QuizAcademy und die Dateikonvention. Am 03.12.2026 entschieden: keine Kapitelzuordnung zum Lehrbuch; Abgrenzung zur Digitaltechnik bei der Zahlendarstellung (siehe Termin 2). Am 04.12.2026 entschieden: Termin 2 beginnt mit Variablen und Datentypen; die Umrechnung einer Dezimalzahl in das 32-Bit-Format nach IEEE 754 ist klausurrelevant; Bitmasken bleiben in Termin 10. Am 04.12.2026 bestätigt: durchgängiger Laborplan mit Engine 2.0, Aufholstand bis Labor 8 und Seitenwind als Szenario-Parameter; Engine 2.0 und die Anpassung von Labor 1 und 2 sind umgesetzt (Engine und Referenzregler in `code/engine/`). Am 04.12.2026 entschieden: Bei leerem Tank endet der Flug wie in v1.1 sofort mit „Treibstoff leer“, auch in der Luft und bei `--treibstoff 0` nach dem ersten Schritt; der Selbsttest von Labor 1 wertet das nicht als Absturz. `--schwerkraft` dient nur Experimenten; Testprotokoll und Testat verwenden die Marsschwerkraft, eine Abfragefunktion für die eingestellte Schwerkraft entfällt. Am 08.12.2026 entschieden: Die Folie „Rechner im Netzwerk“ entfällt in Termin 1; der Inhalt „Netzwerk“ des Modulhandbuchs ist damit nicht mehr abgedeckt. Offen bleiben:

Am 11.12.2026 entschieden und eingearbeitet: Jedes Labor mit neuen Sprachthemen beginnt mit einem neuen, einfachen, eigenständigen Programm (Teil A); erst die folgenden Teile wenden die Themen im Mars Lander an. Die Prüfprogramme (Selbsttests `pruefe_laborNN.c`) sind aus Laborblättern und Paketen der Labore 1–5 entfernt, weil sie die Studierenden eher verwirrten; erwartete Ausgaben im Blatt ersetzen sie. Die Regeln stehen in [Aufbau der Labore](#aufbau-der-labore-projekt-mars-lander).

1. **Semester und Termine:** Semesterlage und konkrete Termine; Abgleich des Wochenrasters mit dem Stundenplan.
2. **Testatgespräche:** Bei Einzelleistung und 25 Studierenden bleiben in Labor 11 und Labor 12 rund 5 min je Person. Für längere Gespräche zusätzliche Prüfungszeit außerhalb der Laborzeit vorsehen oder das Gespräch auf festgelegte Fragen begrenzen; Kursgröße ergänzen. Zu klären ist außerdem, welcher Stand der Steuerung für Personen gilt, deren Gespräch schon in Labor 11 liegt, denn der automatische Testlauf findet erst in Labor 12 statt, wie diese Personen ihre Ergebnisse erhalten und zu einem Fehlversuch Stellung nehmen können, und ob das Testprotokoll abgegeben wird. Mit einem Takt von 5 min einschließlich Wechsel und einem Rundgang nach je vier Gesprächen gehen 25 Gespräche ohne Reserve auf; mit 6 min fehlen fünf Personen, also rund 30 min zusätzliche Prüfungszeit. Außerdem festzulegen: Gewichtung der Kriterien, Form und Termin der Abgabe, Form des KI-Protokolls und Bewertung dieses Kriteriums bei Personen ohne KI-Einsatz, Nachbesserung nach einem Übersetzungsfehler, Umgang mit weiteren eigenen Quelldateien, Zählweise des Highscores (Vorschlag im Werkzeug: Summe des Resttreibstoffs aller gelandeten Starts) und ob die kleine Änderung im Gespräch eingetippt oder nur vorhergesagt wird.
3. **Modulhandbuch:** Fassung bzw. Stand ergänzen.
4. **Literatur:** Ausgaben von Kernighan/Ritchie und Stroustrup festlegen.
5. **Engine 2.0:** Die Korrekturen gegenüber dem Vorjahr (Geländepunkte, Bodenkontakt, Treibstoffverbrauch, C17), das Windmodell und die Szenarienwerte durch den Lehrenden prüfen; die Korrekturen verändern das Flugverhalten gegenüber v1.1 (z. B. landet der Fallschirm-Regler aus Level 2 jetzt erfolgreich).
6. **Startcode unter macOS:** Übersetzung mit MinGW-GCC 13 und Clang 18 (Linux) geprüft. Unter Windows (w64devkit, Terminal in VS Code) hat der Lehrende den Startcode von Labor 1 am 04.12.2026 ausgeführt; Engine 2.0 mit Startmeldung und Animation (bei großem Terminal stabil) läuft. Offen sind ein Lauf unter macOS (Clang der Command Line Tools) und, für spätere Labore, die Ausführung ihres jeweiligen Startcodes unter Windows.
7. **Basis-Check nach Termin 4:** Form und Zeitpunkt (laut KI-Regeln ohne Note, ohne KI) festlegen.
8. **Musterlösungen im Handout:** Die Lernnotizen und damit das Handout enthalten die Lösungen zu Übung A und B. Handout deshalb erst nach dem Termin veröffentlichen oder die Lösungen dort bewusst in Kauf nehmen.
9. **Musterlösungen ab Labor 9 (bewerteter Entwurf):** Zeitpunkt der Veröffentlichung und Kennzeichnung übernommener Teile festlegen. Die Musterlösung zu Labor 10 enthält ein vollständiges Verfahren für den Reiseflug, die zu Labor 11 dessen Verbesserungen und den Windausgleich, die zu Labor 12 Antworten auf die Übungen für das Testatgespräch und die Lösungen der stillen Aufgaben. Alle drei sind auf der Startseite deshalb noch nicht verlinkt; das genügt nicht als Schutz, weil der Build jede Musterlösung nach `_site/labs/` schreibt und das Repository öffentlich lesbar ist.
10. **Probeklausur:** Themenauswahl, Punkte und Zeiten durch den Lehrenden prüfen und mit der tatsächlich geplanten Klausur abgleichen. Festlegen, ob die Musterlösung zusammen mit der Aufgabenstellung oder erst nach dem Bearbeitungstermin veröffentlicht wird; auf der Startseite sind derzeit beide verlinkt. Folien und Handout zu Termin 12 enthalten ebenfalls die Lösungen aller acht Aufgaben. Soll die Musterlösung erst später erscheinen, müssen auch sie bis dahin zurückgehalten werden. Wie bei Punkt 9 genügt es nicht, nur den Link zu entfernen.
11. **Veröffentlichung:** Das Repository ist öffentlich und GitHub Pages eingerichtet. Vor Kursbeginn prüfen, ob der Link zur Kurswebsite in der README funktioniert. Laborblatt 1 mit der Installationsanleitung muss die Studierenden vor Labor 1 erreichen, notfalls über die Lernplattform.
