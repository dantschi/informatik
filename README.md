# Informatik I (T4EIT1002)

Herzlich willkommen zur Vorlesung **Informatik I (T4EIT1002)** an der Dualen Hochschule Baden-Württemberg Stuttgart, Studiengang Elektrotechnik und Informationstechnik, Studienrichtung Elektronik.

**Dozent:** Prof. Dr.-Ing. Daniel Klünder\
**Kurswebsite:** [dantschi.github.io/informatik](https://dantschi.github.io/informatik/)\
**Repository:** [github.com/dantschi/informatik](https://github.com/dantschi/informatik)

Auf dieser Seite finden Sie Folien, Handouts, Übungsblätter und Laboranleitungen zu allen Terminen, sobald sie veröffentlicht sind. Die Quelltexte liegen im Repository unter [`vorlesungen/`](vorlesungen/) und [`labs/`](labs/).

Die Vorlesung führt vom Aufbau eines Rechners und dem Weg vom Quelltext zum ausführbaren Programm über Datentypen, Kontrollstrukturen und Funktionen bis zu Arrays, Zeigern, Strukturen und ersten Algorithmen in der Programmiersprache C. Im Labor wenden Sie jedes neue Sprachmittel unmittelbar an: Schritt für Schritt entsteht im Projekt „Mars Lander“ die Steuerung einer simulierten Landesonde, die Sie zum Abschluss vorführen und erklären.

## Kursübersicht

Der rote Faden der Veranstaltung:

**Vom Quelltext zum Programm → Daten und Kontrollstrukturen → Funktionen, Arrays und Zeiger → Strukturen, Algorithmen und Qualität**

Die Präsenzzeit verteilt sich auf **36 UE Vorlesung mit Übungen** und **24 UE Labor**. Geplant sind zwölf Wochen mit je 3 UE Vorlesung und 2 UE Labor: Vorlesungstermin 1 liegt in Woche 1, Vorlesungstermin 2 in Woche 2 usw.; das Labor folgt jeweils auf die Vorlesung derselben Woche. Die genauen Termine richten sich nach dem Stundenplan. „—“ bedeutet: Material ist geplant und wird ergänzt, sobald es erstellt und geprüft ist.

### Vorlesung mit Übungen (36 UE)

| Termin | Thema | Schwerpunkte | UE | Vorlesung | Übung |
|-------:|--------------------|--------------------------------------------|---:|:---------:|:-------:|
| 1 | Einführung & Architektur | Von-Neumann-Architektur, Hardware/Software-Schnittstelle, vom Quellcode zur ausführbaren Datei (Compiler, Linker) | 3 | [Folien](vorlesungen/01_einfuehrung_architektur.html) · [Handout](vorlesungen/01_einfuehrung_architektur-handout.pdf) | [Blatt](labs/uebungen/lab_01_einfuehrung_architektur.pdf) · [Lösung](labs/uebungen/lab_01_einfuehrung_architektur-musterloesung.pdf) |
| 2 | Daten & Operatoren | Zahlensysteme (binär, hexadezimal), Datentypen (`int`, `double`), Ein- und Ausgabe (`printf`, `scanf`) | 3 | [Folien](vorlesungen/02_daten_operatoren.html) · [Handout](vorlesungen/02_daten_operatoren-handout.pdf) | [Blatt](labs/uebungen/lab_02_daten_operatoren.pdf) · [Lösung](labs/uebungen/lab_02_daten_operatoren-musterloesung.pdf) |
| 3 | Logik & Kontrollstrukturen | Boolesche Logik und Algebra, Verzweigungen (`if`, `switch`), Hysterese und Schwellwerte | 3 | [Folien](vorlesungen/03_logik_kontrollstrukturen.html) · [Handout](vorlesungen/03_logik_kontrollstrukturen-handout.pdf) | [Blatt](labs/uebungen/lab_03_logik_kontrollstrukturen.pdf) · [Lösung](labs/uebungen/lab_03_logik_kontrollstrukturen-musterloesung.pdf) |
| 4 | Schleifen (Loops) | `while`, `do`-`while`, `for`, Inkrement und Dekrement, Endlosschleifen und Zählschleifen | 3 | [Folien](vorlesungen/04_schleifen.html) · [Handout](vorlesungen/04_schleifen-handout.pdf) | [Blatt](labs/uebungen/lab_04_schleifen.pdf) · [Lösung](labs/uebungen/lab_04_schleifen-musterloesung.pdf) |
| 5 | Funktionen & Modularisierung | Parameter und Rückgabewerte, Stack-Frame und Gültigkeitsbereich (lokal/global), Header-Dateien | 3 | [Folien](vorlesungen/05_funktionen_modularisierung.html) · [Handout](vorlesungen/05_funktionen_modularisierung-handout.pdf) | [Blatt](labs/uebungen/lab_05_funktionen.pdf) · [Lösung](labs/uebungen/lab_05_funktionen-musterloesung.pdf) |
| 6 | Arrays & Strings | Speicherlayout von Arrays, Indizes und Grenzprüfung, Strings als `char`-Arrays | 3 | [Folien](vorlesungen/06_arrays_strings.html) · [Handout](vorlesungen/06_arrays_strings-handout.pdf) | [Blatt](labs/uebungen/lab_06_arrays_strings.pdf) · [Lösung](labs/uebungen/lab_06_arrays_strings-musterloesung.pdf) |
| 7 | Zeiger (Pointers) Teil I | Adressoperator `&` und Dereferenzierung `*`, Schwerpunkt Call-by-Reference | 3 | [Folien](vorlesungen/07_zeiger.html) · [Handout](vorlesungen/07_zeiger-handout.pdf) | [Blatt](labs/uebungen/lab_07_zeiger.pdf) · [Lösung](labs/uebungen/lab_07_zeiger-musterloesung.pdf) |
| 8 | Structs & Zeiger Teil II | Definition von `struct`, `enum` für Zustandsautomaten, Pfeiloperator `->` | 3 | [Folien](vorlesungen/08_structs_enum.html) · [Handout](vorlesungen/08_structs_enum-handout.pdf) | [Blatt](labs/uebungen/lab_08_structs_enum.pdf) · [Lösung](labs/uebungen/lab_08_structs_enum-musterloesung.pdf) |
| 9 | Algorithmen | Suchen (linear, binär), einfaches Sortieren (Bubble Sort), Komplexität (Grundidee) | 3 | [Folien](vorlesungen/09_algorithmen.html) · [Handout](vorlesungen/09_algorithmen-handout.pdf) | [Blatt](labs/uebungen/lab_09_algorithmen.pdf) · [Lösung](labs/uebungen/lab_09_algorithmen-musterloesung.pdf) |
| 10 | Qualität & Hardwarenähe | Bitmanipulation (bitweises ODER und UND, Schieben), Testen und Debugging, Präprozessor (`#define`) | 3 | [Folien](vorlesungen/10_qualitaet_hardware.html) · [Handout](vorlesungen/10_qualitaet_hardware-handout.pdf) | [Blatt](labs/uebungen/lab_10_qualitaet_hardware.pdf) · [Lösung](labs/uebungen/lab_10_qualitaet_hardware-musterloesung.pdf) |
| 11 | Ausblick OOP (C++) | Klassen und Structs, Kapselung, Ausblick auf Informatik II | 3 | [Folien](vorlesungen/11_ausblick_cpp.html) · [Handout](vorlesungen/11_ausblick_cpp-handout.pdf) | [Blatt](labs/uebungen/lab_11_ausblick_cpp.pdf) · [Lösung](labs/uebungen/lab_11_ausblick_cpp-musterloesung.pdf) |
| 12 | Wiederholung & Klausurvorbereitung | Zentrale Aufgabentypen, Besprechung der Probeklausur | 3 | [Folien](vorlesungen/12_wiederholung_klausurvorbereitung.html) · [Handout](vorlesungen/12_wiederholung_klausurvorbereitung-handout.pdf) | [Blatt](labs/uebungen/lab_12_wiederholung.pdf) · [Lösung](labs/uebungen/lab_12_wiederholung-musterloesung.pdf) |
| | **Summe** | | **36** | | |

### Labor (24 UE)

Im Labor entwickeln Sie mit Visual Studio Code und GCC die Steuerung für eine lokale Simulation einer Landesonde. Alle zwölf Labortermine arbeiten am selben Projekt: Labor 1 bis 8 erweitern Ihre Steuerung Schritt für Schritt mit den Sprachmitteln aus der Vorlesung, ohne dass frühere Teile wieder entfernt werden; ab Labor 9 entsteht der Entwurf, den Sie im Testat als Einzelleistung vorführen und erklären.

| Labor | Woche | Aufgabe im Projekt „Mars Lander“ | Thema | UE | Anleitung | Startcode |
|------:|:-----:|------------------------------------------|--------------------|---:|:---------:|:---------:|
| 1 | 1 | „Hello Mars“ & Toolchain: einrichten, übersetzen, erste Ausgabe | Einführung & Setup | 2 | [Anleitung](labs/lab_01_hello_mars.pdf) · [Lösung](labs/lab_01_hello_mars-musterloesung.pdf) | [ZIP](labs/lab_01_hello_mars-startcode.zip) |
| 2 | 2 | Der freie Fall: Telemetrie mit `printf` protokollieren | Variablen & Datentypen | 2 | [Anleitung](labs/lab_02_freier_fall.pdf) · [Lösung](labs/lab_02_freier_fall-musterloesung.pdf) | [ZIP](labs/lab_02_freier_fall-startcode.zip) |
| 3 | 3 | Der Fallschirm: Zweipunktregelung mit `if`/`else`, Flattern durch Hysterese vermeiden | Verzweigungen | 2 | [Anleitung](labs/lab_03_fallschirm.pdf) · [Lösung](labs/lab_03_fallschirm-musterloesung.pdf) | [ZIP](labs/lab_03_fallschirm-startcode.zip) |
| 4 | 4 | Treibstoff-Vorhersage: Vorflugprognose mit Schleifen | Schleifen | 2 | [Anleitung](labs/lab_04_treibstoff_vorhersage.pdf) · [Lösung](labs/lab_04_treibstoff_vorhersage-musterloesung.pdf) | [ZIP](labs/lab_04_treibstoff_vorhersage-startcode.zip) |
| 5 | 5 | Refactoring: Physikfunktionen in ein eigenes Modul, Regler nach Bremsweg | Funktionen | 2 | [Anleitung](labs/lab_05_flugcomputer.pdf) · [Lösung](labs/lab_05_flugcomputer-musterloesung.pdf) | [ZIP](labs/lab_05_flugcomputer-startcode.zip) |
| 6 | 6 | Scan the Planet: Geländeprofil `terrain[]` analysieren und Landezone finden | Arrays & Strings | 2 | [Anleitung](labs/lab_06_scan_the_planet.pdf) · [Lösung](labs/lab_06_scan_the_planet-musterloesung.pdf) | [ZIP](labs/lab_06_scan_the_planet-startcode.zip) |
| 7 | 7 | Sanftes Aufsetzen: Ausgabeparameter und Schubrampe über Zeiger | Zeiger (Teil 1) | 2 | [Anleitung](labs/lab_07_sanftes_aufsetzen.pdf) · [Lösung](labs/lab_07_sanftes_aufsetzen-musterloesung.pdf) | [ZIP](labs/lab_07_sanftes_aufsetzen-startcode.zip) |
| 8 | 8 | Telemetrie-Paket und Blackbox: Daten in einem `struct` bündeln, letzte 50 s im Ringpuffer speichern | Zeiger (Teil 2) & Structs | 2 | [Anleitung](labs/lab_08_blackbox.pdf) · [Lösung](labs/lab_08_blackbox-musterloesung.pdf) | [ZIP](labs/lab_08_blackbox-startcode.zip) |
| 9 | 9 | Projektstart: Zustandsautomat mit `enum`, Landezone durch Suche wählen | Zustandsautomaten (State Machine) | 2 | [Anleitung](labs/lab_09_automat.pdf) · [Lösung](labs/lab_09_automat-musterloesung.pdf) | [ZIP](labs/lab_09_automat-startcode.zip) |
| 10 | 10 | Projektwerkstatt 1: Horizontalflug zur Landezone | Algorithmen & Workshop | 2 | [Anleitung](labs/lab_10_horizontalflug.pdf) | [ZIP](labs/lab_10_horizontalflug-startcode.zip) |
| 11 | 11 | Projektwerkstatt 2: Testen mit Randfällen und Feinabstimmung | Testen & Workshop | 2 | [Anleitung](labs/lab_11_testen_feinabstimmung.pdf) | [ZIP](labs/lab_11_testen_feinabstimmung-startcode.zip) |
| 12 | 12 | The Final Countdown: Vorführung, Code-Erklärung und Highscore-Jagd | Review & Testat | 2 | [Anleitung](labs/lab_12_testat.pdf) | — |
| | | **Summe** | | **24** | | |

**Hinweise:** Folien im Browser öffnen (Speaker View: Taste **S**). Handout-PDF = Folieninhalt mit Skriptnotizen. Quelltexte unter [`vorlesungen/`](vorlesungen/) und [`labs/`](labs/).

### Probeklausur

| Dokument | Studierende | Musterlösung |
|----------|:-----------:|:------------:|
| Probeklausur (Besprechung in Termin 12) | [Aufgaben](labs/probeklausur.pdf) | [Lösung](labs/probeklausur-musterloesung.pdf) |

## Literatur

Zentrale Referenz dieses Moduls:

> **Herold, Helmut; Lurz, Bruno; Wohlrab, Jürgen; Hopf, Matthias**  
> *Grundlagen der Informatik*  
> 4. Auflage, Pearson, 2023

Definitionen, Terminologie und didaktischer Aufbau orientieren sich an diesem Lehrbuch.

Zur Vertiefung der Programmiersprache C empfohlen:

> **Kernighan, Brian W.; Ritchie, Dennis M.**  
> *Programmieren in C*  
> Hanser, München

## Tools und Ressourcen

| Tool | Einsatz | Link |
|------|---------|------|
| **GCC** (GNU Compiler Collection; Sprachstandard C17, unter Windows z. B. über w64devkit) | Übersetzen und Binden der C-Programme in Übung und Labor, ab Labor 1 | [gcc.gnu.org](https://gcc.gnu.org/) |
| **Visual Studio Code** | Editor und Entwicklungsumgebung im Labor, ab Labor 1 | [code.visualstudio.com](https://code.visualstudio.com/) |
| **Starter-Kit „Mars Lander“** | Simulation (`mars_lander_engine.c`), Schnittstelle (`mars_lander.h`) und Ihre Steuerung (`student_control.c`) für alle Labortermine | [ZIP](labs/lab_01_hello_mars-startcode.zip) |
| **QuizAcademy** | Wiederholungsquiz zu Beginn jedes Termins ab Termin 2 | Zugang über die Lehrveranstaltung |

### Programmieraufgaben mit Startcode

Laden Sie das zum Übungsblatt gehörende Startcode-ZIP herunter, entpacken Sie es und lesen Sie zuerst die enthaltene `README.md`. Sie beschreibt die benötigte Sprache und Version, Einrichtung und Ausführung sowie die zu bearbeitenden Dateien. Nummerierte TODOs gehören zur Übung. Jedes Labor beginnt mit einem kleinen eigenständigen Programm zu den neuen Themen; danach folgt die Steuerung des Mars Landers. Ihre Ergebnisse kontrollieren Sie an den erwarteten Ausgaben im Laborblatt.

Das jeweilige Paket enthält die Anleitung und den Startcode. Die Referenzlösung ist kein Bestandteil des Startcode-ZIPs. Quelltexte und Lösungen in einem öffentlichen Repository sind dennoch einsehbar; das ZIP ist keine Zugriffsbeschränkung.

## OER und Lizenz

Dieses Vorlesungsmaterial ist eine **Open Educational Resource (OER)**. Die Vorlesungsinhalte – Texte, Code und Diagramme – stehen unter der Lizenz **[Creative Commons Attribution 4.0 International (CC BY 4.0)](https://creativecommons.org/licenses/by/4.0/)**.

Sie dürfen diese Inhalte teilen und bearbeiten, sofern Sie die Urheberschaft angemessen nennen, zum Beispiel: „Informatik I (T4EIT1002), Daniel Klünder, DHBW Stuttgart, CC BY 4.0“. Der vollständige Lizenztext liegt in der Datei [`LICENSE`](LICENSE) im Repository.

**Ausnahme:** Hochschullogos und andere geschützte Markenzeichen (einschließlich des DHBW-Logos) sind von dieser Lizenz **ausdrücklich ausgenommen**. Sie unterliegen dem Markenrecht der jeweiligen Rechteinhaber und dürfen ohne deren Genehmigung nicht übernommen oder weiterverwendet werden.
