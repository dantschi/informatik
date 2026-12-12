# Programmieraufgaben mit Startcode

Diese Regeln ergänzen die [Projektregeln](../../AGENTS.md) und die jeweils passenden [Fachregeln](../../FACHREGELN.md). Sie gelten für Programmieraufgaben unter `code/labs/` einschließlich Startcode, Referenzlösung, Tests und Paketmetadaten. Der Ablauf ist im Skill [uebungsblatt-erstellen](../../.agents/skills/uebungsblatt-erstellen/SKILL.md) beschrieben.

## Aufbau und Lernziel

- Ordne jedes Projekt über dieselbe Blattkennung zu: `code/labs/lab_NN_thema/` gehört zu `labs/lab_NN_thema.qmd`. Verwende `README.md`, `lab.json`, `starter/`, `solution/` und optional `tests/` (in diesem Kurs nicht verwendet, siehe unten) gemäß [technischer Anleitung](../../TEMPLATE.md#programmieraufgaben-mit-startcode).
- Halte Aufgabenstellung, nummerierte TODOs, vorgegebene Schnittstellen und Tests konsistent. Beschreibe in der aufgabenspezifischen README Einrichtung, genaue Befehle, erlaubte Änderungen, erwartete Ergebnisse und den Ausgangszustand. Berücksichtige Bearbeitungszeit und Vorkenntnisse.
- Beabsichtigt unvollständiger Startcode ist für seinen Lehrzweck korrekt. TODOs dürfen offen bleiben und sind bei Review, Build oder allgemeiner Fehlerbehebung nicht eigenmächtig zu lösen. Eine ausdrücklich beauftragte Bearbeitung der Übungsaufgabe darf sie dagegen ausfüllen.
- Startcode muss standardmäßig übersetzbar bzw. importierbar sein. Noch fehlende Funktionen dürfen klar gekennzeichnete Fehler auslösen. Sind Übersetzungsfehler selbst Teil des Lernziels, dokumentiere und prüfe genau diesen abweichenden Ausgangszustand.
- Referenzlösung und Startcode verwenden dieselben Schnittstellen. Die Referenzlösung muss die Aufgabenstellung erfüllen und die vorgesehenen Tests erfolgreich bestehen. Die PDF-Musterlösung muss mit ihr übereinstimmen.

## Aufbau der Labore im Kurs Informatik I

Diese Festlegungen des Dozenten (11.12.2026) gelten für alle Labore des Projekts „Mars Lander“ und gehen den allgemeinen Abschnitten zu Tests vor.

- **Teil A ist ein neues, einfaches, eigenständiges Programm.** Jedes Labor mit neuen Sprachthemen beginnt mit einem kurzen C-Programm in einer eigenen Quelldatei mit `main` (ab Labor 5 gegebenenfalls mit einem kleinen eigenen Modul), das die neuen Themen des zugehörigen Vorlesungstermins ohne Mars Lander übt. Vorbilder sind `hello.c` (Labor 1) und `fallrechner.c` (Labor 2). Umfang etwa 15–20 min. Das Programm darf Eingaben mit `scanf` lesen, unterscheidet sich inhaltlich von den Aufgaben des Übungsblatts zum selben Termin und hat nach Möglichkeit einen Bezug zur Elektrotechnik oder zur Sonde. Der Startcode enthält ein übersetzbares Gerüst mit nummerierten TODOs, die Referenzlösung das vollständige Programm; das Laborblatt nennt erwartete Ausgaben für Testeingaben einschließlich Randfällen.
- **Erst danach folgt der Mars Lander.** Die weiteren Teile wenden die Themen in der Steuerung an. Teil A und die Pflichtteile am Lander umfassen zusammen etwa 60 min; weitere Fragen sind als „falls Zeit“ oder als Zusatzaufgabe gekennzeichnet.
- **Keine Prüfprogramme.** Laborblatt und Studierendenpaket enthalten keine Selbsttests oder sonstigen Testprogramme: kein Verzeichnis `tests/`, keine Testdateien in `student_files`, keine Aufforderung, einen Test auszuführen, und auch keine von Studierenden zu schreibenden separaten Testprogramme. Die Studierenden kontrollieren ihre Ergebnisse an erwarteten Ausgaben im Laborblatt (etwa Endergebnis eines Szenarios, erste Telemetriezeilen, Prognosezeilen), an Handrechnungen und an der Telemetrie. Vorübergehende Kontrollausgaben mit `printf` im eigenen Programm sind erlaubt. Ob der eigene Stand aus dem Vorlabor vollständig ist oder der Aufholstand verwendet werden sollte, entscheiden die Studierenden ebenfalls an einer im Blatt angegebenen erwarteten Ausgabe.
- **Prüfung für Lehrende über den Build.** `lab.json` prüft Startcode und Referenzlösung: Übersetzen aller Programme (Lander und Programm aus Teil A) mit `-Werror -pedantic` sowie Läufe ohne Eingabe, beim Lander mit `--ohne-animation` in den relevanten Szenarien, jeweils mit erwartetem Rückgabecode 0. Die Checks erhalten keine Standardeingabe; Programme, die mit `scanf` lesen, werden deshalb nur übersetzt, und ihre im Blatt angegebenen Ausgaben werden beim Erstellen von Hand mit GCC nachgeprüft und im Abschnitt „Prüfstand“ der Hinweise für Lehrende dokumentiert.
- **Ausnahmen:** Labore ohne neue Sprachthemen (Projektwerkstatt mit Testprotokoll in Labor 11, Testat in Labor 12) benötigen kein eigenständiges Einstiegsprogramm.

## Werkzeug- und Testvertrag

- Lege Sprache, passende Laufzeit- bzw. Compilerversion und erforderliche Abhängigkeiten fest. Die Rendering-Toolchain ersetzt keine Lehrsprachen-Toolchain. Ergänze bei einer neuen Lehrsprache die tatsächliche Einrichtung in Cloud und CI und berichte nicht verfügbare Prüfungen konkret.
- Deklariere Befehle als Argumentlisten im Manifest. Sie laufen aus `starter/` bzw. `solution/` in isolierten Arbeitskopien, nicht in den versionierten Quellen. Prüfe relevante Normal- und Randfälle.
- Prüfe den erwarteten Starterzustand getrennt von der vollständigen Referenzlösung. Ein erwarteter Rückgabecode ungleich null erfordert ein exakt passendes maschinenlesbares JSON-Ergebnis; ein beliebiger Testfehler oder Prozessabbruch zählt nicht als erwarteter Fehler. Keine pauschale Fehlerunterdrückung verwenden.
- Passe den Erwartungsvertrag nicht an, um einen unerwarteten Defekt als Erfolg umzudeuten. Prüfe bei Abweichungen Aufgabenstellung, TODO-Zuordnung, Referenzlösung und Testergebnis.

## Studierendenpaket

- `student_files` ist die ausdrückliche Liste der auszuliefernden Dateien. Sie enthält die Anleitung, den Startcode, erforderliche Projektdaten und freigegebene Tests. Nimm keine Referenzlösung, internen Tests, Zugangsdaten, Caches oder Buildreste in diese Liste auf.
- Erzeuge das ZIP über den gemeinsamen Build und prüfe die tatsächlich entpackte Datei nochmals mit dem Startervertrag. Alle benötigten Projektdateien müssen enthalten sein; das Paket darf keine Dateien aus dem ursprünglichen Checkout benötigen.
- Das Quarto-Profil `solution` steuert die PDF-Ausgabe. Es verbirgt weder Quellcode noch Referenzlösungen im Git-Repository. In einem öffentlichen Repository ist auch `solution/` öffentlich lesbar; vertrauliche oder später freizugebende Lösungen benötigen eine dafür geeignete getrennte Ablage.
