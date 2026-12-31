#!/usr/bin/env python3
"""Automatischer Testlauf aller Steuerungen im Testat (nur für Lehrende).

Übersetzt je Person die vier Dateien der Steuerung zusammen mit der
unveränderten Engine aus code/engine/, fliegt jeden Startzustand der
übergebenen Liste und schreibt eine Übersicht mit Highscore. Das Werkzeug
stellt fest, was geschehen ist; es bewertet nicht.

Aufruf:   python3 tools/testat/testlauf.py ABGABEN STARTLISTE.json
Anleitung, Dateiformat und Sicherheitshinweise: tools/testat/README.md

Python ab 3.9, nur Standardbibliothek; Linux, macOS und Windows.
"""

from __future__ import annotations

import argparse
import concurrent.futures
import csv
from dataclasses import dataclass, field
import datetime
import hashlib
import html
import json
import math
import os
from pathlib import Path
import re
import secrets
import shutil
import signal
import subprocess
import sys
import tempfile
import threading
import time
from urllib.parse import quote


REPOSITORY = Path(__file__).resolve().parents[2]
ENGINE_ORDNER = REPOSITORY / "code" / "engine"
ENGINE_DATEIEN = ("mars_lander_engine.c", "mars_lander.h")
ABGABE_DATEIEN = ("student_control.c", "steuerung.h", "lander_physik.c", "lander_physik.h")
BEISPIELLISTE = Path(__file__).resolve().with_name("startzustaende_beispiel.json")

KURSOPTIONEN = ("-std=c17", "-Wall", "-Wextra")  # wie in allen Laborblättern
UEBERSETZUNG_ZEITGRENZE = 60.0       # s
UEBERSETZUNG_AUSGABEGRENZE = 10**6   # Byte
QUELLDATEI_GRENZE = 10**6            # Byte
WINDOWS = os.name == "nt"
PROGRAMM = "lander.exe" if WINDOWS else "lander"
SCHWERKRAFT_MARS = 3.711             # m/s^2, wie in mars_lander.h
BESTENLISTE_PLAETZE = 5              # so viele Ränge zeigt highscore.html
ABBRUCHSIGNALE = ("SIGINT", "SIGTERM", "SIGHUP")  # Strg+C, kill, geschlossenes Terminal

# Schlüssel eines Startzustands und die zugehörige Option der Engine. Die
# Schwerkraft fehlt absichtlich: Das Testat verwendet die Marsschwerkraft.
START_OPTIONEN = {
    "szenario": "--szenario",
    "start_x": "--start-x",
    "start_y": "--start-y",
    "start_hs": "--start-hs",
    "start_vs": "--start-vs",
    "treibstoff": "--treibstoff",
    "wind": "--wind",
}

# Ergebnis -> (Zeichen, Kurztext, Bedeutung, Farbklasse). Die ersten vier
# meldet die Engine, die übrigen stellt der Testlauf fest. Zeichen und Text
# stehen immer dabei, die Farbe ist nur eine Zugabe.
ERGEBNISSE = {
    "gelandet": ("✓", "gelandet", "Landung auf einer Landezone", "gut"),
    "absturz": ("✗", "Absturz", "Aufprall zu schnell oder außerhalb einer Landezone", "flug"),
    "signal_verloren": ("?", "Signal weg", "Sonde hat die simulierte Welt verlassen", "flug"),
    "treibstoff_leer": ("○", "Tank leer", "Treibstoff vor dem Aufsetzen verbraucht", "flug"),
    "programmabbruch": ("!", "Abbruch", "Programm abgestürzt oder mit Fehler beendet", "technik"),
    "zeitueberschreitung": ("!", "Zeit", "Zeitgrenze überschritten, etwa Endlosschleife", "technik"),
    "ausgabe_zu_gross": ("!", "Ausgabe", "Ausgabegrenze überschritten, Lauf abgebrochen", "technik"),
    "kein_ergebnis": ("!", "ohne Ergebnis", "keine gültige Ergebniszeile der Engine", "technik"),
    "uebersetzungsfehler": ("–", "nicht übersetzt", "Compiler oder Linker meldet Fehler", "technik"),
    "datei_fehlt": ("–", "Datei fehlt", "Abgabe unvollständig", "technik"),
    "nicht_geprueft": ("–", "nicht geprüft", "Störung des Testlaufs, bitte wiederholen", "technik"),
}
ENGINE_CODES = {"gelandet": 0, "absturz": 1, "signal_verloren": 2, "treibstoff_leer": 3}
ERGEBNIS_FELDER = {"ergebnis", "code", "szenario", "zeit", "x", "y", "hs", "vs", "treibstoff"}

# Wird zusammen mit der Engine übersetzt. Das main der Engine heißt dafür
# mars_lander_main (Option -D, der Quelltext bleibt unverändert). Erst wenn
# es zurückgekehrt ist, folgt die Marke, eine Zufallszahl je Testlauf: Die
# Zeile davor stammt dann von der Engine und nicht von der Steuerung. Unter
# Linux und macOS begrenzt main außerdem Rechenzeit, Speicher, Dateigröße und
# Kindprozesse und gibt jede Zeile sofort aus, damit die Telemetrie auch bei
# einem Absturz des Programms bis zum letzten Schritt erhalten bleibt. Unter
# Windows unterdrückt es das Fenster bei Abstürzen.
KONTROLLE_C = """\
#define _DEFAULT_SOURCE
#define _DARWIN_C_SOURCE
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/resource.h>
static void begrenzen(int was, rlim_t wert) {
    struct rlimit grenze;
    if (getrlimit(was, &grenze) == 0 && wert < grenze.rlim_max) {
        grenze.rlim_cur = wert;
        grenze.rlim_max = wert;
        setrlimit(was, &grenze);
    }
}
#endif
int mars_lander_main(int argc, char *argv[]);
int main(int argc, char *argv[]) {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#else
    begrenzen(RLIMIT_CORE, 0);
    begrenzen(RLIMIT_CPU, @RECHENZEIT@);
    begrenzen(RLIMIT_FSIZE, 16UL << 20);
    begrenzen(RLIMIT_AS, 1UL << 30);
    begrenzen(RLIMIT_NPROC, 0);
    setvbuf(stdout, NULL, _IOLBF, BUFSIZ);
#endif
    int rueckgabe = mars_lander_main(argc, argv);
    printf("%s\\n", "@MARKE@");
    return rueckgabe;
}
"""

# Steuerung ohne Schub. Ihr Flug prüft jeden Startzustand, bevor eine Abgabe
# läuft, und liefert Starttreibstoff und Startgeschwindigkeit zum Vergleich.
FREIER_FALL_C = """\
#include "mars_lander.h"
void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
}
void student_control_logic(double x, double y, double hs, double vs, int fuel,
                           int *out_power, int *out_angle) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
    *out_power = 0;
    *out_angle = 0;
}
void student_finish(int ergebnis) { (void)ergebnis; }
"""


class Bedienfehler(Exception):
    """Fehler, den die aufrufende Person beheben kann (Rückgabewert 2)."""


# --- DATEN -----------------------------------------------------------------

@dataclass
class Start:
    nummer: int
    name: str
    szenario: int
    optionen: list[str]
    treibstoff: int = 0      # Starttreibstoff in l, aus dem Probelauf
    vs: float = 0.0          # Start-Vertikalgeschwindigkeit in m/s, ebenso

    @property
    def angaben(self) -> str:
        """Optionen ohne führende Striche, für die Tabellenkalkulation."""
        paare = zip(self.optionen[::2], self.optionen[1::2])
        return ", ".join(f"{option.lstrip('-')} {zahl(wert)}" for option, wert in paare)


@dataclass
class Lauf:
    """Ende eines Prozesses mit begrenzter Zeit und Ausgabe."""
    rueckgabe: int
    stdout: bytes
    stderr: bytes
    zeit_abgelaufen: bool
    zu_viel_ausgabe: bool


@dataclass
class Flug:
    start: Start
    ergebnis: str
    werte: dict = field(default_factory=dict)   # Ergebniszeile der Engine
    hinweise: list[str] = field(default_factory=list)
    telemetrie: str = ""     # Pfad relativ zum Ergebnisordner, "": kein Lauf
    blackbox: str = ""       # ebenso, "": kein Lauf oder nichts aufgezeichnet

    @property
    def highscore(self) -> int:
        """Resttreibstoff in l, wenn gelandet, sonst 0."""
        return self.werte["treibstoff"] if self.ergebnis == "gelandet" else 0

    @property
    def zusatz(self) -> str:
        """Resttreibstoff bei einer Landung, Grund bei einem Absturz (wie die Engine)."""
        if self.ergebnis == "gelandet":
            return f"{self.highscore} l"
        if self.ergebnis != "absturz":
            return ""
        if abs(self.werte["vs"]) >= 40.0:    # LANDUNG_MAX_VS
            return "vs zu groß"
        if abs(self.werte["hs"]) >= 20.0:    # LANDUNG_MAX_HS
            return "hs zu groß"
        return "Zone verfehlt"


@dataclass
class Person:
    kennung: str
    fluege: list[Flug]
    warnungen: int = 0
    hinweise: list[str] = field(default_factory=list)
    compilerdatei: str = ""

    @property
    def landungen(self) -> int:
        return sum(flug.ergebnis == "gelandet" for flug in self.fluege)

    @property
    def summe(self) -> int:
        return sum(flug.highscore for flug in self.fluege)


# --- EINGABEN --------------------------------------------------------------

def startliste_lesen(pfad: Path) -> tuple[str, list[Start]]:
    """Liest Bezeichnung und Startzustände; unbekannte Angaben sind Fehler."""
    try:
        dokument = json.loads(pfad.read_text(encoding="utf-8-sig"))
    except (OSError, ValueError) as fehler:
        raise Bedienfehler(f"Startliste {pfad} nicht lesbar: {fehler}") from fehler
    eintraege = dokument.get("starts") if isinstance(dokument, dict) else None
    if not isinstance(eintraege, list) or not eintraege:
        raise Bedienfehler(f'Startliste {pfad}: Das Feld "starts" mit mindestens einem Start fehlt.')
    starts = []
    for nummer, eintrag in enumerate(eintraege, start=1):
        if not isinstance(eintrag, dict):
            raise Bedienfehler(f"Start {nummer}: Erwartet wird ein Objekt {{…}}.")
        if "schwerkraft" in eintrag:
            raise Bedienfehler(f"Start {nummer}: Das Testat verwendet die Marsschwerkraft, "
                               '"schwerkraft" ist nicht vorgesehen.')
        unbekannt = sorted(set(eintrag) - set(START_OPTIONEN) - {"name"})
        if unbekannt:
            raise Bedienfehler(f"Start {nummer}: unbekannte Angabe {', '.join(unbekannt)}; "
                               f"erlaubt sind name, {', '.join(START_OPTIONEN)}.")
        optionen = []
        for schluessel, option in START_OPTIONEN.items():
            if schluessel in eintrag:
                wert = eintrag[schluessel]
                if isinstance(wert, bool) or not isinstance(wert, (int, float)):
                    raise Bedienfehler(f"Start {nummer}: {schluessel} muss eine Zahl sein.")
                optionen += [option, repr(wert)]
        starts.append(Start(nummer, str(eintrag.get("name", f"Start {nummer}")),
                            eintrag.get("szenario", 0), optionen))
    return str(dokument.get("bezeichnung", pfad.name)), starts


def personen_finden(abgaben: Path, nur: list[str]) -> list[Path]:
    """Unterordner der Abgaben in fester Reihenfolge, ohne versteckte Ordner."""
    if not abgaben.is_dir():
        raise Bedienfehler(f"Abgabeordner {abgaben} nicht gefunden.")
    ordner = [p for p in abgaben.iterdir()
              if p.is_dir() and not p.name.startswith((".", "__"))]
    ordner.sort(key=lambda p: (p.name.casefold(), p.name))
    if nur:
        fehlend = sorted(set(nur) - {p.name for p in ordner})
        if fehlend:
            raise Bedienfehler(f"Kein Unterordner für: {', '.join(fehlend)}")
        ordner = [p for p in ordner if p.name in nur]
    if not ordner:
        raise Bedienfehler(f"{abgaben} enthält keinen Unterordner je Person.")
    for p in ordner:
        try:
            p.name.encode("utf-8")
        except UnicodeEncodeError:
            raise Bedienfehler(f"Ordnername {ascii(p.name)} ist kein gültiges UTF-8, etwa nach dem "
                               "Entpacken einer ZIP-Datei; bitte umbenennen.") from None
    return ordner


def abgabe_suchen(ordner: Path) -> tuple[Path, list[str], list[str]]:
    """Ordner mit den vier Dateien, Mängel (verhindern den Flug), Hinweise.

    Die Dateien liegen direkt im Ordner der Person oder in starter/.
    """
    orte = [ordner] + sorted(p for p in ordner.iterdir()
                             if p.is_dir() and p.name.lower() == "starter")
    mit_steuerung = [ort for ort in orte if (ort / ABGABE_DATEIEN[0]).is_file()]
    ort = mit_steuerung[0] if mit_steuerung else orte[-1]
    hinweise = []
    if len(mit_steuerung) > 1:
        hinweise.append(f"{ABGABE_DATEIEN[0]} liegt mehrfach vor; verwendet wurde der Stand "
                        "direkt im Ordner der Person, nicht der in starter/")
    if not mit_steuerung:
        tiefer = [p for p in sorted(ordner.rglob(ABGABE_DATEIEN[0])) if p.is_file()]
        if tiefer:
            wo = str(tiefer[0].parent.relative_to(ordner)).encode("utf-8", "replace").decode("utf-8")
            hinweise.append(f"{ABGABE_DATEIEN[0]} liegt in {wo}; die vier Dateien bitte in den "
                            "Ordner der Person verschieben")
    maengel = []
    for name in ABGABE_DATEIEN:
        datei = ort / name
        if datei.is_symlink():
            maengel.append(f"{name} ist nur eine Verknüpfung")
        elif not datei.is_file():
            maengel.append(f"{name} fehlt")
        elif datei.stat().st_size > QUELLDATEI_GRENZE:
            maengel.append(f"{name} ist größer als 1 MB")
    for name in ENGINE_DATEIEN:
        eigene = ort / name
        if eigene.is_file() and not eigene.is_symlink() and not gleicher_text(
                eigene, ENGINE_ORDNER / name):
            hinweise.append(f"mitgelieferte {name} weicht vom Original ab (nicht verwendet)")
    return ort, maengel, hinweise


def gleicher_text(a: Path, b: Path) -> bool:
    """Vergleicht zwei Dateien ohne Rücksicht auf die Art der Zeilenenden."""
    if a.stat().st_size > QUELLDATEI_GRENZE:
        return False
    return a.read_bytes().replace(b"\r\n", b"\n") == b.read_bytes().replace(b"\r\n", b"\n")


# --- PROZESSE --------------------------------------------------------------

def umgebung() -> dict[str, str]:
    """Nur die nötigen Umgebungsvariablen; englische Meldungen des Compilers."""
    noetig = ("PATH", "SYSTEMROOT", "TEMP", "TMP", "TMPDIR")
    return {**{k: os.environ[k] for k in noetig if k in os.environ}, "LC_ALL": "C"}


def starte_begrenzt(befehl: list[str], ordner: Path, zeitgrenze: float, ausgabegrenze: int) -> Lauf:
    """Startet befehl ohne Shell und ohne Eingabe und beendet ihn an der Grenze."""
    prozess = subprocess.Popen(
        befehl, cwd=ordner, env=umgebung(), stdin=subprocess.DEVNULL,
        stdout=subprocess.PIPE, stderr=subprocess.PIPE,
        start_new_session=not WINDOWS,   # eigene Prozessgruppe zum Beenden
    )
    puffer = [bytearray(), bytearray()]
    zu_viel = threading.Event()

    def beenden() -> None:
        try:
            if WINDOWS:
                prozess.kill()
            else:
                os.killpg(prozess.pid, signal.SIGKILL)
        except (ProcessLookupError, PermissionError):
            pass                         # schon beendet

    def lesen(strom, ziel: bytearray) -> None:
        while block := strom.read1(65536):
            platz = ausgabegrenze - len(ziel)
            ziel += block[:platz]
            if len(block) > platz and not zu_viel.is_set():
                zu_viel.set()            # danach nur noch leer lesen
                beenden()

    leser = [threading.Thread(target=lesen, args=paar, daemon=True)
             for paar in zip((prozess.stdout, prozess.stderr), puffer)]
    for faden in leser:
        faden.start()
    zeit_abgelaufen = False
    try:
        prozess.wait(timeout=zeitgrenze)
    except subprocess.TimeoutExpired:
        zeit_abgelaufen = not zu_viel.is_set()
        beenden()
        prozess.wait()
    except KeyboardInterrupt:            # Abbruch während der Vorbereitung
        beenden()
        raise
    for faden in leser:
        faden.join(timeout=2.0)
    if any(faden.is_alive() for faden in leser):
        beenden()                        # ein Kindprozess hält die Ausgabe offen
        for faden in leser:
            faden.join(timeout=2.0)
    return Lauf(prozess.returncode, bytes(puffer[0]), bytes(puffer[1]),
                zeit_abgelaufen, zu_viel.is_set())


def beschreibe_abbruch(rueckgabe: int) -> str:
    """Rückgabewert eines abgebrochenen Programms in Worten."""
    if rueckgabe < 0:
        deutung = {"SIGSEGV": "ungültiger Speicherzugriff", "SIGBUS": "ungültiger Speicherzugriff",
                   "SIGFPE": "etwa ganzzahlige Division durch 0",
                   "SIGABRT": "abort(), etwa beschädigter Speicher",
                   "SIGXFSZ": "zu große Datei geschrieben"}
        try:
            name = signal.Signals(-rueckgabe).name
        except ValueError:
            name = f"Signal {-rueckgabe}"
        return f"beendet durch {name}" + (f" ({deutung[name]})" if name in deutung else "")
    deutung = {0xC0000005: "ungültiger Speicherzugriff", 0xC0000094: "ganzzahlige Division durch 0",
               0xC00000FD: "Stapelüberlauf"}
    if rueckgabe in deutung:
        return f"Ausnahme 0x{rueckgabe:08X} ({deutung[rueckgabe]})"
    return f"beendet mit Rückgabewert {rueckgabe}"


# --- ÜBERSETZEN UND FLIEGEN ------------------------------------------------

class Testlauf:
    """Gemeinsame Einstellungen und die einmal übersetzte Engine."""

    def __init__(self, compiler: str, arbeit: Path, ausgabe: Path, starts: list[Start],
                 zeitgrenze: float, ausgabegrenze: int):
        self.compiler = compiler
        self.arbeit = arbeit
        self.ausgabe = ausgabe
        self.starts = starts
        self.zeitgrenze = zeitgrenze
        self.ausgabegrenze = ausgabegrenze
        self.marke = f"TESTLAUF-ENDE {secrets.token_hex(16)}"
        self.engine = arbeit / "engine"
        self.abbruch = threading.Event()  # gesetzt nach Strg+C: kein weiterer Flug

    def uebersetze(self, ordner: Path, *argumente: str) -> tuple[list[str], Lauf]:
        befehl = [Path(self.compiler).name, *KURSOPTIONEN, *argumente]
        return befehl, starte_begrenzt([self.compiler, *befehl[1:]], ordner,
                                       UEBERSETZUNG_ZEITGRENZE, UEBERSETZUNG_AUSGABEGRENZE)

    def vorbereiten(self) -> None:
        """Übersetzt Engine und Kontrollteil und prüft alle Startzustände."""
        self.engine.mkdir()
        for name in ENGINE_DATEIEN:
            shutil.copyfile(ENGINE_ORDNER / name, self.engine / name)
        # 2 s mehr als die Zeitgrenze: wirkt nur, wenn das Werkzeug selbst beendet wurde
        rechenzeit = str(math.ceil(self.zeitgrenze) + 2)
        (self.engine / "kontrolle.c").write_text(
            KONTROLLE_C.replace("@MARKE@", self.marke).replace("@RECHENZEIT@", rechenzeit),
            encoding="ascii")
        for argumente in (["-Dmain=mars_lander_main", "-c", ENGINE_DATEIEN[0]], ["-c", "kontrolle.c"]):
            _, lauf = self.uebersetze(self.engine, *argumente)
            if lauf.rueckgabe != 0:
                raise Bedienfehler("Engine nicht übersetzbar, bitte den Compiler prüfen:\n"
                                   + lauf.stderr.decode("utf-8", "replace"))
        probe = self.arbeit / "probelauf"
        probe.mkdir()
        (probe / "student_control.c").write_text(FREIER_FALL_C, encoding="ascii")
        (probe / "lander_physik.c").write_text("typedef int leer;\n", encoding="ascii")
        _, lauf = self.baue_lander(probe)
        if lauf.rueckgabe != 0:
            raise Bedienfehler("Probelauf nicht übersetzbar:\n" + lauf.stderr.decode("utf-8", "replace"))
        for start in self.starts:
            lauf = self.fliege(probe, start)
            if lauf.rueckgabe != 0:
                meldung = lauf.stderr.decode("utf-8", "replace").strip().splitlines()
                raise Bedienfehler(f"Start {start.nummer} ({start.name}) ist nicht möglich: "
                                   + (meldung[0] if meldung else beschreibe_abbruch(lauf.rueckgabe)))
            werte = json.loads(ergebniszeile(lauf.stdout, self.marke)[0])
            # Ohne Schub bleibt der Treibstoff gleich, und vs sinkt um g * t.
            start.treibstoff = werte["treibstoff"]
            start.vs = werte["vs"] + SCHWERKRAFT_MARS * werte["zeit"]

    def baue_lander(self, ordner: Path) -> tuple[list[str], Lauf]:
        """Übersetzt die Steuerung in ordner und bindet sie mit der Engine."""
        for name in ("mars_lander.h", "mars_lander_engine.o", "kontrolle.o"):
            shutil.copyfile(self.engine / name, ordner / name)
        return self.uebersetze(ordner, "mars_lander_engine.o", "kontrolle.o", "student_control.c",
                               "lander_physik.c", "-o", PROGRAMM, "-lm")

    def fliege(self, ordner: Path, start: Start) -> Lauf:
        """Ein Flug in einem eigenen, leeren Arbeitsordner."""
        flugordner = ordner / f"flug_{start.nummer:02d}"
        flugordner.mkdir()
        return starte_begrenzt(
            [str(ordner / PROGRAMM), "--ohne-animation", "--ergebnis-json", *start.optionen],
            flugordner, self.zeitgrenze, self.ausgabegrenze)

    def pruefe_person(self, quelle: Path) -> Person:
        """Übersetzt eine Abgabe und fliegt alle Starts; Fehler werden Ergebnisse."""
        try:
            ziel = self.ausgabe / "personen" / quelle.name
            ziel.mkdir(parents=True)
            ordner = Path(tempfile.mkdtemp(prefix="person_", dir=self.arbeit))
            try:
                return self._pruefe_person(quelle, ziel, ordner)
            finally:
                shutil.rmtree(ordner, ignore_errors=True)
        except OSError as fehler:        # etwa voller Datenträger, Virenschutz
            return self._ohne_flug(quelle.name, "nicht_geprueft", [f"Störung: {fehler}"])

    def _ohne_flug(self, kennung: str, ergebnis: str, hinweise: list[str]) -> Person:
        return Person(kennung, [Flug(start, ergebnis) for start in self.starts], hinweise=hinweise)

    def _pruefe_person(self, quelle: Path, ziel: Path, ordner: Path) -> Person:
        ort, maengel, hinweise = abgabe_suchen(quelle)
        protokoll = ziel / "compiler.txt"
        if maengel:
            person = self._ohne_flug(quelle.name, "datei_fehlt", maengel + hinweise)
            protokoll.write_text("Nicht übersetzt:\n" + "\n".join(maengel) + "\n", encoding="utf-8")
            person.compilerdatei = relativ(protokoll, self.ausgabe)
            return person
        for name in ABGABE_DATEIEN:
            shutil.copyfile(ort / name, ordner / name)
        befehl, lauf = self.baue_lander(ordner)
        meldungen = (lauf.stdout + lauf.stderr).decode("utf-8", "replace")
        if lauf.zeit_abgelaufen:
            meldungen += "\nAbgebrochen: Zeitgrenze der Übersetzung überschritten.\n"
        if lauf.zu_viel_ausgabe:
            meldungen += "\nAbgebrochen: zu viele Meldungen.\n"
        protokoll.write_text(f"{' '.join(befehl)}\n\n{meldungen or 'Keine Meldungen.'}\n"
                             f"Rückgabewert des Compilers: {lauf.rueckgabe}\n", encoding="utf-8")
        if lauf.rueckgabe == 0 and (ordner / PROGRAMM).is_file():
            person = Person(quelle.name, [self._pruefe_flug(ordner, ziel, s) for s in self.starts],
                            hinweise=hinweise)
        else:
            person = self._ohne_flug(quelle.name, "uebersetzungsfehler", hinweise)
        person.warnungen = len(re.findall(r": warning: ", meldungen))
        person.compilerdatei = relativ(protokoll, self.ausgabe)
        return person

    def _pruefe_flug(self, ordner: Path, ziel: Path, start: Start) -> Flug:
        if self.abbruch.is_set():
            raise concurrent.futures.CancelledError
        lauf = self.fliege(ordner, start)
        flug = werte_aus(lauf, start, self.marke)
        telemetrie = ziel / f"start_{start.nummer:02d}_telemetrie.txt"
        blackbox = ziel / f"start_{start.nummer:02d}_blackbox.csv"
        telemetrie.write_bytes(re.sub(re.escape(self.marke.encode()) + rb"\r?\n", b"", lauf.stdout))
        blackbox.write_bytes(lauf.stderr)
        flug.telemetrie = relativ(telemetrie, self.ausgabe)
        if lauf.stderr:                  # leer etwa nach einem Programmabbruch
            flug.blackbox = relativ(blackbox, self.ausgabe)
        return flug


def relativ(pfad: Path, basis: Path) -> str:
    return pfad.relative_to(basis).as_posix()


# --- AUSWERTEN -------------------------------------------------------------

def ergebniszeile(stdout: bytes, marke: str) -> tuple[bytes | None, list[bytes]]:
    """Zeile unmittelbar vor der Marke und alle übrigen Zeilen.

    Die Zeile ist None, wenn die Marke fehlt: Dann ist das Programm zu Ende
    gegangen, ohne dass die Engine zurückgekehrt ist, etwa durch exit() in
    der Steuerung. Was davor ausgegeben wurde, stammt nicht von der Engine.
    """
    zeilen = [zeile.rstrip(b"\r") for zeile in stdout.split(b"\n")]
    if zeilen.count(marke.encode()) != 1 or zeilen[0] == marke.encode():
        return None, zeilen
    stelle = zeilen.index(marke.encode())
    return zeilen[stelle - 1], zeilen[:stelle - 1] + zeilen[stelle + 1:]


def pruefe_werte(zeile: bytes, start: Start) -> tuple[dict, str]:
    """Liest die Ergebniszeile; der Text nennt den Grund, wenn sie ungültig ist."""
    try:
        werte = json.loads(zeile)
    except ValueError:
        return {}, "Die Ergebniszeile ist kein gültiges JSON"
    if not isinstance(werte, dict) or set(werte) != ERGEBNIS_FELDER:
        return {}, "Die Ergebniszeile hat andere Felder als die der Engine"
    zahlen = [werte[name] for name in ERGEBNIS_FELDER - {"ergebnis"}]
    if any(isinstance(zahl, bool) or not isinstance(zahl, (int, float)) for zahl in zahlen):
        return {}, "Die Ergebniszeile enthält ungültige Werte"
    if ENGINE_CODES.get(werte["ergebnis"]) != werte["code"] or werte["szenario"] != start.szenario:
        return {}, "Ergebnis, Code und Szenario der Ergebniszeile passen nicht zusammen"
    # Impulsbilanz: Stufe p ändert vs in 1 s höchstens um p m/s und verbraucht
    # dabei p Liter. Der Verbrauch in l ist deshalb mindestens so groß wie die
    # Änderung von vs gegenüber dem freien Fall; 0,5 l Spielraum für Rundung.
    verbrauch = start.treibstoff - werte["treibstoff"]
    mindestens = werte["vs"] - start.vs + SCHWERKRAFT_MARS * werte["zeit"]
    if werte["treibstoff"] < 0 or verbrauch < max(mindestens - 0.5, 0):
        return {}, "Der Resttreibstoff ist physikalisch nicht möglich"
    return werte, ""


def werte_aus(lauf: Lauf, start: Start, marke: str) -> Flug:
    """Ordnet einem Lauf genau ein Ergebnis zu."""
    zeile, uebrige = ergebniszeile(lauf.stdout, marke)
    hinweise = []
    if any(b'"ergebnis"' in andere for andere in uebrige):
        hinweise.append("Steuerung gibt selbst eine Ergebniszeile aus (nicht gewertet)")
    if any(andere.startswith(b"Platzhalter:") for andere in uebrige):
        hinweise.append("Platzhalter aus dem Startcode statt der eigenen Datei")
    if lauf.zu_viel_ausgabe:
        return Flug(start, "ausgabe_zu_gross", hinweise=hinweise)
    if lauf.zeit_abgelaufen:
        return Flug(start, "zeitueberschreitung", hinweise=hinweise)
    if lauf.rueckgabe != 0:
        return Flug(start, "programmabbruch", hinweise=[beschreibe_abbruch(lauf.rueckgabe), *hinweise])
    if zeile is None:
        grund = "Programm endet vor der Ergebniszeile der Engine, etwa durch exit() in der Steuerung"
        return Flug(start, "kein_ergebnis", hinweise=[grund, *hinweise])
    werte, grund = pruefe_werte(zeile, start)
    if grund:
        return Flug(start, "kein_ergebnis", hinweise=[grund, *hinweise])
    return Flug(start, werte["ergebnis"], werte, hinweise)


def rangliste(personen: list[Person]) -> list[tuple[int, Person]]:
    """Personen mit mindestens einer Landung nach Summe; Gleichstand teilt den Rang."""
    gelandet = sorted((p for p in personen if p.landungen), key=lambda p: -p.summe)
    return [(1 + sum(q.summe > p.summe for q in gelandet), p) for p in gelandet]


# --- AUSGABE ---------------------------------------------------------------

def zahl(wert) -> str:
    """Zahl mit Dezimalkomma; leer, wenn es keinen Wert gibt."""
    return "" if wert is None else str(wert).replace(".", ",")


def zelle(text: str) -> str:
    """Verhindert, dass eine Tabellenkalkulation einen Text als Formel ausführt."""
    return "'" + text if text.startswith(("=", "+", "-", "@", "\t", "\r")) else text


def csv_schreiben(pfad: Path, personen: list[Person]) -> None:
    """Eine Zeile je Person und Start; Semikolon, Dezimalkomma, UTF-8 mit BOM."""
    with pfad.open("w", encoding="utf-8-sig", newline="") as datei:
        tabelle = csv.writer(datei, delimiter=";")
        tabelle.writerow(["Kennung", "Start", "Bezeichnung", "Optionen", "Ergebnis",
                          "Resttreibstoff in l", "Highscore in l", "Flugzeit in s", "x in m", "y in m",
                          "hs in m/s", "vs in m/s", "Compilerwarnungen", "Hinweise",
                          "Telemetrie", "Blackbox"])
        for person in personen:
            for flug in person.fluege:
                tabelle.writerow([
                    zelle(person.kennung), flug.start.nummer, zelle(flug.start.name),
                    flug.start.angaben, flug.ergebnis,
                    zahl(flug.werte.get("treibstoff")), flug.highscore,
                    *(zahl(flug.werte.get(name)) for name in ("zeit", "x", "y", "hs", "vs")),
                    person.warnungen, "; ".join(person.hinweise + flug.hinweise),
                    flug.telemetrie, flug.blackbox])


STIL = """
body { font: 15px/1.4 Inter, system-ui, sans-serif; color: #1D1D1F; margin: 2rem; }
h1 { font-size: 1.5rem; } h2 { font-size: 1.15rem; margin-top: 2rem; }
table { border-collapse: collapse; } p { max-width: 60rem; }
th, td { border: 1px solid #656D76; padding: .25rem .45rem; text-align: left; vertical-align: top; }
th { background: #F5F5F7; } td.zahl { text-align: right; font-variant-numeric: tabular-nums; }
.gut { background: #E3F3E6; } .flug { background: #FBE7E9; } .technik { background: #FFF3D0; }
.klein { color: #56606A; font-size: .85em; } a { color: inherit; } td a { white-space: nowrap; }
@page { size: A4 landscape; margin: 10mm; }
@media print {
  body { margin: 0; font-size: 8pt; } th, td { padding: 1mm; } a { text-decoration: none; }
  tr { break-inside: avoid; } thead { display: table-header-group; }
  * { print-color-adjust: exact; -webkit-print-color-adjust: exact; }
}
"""


def html_tabelle(kopf: list[str], zeilen: list[list[str]]) -> str:
    """Tabelle aus fertigen Zellen; eine Zelle ohne <td wird umschlossen."""
    def reihe(zellen):
        return "<tr>" + "".join(z if z.startswith("<t") else f"<td>{z}</td>" for z in zellen) + "</tr>"
    kopfzeile = reihe(f'<th scope="col">{k}</th>' for k in kopf)
    return (f"<table>\n<thead>{kopfzeile}</thead>\n<tbody>\n"
            + "\n".join(reihe(z) for z in zeilen) + "\n</tbody>\n</table>")


def html_seite(titel: str, teile: list[str]) -> str:
    return (f'<!DOCTYPE html>\n<html lang="de">\n<head>\n<meta charset="utf-8">\n'
            f'<meta name="viewport" content="width=device-width, initial-scale=1">\n'
            f"<title>{titel}</title>\n<style>{STIL}</style>\n</head>\n<body>\n"
            f"<h1>{titel}</h1>\n" + "\n".join(teile) + "\n</body>\n</html>\n")


def verweis(ziel: str, text: str) -> str:
    return f'<a href="{quote(ziel)}">{text}</a>' if ziel else text


def html_highscore(personen: list[Person], starts: list[Start]) -> str:
    """Highscore mit Landungen und Resttreibstoff je Start; nur für uebersicht.html."""
    beste = {s.nummer: max((p.fluege[i].highscore for p in personen
                            if p.fluege[i].ergebnis == "gelandet"), default=None)
             for i, s in enumerate(starts)}
    zeilen = []
    for rang, person in rangliste(personen):
        zellen = [f'<td class="zahl">{rang}</td>', f'<th scope="row">{html.escape(person.kennung)}</th>',
                  f'<td class="zahl"><strong>{person.summe}</strong></td>',
                  f'<td class="zahl">{person.landungen} von {len(starts)}</td>']
        for flug in person.fluege:
            wert = "–"
            if flug.ergebnis == "gelandet":
                wert = str(flug.highscore)
                if flug.highscore == beste[flug.start.nummer]:
                    wert = f"<strong>★ {wert}</strong>"
            zellen.append(f'<td class="zahl">{wert}</td>')
        zeilen.append(zellen)
    kopf = ["Rang", "Kennung", "Summe in l", "Landungen"] + [f"Start {s.nummer}" for s in starts]
    erklaerung = ("<p>Resttreibstoff in Litern je gelandetem Start. Die Summe zählt alle Starts; ein Start "
                  "ohne Landung (–) trägt 0 l bei. ★ kennzeichnet den höchsten Resttreibstoff eines "
                  "Starts. Bei gleicher Summe ist der Rang gleich. Aufgeführt ist, wer mindestens "
                  "einmal gelandet ist. Der Highscore ist keine Bewertung.</p>")
    return erklaerung + (html_tabelle(kopf, zeilen) if zeilen else "<p>Keine Landung.</p>")


def html_bestenliste(personen: list[Person]) -> str:
    """Zeigbare Seite: nur die ersten Plätze, ohne Landungen und Werte je Start."""
    zeilen = [[f'<td class="zahl">{rang}</td>', f'<th scope="row">{html.escape(person.kennung)}</th>',
               f'<td class="zahl">{person.summe}</td>']
              for rang, person in rangliste(personen) if rang <= BESTENLISTE_PLAETZE]
    erklaerung = (f"<p>Die ersten {BESTENLISTE_PLAETZE} Plätze nach der Summe des Resttreibstoffs aller "
                  "gelandeten Starts. Bei gleicher Summe ist der Rang gleich. Der Highscore ist keine "
                  "Bewertung.</p>")
    return erklaerung + (html_tabelle(["Rang", "Kennung", "Summe in l"], zeilen) if zeilen
                         else "<p>Keine Landung.</p>")


def html_uebersicht(personen: list[Person], starts: list[Start], angaben: list[tuple[str, str]]) -> str:
    matrix, einzelheiten = [], []
    for person in personen:
        name = html.escape(person.kennung)
        zellen = [f'<th scope="row">{name}</th>']
        for flug in person.fluege:
            zeichen, kurz, _, klasse = ERGEBNISSE[flug.ergebnis]
            text = verweis(flug.telemetrie, f"{zeichen} {kurz}")
            zusatz = f"<br>{flug.zusatz}" if flug.zusatz else ""
            zellen.append(f'<td class="{klasse}">{text}{zusatz}</td>')
        matrix.append(zellen)
        hinweise = [html.escape(h) for h in person.hinweise]
        for text in dict.fromkeys(h for flug in person.fluege for h in flug.hinweise):
            nummern = [str(f.start.nummer) for f in person.fluege if text in f.hinweise]
            wo = "Alle Starts" if len(nummern) == len(starts) else f"Start {', '.join(nummern)}"
            hinweise.append(f"{wo}: {html.escape(text)}")
        blackbox = " ".join(verweis(f.blackbox, str(f.start.nummer)) for f in person.fluege if f.blackbox)
        einzelheiten.append([f'<th scope="row">{name}</th>', f'<td class="zahl">{person.warnungen}</td>',
                             verweis(person.compilerdatei, "compiler.txt") if person.compilerdatei else "–",
                             blackbox or "–", "<br>".join(hinweise) or "–"])
    legende = [[f'<td class="{klasse}">{zeichen} {kurz}</td>', bedeutung]
               for zeichen, kurz, bedeutung, klasse in ERGEBNISSE.values()]
    startliste = [[f'<td class="zahl">{s.nummer}</td>', html.escape(s.name),
                   html.escape(" ".join(s.optionen) or "keine (Szenario 0)"),
                   f'<td class="zahl">{s.treibstoff}</td>'] for s in starts]
    return html_seite("Testlauf im Testat: Übersicht", [
        "<p><strong>Nur für Lehrende.</strong> Diese Seite nennt die Startzustände und alle Fehlversuche. "
        "Sie beschreibt Ergebnisse und bewertet sie nicht. Zum Zeigen im Kurs ist "
        '<a href="highscore.html">highscore.html</a> vorgesehen.</p>',
        "<h2>Ergebnis je Person und Start</h2>",
        html_tabelle(["Kennung"] + [f'Start {s.nummer}<br><span class="klein">{html.escape(s.name)}</span>'
                                    for s in starts], matrix),
        '<p class="klein">Die zweite Zeile einer Zelle nennt bei einer Landung den Resttreibstoff, bei '
        "einem Absturz den Grund "
        "(vs: Vertikal-, hs: Horizontalgeschwindigkeit). Der Verweis führt zur Telemetrie des Flugs.</p>",
        "<h2>Highscore</h2>", html_highscore(personen, starts),
        "<h2>Einzelheiten je Person</h2>",
        html_tabelle(["Kennung", "Warnungen", "Compiler", "Blackbox zu Start", "Hinweise"], einzelheiten),
        "<h2>Startzustände</h2>",
        html_tabelle(["Start", "Bezeichnung", "Optionen der Engine", "Treibstoff in l"], startliste),
        "<h2>Bedeutung der Ergebnisse</h2>", html_tabelle(["Ergebnis", "Bedeutung"], legende),
        "<h2>Angaben zum Lauf</h2>",
        html_tabelle(["Angabe", "Wert"], [[html.escape(a), html.escape(b)] for a, b in angaben]),
    ])


# --- HAUPTPROGRAMM ---------------------------------------------------------

def pfad_lesen(text: str) -> Path:
    """Pfad mit aufgelöstem ~, das die Windows-Terminals nicht selbst ersetzen."""
    return Path(os.path.expanduser(text))


def argumente_lesen(argv: list[str] | None) -> argparse.Namespace:
    leser = argparse.ArgumentParser(
        description="Fliegt alle abgegebenen Steuerungen mit den Startzuständen einer Liste. "
                    "Führt fremden Code aus; bitte zuerst tools/testat/README.md lesen.")
    leser.add_argument("abgaben", type=pfad_lesen, help="Ordner mit einem Unterordner je Person")
    leser.add_argument("startliste", type=pfad_lesen, help="JSON-Datei mit den Startzuständen")
    leser.add_argument("--ausgabe", type=pfad_lesen, metavar="ORDNER",
                       help="neuer Ergebnisordner (Standard: testat_ergebnis_<Zeitpunkt>)")
    leser.add_argument("--compiler", default="gcc", help="Compiler (Standard: gcc)")
    leser.add_argument("--nur", action="append", default=[], metavar="KENNUNG",
                       help="nur diese Person prüfen (mehrfach möglich)")
    leser.add_argument("--zeitgrenze", type=float, default=5.0, metavar="S",
                       help="Zeitgrenze je Flug in Sekunden (Standard: 5)")
    leser.add_argument("--ausgabegrenze", type=float, default=5.0, metavar="MB",
                       help="höchste Ausgabemenge je Flug und Kanal in MB (Standard: 5)")
    leser.add_argument("--prozesse", type=int, metavar="N",
                       default=min(4, max(1, (os.cpu_count() or 2) - 1)),
                       help="so viele Personen gleichzeitig (Standard: %(default)s)")
    argumente = leser.parse_args(argv)
    grenzen = (argumente.zeitgrenze, argumente.ausgabegrenze)
    if not all(0 < grenze < math.inf for grenze in grenzen) or argumente.prozesse < 1:
        leser.error("Zeitgrenze, Ausgabegrenze und Prozesse müssen positiv und endlich sein.")
    return argumente


def liegt_in(pfad: Path, ordner: Path) -> bool:
    return ordner.resolve() in [pfad.resolve(), *pfad.resolve().parents]


def warnen(startliste: Path, ausgabe: Path) -> None:
    """Hinweise zu Ablageort und Rechten; der Testlauf läuft trotzdem."""
    if liegt_in(startliste, REPOSITORY) and startliste.resolve() != BEISPIELLISTE:
        print("Achtung: Die Startliste liegt im öffentlichen Repository. Bitte außerhalb ablegen.",
              file=sys.stderr)
    if liegt_in(ausgabe, REPOSITORY):
        print("Achtung: Der Ergebnisordner liegt im öffentlichen Repository. Bitte nicht einchecken.",
              file=sys.stderr)
    if hasattr(os, "geteuid") and os.geteuid() == 0:
        print("Achtung: Der fremde Code läuft mit Administratorrechten (root). Nur in einem Container "
              "oder einer virtuellen Maschine ohne Netz vertretbar.", file=sys.stderr)


def ausfuehren(argumente: argparse.Namespace) -> Path:
    beginn = time.monotonic()
    zeitpunkt = datetime.datetime.now()
    compiler = shutil.which(argumente.compiler)
    if compiler is None:
        raise Bedienfehler(f"Compiler {argumente.compiler} nicht gefunden.")
    compiler = str(Path(compiler).absolute())
    bezeichnung, starts = startliste_lesen(argumente.startliste)
    quellen = personen_finden(argumente.abgaben, argumente.nur)
    ausgabe = argumente.ausgabe or Path(f"testat_ergebnis_{zeitpunkt:%Y-%m-%d_%H%M%S}")
    ausgabe = ausgabe.resolve()
    if ausgabe.exists():
        raise Bedienfehler(f"{ausgabe} existiert bereits; bitte einen neuen Ergebnisordner angeben.")
    if liegt_in(ausgabe, argumente.abgaben):
        raise Bedienfehler("Der Ergebnisordner darf nicht im Abgabeordner liegen (Option --ausgabe).")
    warnen(argumente.startliste, ausgabe)

    arbeit = Path(tempfile.mkdtemp(prefix="testlauf_")).resolve()
    try:
        testlauf = Testlauf(compiler, arbeit, ausgabe, starts, argumente.zeitgrenze,
                            int(argumente.ausgabegrenze * 10**6))
        testlauf.vorbereiten()
        version = starte_begrenzt([compiler, "--version"], arbeit, 10.0, 10**5).stdout
        version = version.decode("utf-8", "replace").splitlines()[0] if version else compiler
        ausgabe.mkdir(parents=True)
        gleichzeitig = min(argumente.prozesse, len(quellen))
        umfang = (f"{len(starts)} {'Start' if len(starts) == 1 else 'Starts'}, "
                  f"{len(quellen)} {'Person' if len(quellen) == 1 else 'Personen'}")
        if gleichzeitig > 1:
            umfang += f", davon {gleichzeitig} gleichzeitig"
        print(f"{version}\n{bezeichnung}: {umfang}", flush=True)
        personen = []
        with concurrent.futures.ThreadPoolExecutor(argumente.prozesse) as pool:
            try:
                auftraege = [pool.submit(testlauf.pruefe_person, quelle) for quelle in quellen]
                for auftrag in auftraege:    # in der Reihenfolge der Ordner, nicht der Fertigstellung
                    while not auftrag.done():
                        # in kurzen Schritten warten, sonst kann ein Abbruch verzögert wirken
                        concurrent.futures.wait([auftrag], timeout=0.2)
                    person = auftrag.result()
                    personen.append(person)
                    stand = f"{person.landungen} von {len(starts)} gelandet"
                    if not any(flug.telemetrie for flug in person.fluege):
                        stand = ERGEBNISSE[person.fluege[0].ergebnis][1]
                    print(f"{len(personen):3d}/{len(quellen)}  {person.kennung}: {stand}, "
                          f"Warnungen: {person.warnungen}", flush=True)
            except KeyboardInterrupt:
                testlauf.abbruch.set()
                pool.shutdown(wait=False, cancel_futures=True)
                raise
    finally:
        shutil.rmtree(arbeit, ignore_errors=True)

    dauer = time.monotonic() - beginn
    pruefsumme = hashlib.sha256((ENGINE_ORDNER / ENGINE_DATEIEN[0]).read_bytes()).hexdigest()
    angaben = [("Zeitpunkt", f"{zeitpunkt:%d.%m.%Y %H:%M}"), ("Startliste", bezeichnung),
               ("Compiler", f"{version}, Optionen {' '.join(KURSOPTIONEN)}"),
               ("Engine", f"code/engine/{ENGINE_DATEIEN[0]}, SHA-256 {pruefsumme[:16]}…"),
               ("Grenzen je Flug", f"{zahl(argumente.zeitgrenze)} s, {zahl(argumente.ausgabegrenze)} MB "
                                   "je Ausgabekanal"),
               ("Schwerkraft", f"Mars, {zahl(SCHWERKRAFT_MARS)} m/s²"),
               ("Dauer", f"{zahl(round(dauer, 1))} s, Personen gleichzeitig: {gleichzeitig}")]
    csv_schreiben(ausgabe / "uebersicht.csv", personen)
    (ausgabe / "uebersicht.html").write_text(html_uebersicht(personen, starts, angaben), encoding="utf-8")
    (ausgabe / "highscore.html").write_text(
        html_seite("Mars Lander: Highscore", [html_bestenliste(personen)]), encoding="utf-8")
    print(f"Fertig nach {zahl(round(dauer, 1))} s. Ergebnis: {ausgabe / 'uebersicht.html'}")
    return ausgabe


def abbrechen(nummer: int, rahmen) -> None:
    """Bricht wie Strg+C ab; weitere Signale stören das Aufräumen nicht."""
    for name in ABBRUCHSIGNALE:
        if hasattr(signal, name):
            signal.signal(getattr(signal, name), signal.SIG_IGN)
    raise KeyboardInterrupt


def main(argv: list[str] | None = None) -> int:
    for strom in (sys.stdout, sys.stderr):   # Umlaute auch in alten Konsolen
        if hasattr(strom, "reconfigure"):
            strom.reconfigure(errors="replace")
    bisher = {}
    for name in ABBRUCHSIGNALE:
        nummer = getattr(signal, name, None)
        # Ein schon ignoriertes Signal bleibt ignoriert, etwa SIGHUP unter nohup.
        if nummer is not None and signal.getsignal(nummer) in (signal.SIG_DFL,
                                                               signal.default_int_handler):
            bisher[nummer] = signal.signal(nummer, abbrechen)
    try:
        ausfuehren(argumente_lesen(argv))
    except (Bedienfehler, OSError) as fehler:
        print(f"Fehler: {fehler}", file=sys.stderr)
        return 2
    except KeyboardInterrupt:
        print("Abgebrochen; ein schon angelegter Ergebnisordner ist unvollständig.", file=sys.stderr)
        return 130
    finally:
        for nummer, behandlung in bisher.items():
            signal.signal(nummer, behandlung)
    return 0


if __name__ == "__main__":
    sys.exit(main())
