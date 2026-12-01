<!-- TODO TEMPLATE-TEIL BEGINN: Für eine konkrete Veranstaltung diesen gesamten Block bis einschließlich TODO TEMPLATE-TEIL ENDE löschen. -->

# DHBW Quarto Vorlesungstemplate

Ein Template zum Entwerfen, Prüfen und Veröffentlichen von Vorlesungsmaterial an der DHBW Stuttgart, insbesondere für informationstechnische Fächer im Studiengang Elektro- und Informationstechnik. Es verbindet Quarto-Websites, Vorträge, Handouts, Übungen, Quizfragen und gemeinsame Anleitungen für KI-Tools.

Dies ist ein inoffizielles Dozenten-Template, keine offizielle DHBW-Software.

> **TODO beim Anlegen einer echten Veranstaltung:** Ersetzen Sie die Platzhalter in der [Homepage-Vorlage weiter unten](#informatik-i-t4eit1002). Löschen Sie danach den gesamten oberen Template-Teil zwischen `TODO TEMPLATE-TEIL BEGINN` und `TODO TEMPLATE-TEIL ENDE`, einschließlich beider Kommentarzeilen. Der Veranstaltungsinhalt unterhalb der Endmarkierung bleibt erhalten.

## Was das Template enthält

| Bereich | Funktion |
|---------|----------|
| Kurswebsite | `index.qmd` übernimmt den Inhalt dieser README als Startseite. |
| Vorlesungen | Reveal.js-Folien mit vollständigen Lernnotizen, aktivierender Einstiegsfrage und späterer Auflösung. |
| Handouts | PDF mit Folieninhalt und zugehörigen Lernnotizen. |
| Übungsblätter | Gemeinsame Quarto-Quelle für Studierenden-PDF und getrennte Musterlösung. |
| Programmieraufgaben | Optionaler Startcode, Referenzlösung und Tests; geprüftes Startcode-ZIP als Download. |
| Quizfragen | QuizAcademy-CSV mit Formatvalidator sowie Regeln für Verständnis, Transfer und angemessenen Anspruch. |
| KI-Unterstützung | Toolübergreifende `AGENTS.md`-Regeln, Fachregeln, Kursglossar und sechs Aufgaben-Skills. |
| Gemeinsamer Build | Versionsgebundene Werkzeuge für Cloud und GitHub Actions; Veröffentlichung erst nach erfolgreicher Prüfung. |

Die Quellen liegen unter `vorlesungen/`, `labs/`, `quizacademy/` und für Programmierprojekte unter `code/labs/`. Layout, Diagramme und Profile sind vorbereitet. Die technische Anleitung und alle Konventionen stehen in [TEMPLATE.md](TEMPLATE.md).

## So funktioniert der Ablauf

1. Kursrahmen, Lernziele und Begriffsfestlegungen in der unteren Homepage-Vorlage und in [GLOSSAR.md](GLOSSAR.md) pflegen.
2. Folien, Lernnotizen, Übungen und Quizfragen aus diesen Vorgaben entwickeln. Die [Projektregeln](AGENTS.md) und [Fachregeln](FACHREGELN.md) unterstützen konsistente, fachlich geprüfte Inhalte.
3. Den gemeinsamen Build ausführen. Er erzeugt Website, Handouts, beide Übungsblattfassungen und vorhandene Startcode-Pakete zunächst in einem frischen Arbeitsverzeichnis. Nur ein vollständig erfolgreicher Lauf übernimmt die angeforderten Ergebnisse.
4. Frische Ausgaben fachlich und visuell prüfen. Die veröffentlichbaren Materialien liegen in `_site/`; ein erfolgreicher Build allein belegt keine didaktische Qualität.
5. GitHub Actions führt bei Pull Requests und Pushes auf `main` denselben vollständigen Build aus. Nach Erfolg veröffentlicht der Workflow auf `main` die geprüften Materialien auf `gh-pages`.

## Schnellstart

Erstellen Sie über **Use this template** ein eigenes GitHub-Repository und klonen Sie es. Die gemeinsame Build-Umgebung unterstützt Linux x86_64 mit Debian 13 oder Ubuntu 24.04; das mitgelieferte Programmierbeispiel benötigt Python 3.12. Voraussetzungen und Werkzeugversionen sind unter [Build-Umgebung einrichten](TEMPLATE.md#build-umgebung-einrichten) beschrieben.

```bash
# Einmalig: Systempakete benötigen Root-Rechte oder sudo.
bash scripts/setup.sh --system-deps
bash scripts/setup.sh

# In jeder neuen Bash-Sitzung aktivieren und Materialien bauen.
source scripts/activate.sh
python3 scripts/build-materials.py all

# Website lokal ansehen.
quarto preview
```

Für gezielte Arbeitsstände stehen `website`, `handouts`, `labs` und `code` als Teilbefehle des Builders bereit. Der vollständige Abschluss verwendet `all`. Weitere Aufrufe und Ausgabepfade stehen unter [Lokal arbeiten](TEMPLATE.md#lokal-arbeiten).

## Eine Veranstaltung aus dem Template erstellen

- Platzhalter in `_quarto.yml` und der unteren Homepage-Vorlage durch die tatsächlichen Kursdaten ersetzen.
- Beispiele in `vorlesungen/`, `labs/`, `code/labs/` und `GLOSSAR.md` passend zum Kurs übernehmen oder ersetzen. Unbenutzte Beispiel- und Probeklausurzeilen aus der Kursübersicht entfernen.
- Den oberen Template-Teil an den TODO-Markierungen vollständig löschen. `index.qmd` behält seinen Include von `README.md`: Solange der obere Teil vorhanden ist, zeigt die Website beide Teile; danach zeigt sie nur die Veranstaltung.
- Die übernommene Veranstaltung mit dem vollständigen Build prüfen. Details stehen unter [Neues Modul anlegen](TEMPLATE.md#neues-modul-anlegen).

Das mitgelieferte [Python-Beispiel „Suchen und Zählen“](code/labs/lab_02_suchen/README.md) zeigt die Trennung von Startcode, Referenzlösung und Tests. Sein Download entsteht beim Build unter `_site/labs/lab_02_suchen-startcode.zip`. Anleitung und Paketkonventionen stehen unter [Programmieraufgaben mit Startcode](TEMPLATE.md#programmieraufgaben-mit-startcode).

## KI-Skills verwenden

Für die Arbeit mit diesem Template stehen sechs projektbezogene Skills unter `.agents/skills/` bereit. Öffnen Sie das Repository als Arbeitsverzeichnis in Ihrem KI-Tool und beachten Sie die [Projektregeln](AGENTS.md), die passenden [Fachregeln](FACHREGELN.md) und die Begriffsfestlegungen im [Kursglossar](GLOSSAR.md).

| Skill | Verwendung |
|-------|------------|
| [kurs-planen](.agents/skills/kurs-planen/SKILL.md) | Kursrahmen, Lernziele, Einheitenfolge und Zeitbudget planen |
| [einheit-erstellen](.agents/skills/einheit-erstellen/SKILL.md) | Folien mit vollständigen Lernnotizen, Beispielen und Übungen erstellen oder überarbeiten |
| [uebungsblatt-erstellen](.agents/skills/uebungsblatt-erstellen/SKILL.md) | Aufgaben und überprüfte Musterlösungen mit getrennten PDF-Versionen erstellen |
| [quiz-erstellen](.agents/skills/quiz-erstellen/SKILL.md) | QuizAcademy-Fragen aus vorhandenen Vorlesungen erstellen und das CSV-Format prüfen |
| [material-review](.agents/skills/material-review/SKILL.md) | Fachliche und didaktische Befunde mit Fundstellen und Verbesserungsvorschlägen erhalten |
| [material-validieren](.agents/skills/material-validieren/SKILL.md) | Frische HTML-/PDF-Ausgaben bauen und auf Vollständigkeit, Lesbarkeit und Lösungstrennung prüfen |

Nennen Sie im Auftrag den gewünschten Skill und das konkrete Ziel, zum Beispiel:

> Nutzen Sie den Skill `einheit-erstellen` für eine 90-minütige Einheit zu synchronen Automaten. Übernehmen Sie Vorkenntnisse und technische Annahmen aus dem Kurskontext. Erhalten Sie bei der Überarbeitung vorhandene Struktur und Inhalte.

Die automatische Skill-Erkennung hängt vom KI-Tool ab. Falls nötig, geben Sie die Anleitung ausdrücklich vor: „Lesen Sie `.agents/skills/einheit-erstellen/SKILL.md` und bearbeiten Sie meinen Auftrag nach diesem Ablauf.“ Befehle aus den Anleitungen werden im Repository-Stamm ausgeführt.

Dokumentieren Sie Modul, Semester, Vorkenntnisse, Lernziele, Zeitbudget und gegebenenfalls Sprache, Hardware und Zeitmodell im Abschnitt „Kursrahmen und Lernziele“ der untenstehenden Homepage-Vorlage. Bereits bekannte Angaben werden übernommen; die Skills fragen nur entscheidende Lücken nach. Größere didaktische Umstrukturierungen werden standardmäßig begründet vorgeschlagen. Ein Review ändert ohne Korrekturauftrag keine Materialien; ein erfolgreicher Build ersetzt keine fachliche Prüfung.

Weitere Hinweise einschließlich des CSV-Validators stehen unter [Projekt-Skills verwenden](TEMPLATE.md#projekt-skills-verwenden).

Für einen größeren Review können Sie ein [abgegrenztes Prüfpaket](.agents/skills/material-review/references/pruefpaket-vorlage.md) verwenden. Es hält Materialien, Lernziele, Voraussetzungen und Prüfgrenzen fest und ermöglicht getrennte fachliche und didaktische Prüfblicke ohne bisherigen Chatverlauf, sofern das KI-Tool dies unterstützt. Ein [ausgefülltes Beispiel](.agents/skills/material-review/examples/pruefpaket-lab-02-suchen.md) liegt bei.

Die Skills berücksichtigen außerdem [Verständnis, Folienabstand und Prüfungsvorbereitung](TEMPLATE.md#aufgaben-für-verständnis-und-prüfungsvorbereitung): eigenständige Denkschritte, passende Hilfen und einen abgestuften Anspruch. Die Einschätzung richtet sich nach Lernzielen und vorhandenen Prüfungsvorgaben; tatsächliche Bearbeitungszeiten und Rückmeldungen helfen bei der Kalibrierung.

## Homepage-Vorlage für die Veranstaltung

> **TODO:** Ab der folgenden Endmarkierung steht der spätere Veranstaltungsinhalt. Passen Sie ihn an Ihren Kurs an und entfernen Sie den darüberliegenden Template-Teil wie oben beschrieben. Die Lizenzangaben am Ende gehören weiterhin zur Veranstaltung.

<!-- TODO TEMPLATE-TEIL ENDE: Bis einschließlich dieser Kommentarzeile löschen; die folgende Veranstaltungs-Homepage behalten. -->

<!-- TODO VERANSTALTUNG: Platzhalter und Beispielzeilen durch reale Kursdaten und Materialien ersetzen; diesen Kommentar anschließend entfernen. -->

# Informatik I (T4EIT1002)

Herzlich willkommen zur Vorlesung **Informatik I (T4EIT1002)** an der Dualen Hochschule Baden-Württemberg Stuttgart, Studiengang Elektrotechnik und Informationstechnik, Studienrichtung Elektronik.

**Dozent:** Prof. Dr.-Ing. Daniel Klünder\
**Kurswebsite:** [dantschi.github.io/informatik](https://dantschi.github.io/informatik/)\
**Repository:** [github.com/dantschi/informatik](https://github.com/dantschi/informatik)

Auf dieser Seite finden Sie Folien, Handouts, Übungsblätter und Laboranleitungen zu allen Terminen, sobald sie veröffentlicht sind. Die Quelltexte liegen im Repository unter [`vorlesungen/`](vorlesungen/) und [`labs/`](labs/).

Die Vorlesung führt vom Aufbau eines Rechners und dem Weg vom Quelltext zum ausführbaren Programm über Datentypen, Kontrollstrukturen und Funktionen bis zu Arrays, Zeigern, Strukturen und ersten Algorithmen in der Programmiersprache C. Im Labor wenden Sie jedes neue Sprachmittel unmittelbar an: Schritt für Schritt entsteht im Projekt „Mars Lander“ die Steuerung einer simulierten Landesonde, die Sie zum Abschluss vorführen und erklären.

## Kursrahmen und Lernziele

| Rahmen | Angaben zur Veranstaltung |
|--------|---------------------------|
| Studiengang und Studienrichtung | Elektrotechnik und Informationstechnik, Studienrichtung Elektronik |
| Semester | 1. Studienjahr, Moduldauer ein Semester (Modulhandbuch). Das konkrete Semester ist noch festzulegen. |
| Vorausgesetzte Kenntnisse | Laut Modulhandbuch keine; Programmierkenntnisse werden nicht vorausgesetzt. Überschneidungen mit Digitaltechnik (T4EIT1010) bei Zahlensystemen und Boolescher Algebra werden je nach Semesterlage abgestimmt. |
| Präsenz- und Selbstlernzeit | Workload 150 h (5 ECTS-Leistungspunkte): Präsenz 60 h, Selbststudium 90 h. Die Präsenzzeit umfasst 60 Unterrichtseinheiten (UE) à 45 min: 36 UE Vorlesung mit Übungen (12 Termine à 3 UE) und 24 UE Labor (10 Labortermine). |
| Lehrformen | Vorlesung, Übung, Labor |
| Prüfungsform und Hilfsmittel | Kombinierte Prüfung, benotet: Entwurf 60 % und Klausur 40 %; Prüfungsumfang laut Prüfungsordnung. Planungsannahme: Der Entwurf ist das Laborprojekt „Mars Lander“ mit Testat in Labor 10. Klausurdauer und zugelassene Hilfsmittel werden noch bekanntgegeben. |
| Technische Voraussetzungen | Programmiersprache C; C++ nur im Ausblick (Termin 11). Compiler GCC und Editor Visual Studio Code, Einrichtung in Labor 1. C-Standard, Compileroptionen und Werkzeugversionen werden noch festgelegt. Unterrichtssprache Deutsch, englische Fachbegriffe werden zugeordnet (Modulhandbuch: Deutsch/Englisch). |
| Modulvorgaben | Modulhandbuch T4EIT1002 Informatik I (Computer Science I), Studienbereich Technik, DHBW Stuttgart: formale Angaben, Lehr- und Prüfungsformen, Workload, Qualifikationsziele, Inhalte und Literatur. Fassung bzw. Stand noch zu ergänzen. Themen und Reihenfolge folgen der Gliederung des Vorjahres. |

Die folgenden Lernziele konkretisieren die Fach- und Methodenkompetenzen des Modulhandbuchs. Nach Abschluss der Veranstaltung können Sie:

1. den Aufbau eines Rechners nach dem Von-Neumann-Modell erklären und beschreiben, wie Präprozessor, Compiler und Linker aus mehreren Quelldateien ein ausführbares Programm erzeugen.
2. für die Größen einer technischen Aufgabe geeignete Datentypen wählen, das Ergebnis von Ausdrücken einschließlich Ganzzahldivision und Typumwandlung vorhersagen sowie Werte formatiert ein- und ausgeben.
3. Abläufe mit Verzweigungen und Schleifen strukturiert formulieren, in C implementieren und ihr Verhalten für gegebene Eingaben einschließlich Randfällen bestimmen.
4. Programme in Funktionen mit klar spezifizierten Schnittstellen zerlegen und dabei Gültigkeitsbereich und Lebensdauer von Variablen sowie Wertübergabe und Übergabe von Adressen über Zeiger unterscheiden.
5. Daten mit Arrays, Strings, Strukturen und Aufzählungstypen modellieren, über Zeiger auf sie zugreifen und Zugriffe außerhalb gültiger Grenzen als Fehler erkennen.
6. lineare und binäre Suche sowie ein einfaches Sortierverfahren anwenden, implementieren und ihren Aufwand vergleichen.
7. Programme mit Normal- und Randfällen systematisch testen, Fehler eingrenzen und einzelne Bits mit Bitoperatoren setzen, löschen und prüfen.
8. eine Steuerung als Zustandsautomat entwerfen, im Team implementieren und testen und den eigenen Code fachlich erklären.
9. den Grundgedanken der Kapselung in der objektorientierten Programmierung am Unterschied zwischen einer C-Struktur und einer C++-Klasse erläutern.

Die ausführliche Planung der Termine mit Ablauf, Einstiegsfragen, Übungen, Literaturbezug und Prüfungsbezug steht für Lehrende im [Kursplan](KURSPLAN.md).

## Kursübersicht

Der rote Faden der Veranstaltung:

**Vom Quelltext zum Programm → Daten und Kontrollstrukturen → Funktionen, Arrays und Zeiger → Strukturen, Algorithmen und Qualität**

Die Präsenzzeit verteilt sich auf **36 UE Vorlesung mit Übungen** und **24 UE Labor**. Geplant sind zwölf Wochen mit je 3 UE Vorlesung und 2 UE Labor: Vorlesungstermin 1 liegt in Woche 1, Vorlesungstermin 2 in Woche 2 usw.; das Labor folgt jeweils auf die Vorlesung derselben Woche. Die genauen Termine richten sich nach dem Stundenplan. „—“ bedeutet: Material ist geplant und wird ergänzt, sobald es erstellt und geprüft ist.

### Vorlesung mit Übungen (36 UE)

| Termin | Thema | Schwerpunkte | UE | Vorlesung | Übung |
|-------:|--------------------|--------------------------------------------|---:|:---------:|:-------:|
| 1 | Einführung & Architektur | Von-Neumann-Architektur, Hardware/Software-Schnittstelle, vom Quellcode zur ausführbaren Datei (Compiler, Linker) | 3 | — | — |
| 2 | Daten & Operatoren | Zahlensysteme (binär, hexadezimal), Datentypen (`int`, `double`), Ein- und Ausgabe (`printf`, `scanf`) | 3 | — | — |
| 3 | Logik & Kontrollstrukturen | Boolesche Logik und Algebra, Verzweigungen (`if`, `switch`), Hysterese und Schwellwerte | 3 | — | — |
| 4 | Schleifen (Loops) | `while`, `do`-`while`, `for`, Inkrement und Dekrement, Endlosschleifen und Zählschleifen | 3 | — | — |
| 5 | Funktionen & Modularisierung | Parameter und Rückgabewerte, Stack-Frame und Gültigkeitsbereich (lokal/global), Header-Dateien | 3 | — | — |
| 6 | Arrays & Strings | Speicherlayout von Arrays, Indizes und Grenzprüfung, Strings als `char`-Arrays | 3 | — | — |
| 7 | Zeiger (Pointers) Teil I | Adressoperator `&` und Dereferenzierung `*`, Schwerpunkt Call-by-Reference | 3 | — | — |
| 8 | Structs & Zeiger Teil II | Definition von `struct`, `enum` für Zustandsautomaten, Pfeiloperator `->` | 3 | — | — |
| 9 | Algorithmen | Suchen (linear, binär), einfaches Sortieren (Bubble Sort), Komplexität (Grundidee) | 3 | — | — |
| 10 | Qualität & Hardwarenähe | Bitmanipulation (bitweises ODER und UND, Schieben), Testen und Debugging, Präprozessor (`#define`) | 3 | — | — |
| 11 | Ausblick OOP (C++) | Klassen und Structs, Kapselung, Ausblick auf Informatik II | 3 | — | — |
| 12 | Wiederholung & Klausurvorbereitung | Zentrale Aufgabentypen, Besprechung der Probeklausur | 3 | — | — |
| | **Summe** | | **36** | | |

### Labor (24 UE)

Im Labor entwickeln Sie mit Visual Studio Code und GCC die Steuerung für eine lokale Simulation einer Landesonde. Labor 1 bis 7 wenden die Sprachmittel aus der Vorlesung Schritt für Schritt im Projekt an; ab Labor 8 entsteht der Entwurf, den Sie im Testat vorführen und erklären.

| Labor | Woche | Aufgabe im Projekt „Mars Lander“ | Thema | UE | Anleitung | Startcode |
|------:|:-----:|------------------------------------------|--------------------|---:|:---------:|:---------:|
| 1 | 1 | „Hello Mars“ & Toolchain: einrichten, übersetzen, erste Ausgabe | Einführung & Setup | 2 | — | — |
| 2 | 2 | Der freie Fall: Telemetrie mit `printf` protokollieren | Variablen & Datentypen | 2 | — | — |
| 3 | 3 | Der Fallschirm: Zweipunktregelung mit `if`/`else`, Flattern durch Hysterese vermeiden | Verzweigungen | 2 | — | — |
| 4 | 4 | Treibstoff-Vorhersage: Restflugzeit mit Schleifen abschätzen | Schleifen | 2 | — | — |
| 5 | 5 | Refactoring: Code in Funktionen gliedern | Funktionen | 2 | — | — |
| 6 | 6–7 | Scan the Planet: Geländeprofil `terrain[]` analysieren und Landezone finden, Einstieg in Zeiger | Arrays & Zeiger (Teil 1) | 4 | — | — |
| 7 | 8 | Telemetrie-Paket: Daten in einem `struct` bündeln und per Zeiger an Funktionen übergeben | Zeiger (Teil 2) & Structs | 2 | — | — |
| 8 | 9 | Projektstart: Zustandsautomat mit `enum` | Zustandsautomaten (State Machine) | 2 | — | — |
| 9 | 10–11 | Projektwerkstatt: horizontale Steuerung, Gruppenarbeit und Feinabstimmung | Algorithmen & Workshop | 4 | — | — |
| 10 | 12 | The Final Countdown: Vorführung, Code-Erklärung und Highscore-Jagd | Review & Testat | 2 | — | — |
| | | **Summe** | | **24** | | |

**Hinweise:** Folien im Browser öffnen (Speaker View: Taste **S**). Handout-PDF = Folieninhalt mit Skriptnotizen. Quelltexte unter [`vorlesungen/`](vorlesungen/) und [`labs/`](labs/).

### Probeklausur

| Dokument | Studierende | Musterlösung |
|----------|:-----------:|:------------:|
| Probeklausur (Besprechung in Termin 12) | — | — |

## Literatur

Zentrale Referenz dieses Moduls:

> **Herold, Helmut; Lurz, Bruno; Wohlrab, Jürgen**  
> *Grundlagen der Informatik*  
> Pearson Studium, München (Auflage wird noch festgelegt)

Definitionen, Terminologie und didaktischer Aufbau orientieren sich an diesem Lehrbuch.

Zur Vertiefung der Programmiersprache C empfohlen:

> **Kernighan, Brian W.; Ritchie, Dennis M.**  
> *Programmieren in C*  
> Hanser, München

## Tools und Ressourcen

| Tool | Einsatz | Link |
|------|---------|------|
| **GCC** (GNU Compiler Collection; Version und C-Standard werden noch festgelegt) | Übersetzen und Binden der C-Programme in Übung und Labor, ab Labor 1 | [gcc.gnu.org](https://gcc.gnu.org/) |
| **Visual Studio Code** | Editor und Entwicklungsumgebung im Labor, ab Labor 1 | [code.visualstudio.com](https://code.visualstudio.com/) |
| **Starter-Kit „Mars Lander“** | Lokale Simulation (`engine.c`) und eigene Steuerung (`student.c`) für alle Labortermine | Bereitstellung mit Labor 1 |

### Kursglossar

Das [Kursglossar](GLOSSAR.md) erklärt die bevorzugten Fachbegriffe, ihre Bedeutung und die Zuordnung zu Synonymen, englischen Bezeichnungen und C-Sprachmitteln. Diese Bezeichnungen gelten gemeinsam für Folien, Übungen, Labor und Quiz.

### Programmieraufgaben mit Startcode

Laden Sie das zum Übungsblatt gehörende Startcode-ZIP herunter, entpacken Sie es und lesen Sie zuerst die enthaltene `README.md`. Sie beschreibt die benötigte Sprache und Version, Einrichtung, Ausführung und Tests sowie die zu bearbeitenden Dateien. Nummerierte TODOs gehören zur Übung; noch nicht bestandene Funktionstests können der dokumentierte Ausgangszustand sein.

Das jeweilige Paket enthält die Anleitung, Startcode und freigegebene Tests. Die Referenzlösung ist kein Bestandteil des Startcode-ZIPs. Quelltexte und Lösungen in einem öffentlichen Repository sind dennoch einsehbar; das ZIP ist keine Zugriffsbeschränkung.

## OER und Lizenz

Dieses Vorlesungsmaterial ist eine **Open Educational Resource (OER)**. Die Vorlesungsinhalte – Texte, Code und Diagramme – stehen unter der Lizenz **[Creative Commons Attribution 4.0 International (CC BY 4.0)](https://creativecommons.org/licenses/by/4.0/)**.

Sie dürfen diese Inhalte teilen und bearbeiten, sofern Sie die Urheberschaft angemessen nennen, zum Beispiel: „Informatik I (T4EIT1002), Daniel Klünder, DHBW Stuttgart, CC BY 4.0“. Der vollständige Lizenztext liegt in der Datei [`LICENSE`](LICENSE) im Repository.

**Ausnahme:** Hochschullogos und andere geschützte Markenzeichen (einschließlich des DHBW-Logos) sind von dieser Lizenz **ausdrücklich ausgenommen**. Sie unterliegen dem Markenrecht der jeweiligen Rechteinhaber und dürfen ohne deren Genehmigung nicht übernommen oder weiterverwendet werden.
