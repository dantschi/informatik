"""Testlauf-Werkzeug des Testats: Ergebnisarten, Eingaben, Ausgaben, Abbruch.

Kleine Steuerungen liefern jede Ergebnisart aus tools/testat/README.md. Sie
fliegen nur öffentliche Szenarien. Was übersetzt oder fliegt, wird
übersprungen, wenn kein gcc vorhanden ist.
"""

import concurrent.futures
import contextlib
import csv
import importlib.util
import io
import json
import os
from pathlib import Path
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import unittest
from unittest.mock import patch
from urllib.parse import unquote


ROOT = Path(__file__).resolve().parents[1]
WERKZEUG = ROOT / "tools" / "testat"
SPEC = importlib.util.spec_from_file_location("testlauf", WERKZEUG / "testlauf.py")
testlauf = importlib.util.module_from_spec(SPEC)
sys.modules["testlauf"] = testlauf       # dataclass sucht das Modul dort
SPEC.loader.exec_module(testlauf)

STEUERUNG = """#include <stdio.h>
#include <stdlib.h>
#include "mars_lander.h"
#include "steuerung.h"
void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
}
void student_control_logic(double x, double y, double hs, double vs, int fuel,
                           int *out_power, int *out_angle) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
    *out_angle = 0;
    REGLER
}
void student_finish(int ergebnis) {
    (void)ergebnis;
    ENDE
}
"""
FALLSCHIRM = "*out_power = vs < -20.0 ? 5 : 0;"
FREIER_FALL = "*out_power = 0;"
FALSCHE_ZEILE = (r'printf("{\"ergebnis\": \"gelandet\", \"code\": 0, \"szenario\": 0, \"zeit\": 60.0, '
                 r'\"x\": 3000.0, \"y\": 100.0, \"hs\": 0.0, \"vs\": -10.0, \"treibstoff\": 1400}\n");')

# Kennung -> (Regler, Anweisung am Flugende, Ergebnis in Szenario 0 und 1)
STEUERUNGEN = {
    "landung": (FALLSCHIRM, r'fprintf(stderr, "t,x\n");', ("gelandet", "treibstoff_leer")),
    "absturz": ("int unbenutzt; " + FREIER_FALL, "", ("absturz", "absturz")),
    "weltrand": ("*out_power = 5;", "", ("signal_verloren", "signal_verloren")),
    "semikolon": ("*out_power = 0", "", ("uebersetzungsfehler", "uebersetzungsfehler")),
    "endlos": ("while (1) { }", "", ("zeitueberschreitung", "zeitueberschreitung")),
    "ausgabe": (r'while (1) { printf("%f\n", y); }', "", ("ausgabe_zu_gross", "ausgabe_zu_gross")),
    "nullzeiger": ("int *leer = NULL; *leer = 1;", "", ("programmabbruch", "programmabbruch")),
    "exit": (FREIER_FALL + " if (y < 2000.0) exit(0);", "", ("kein_ergebnis", "kein_ergebnis")),
    "falsch_exit": (FREIER_FALL, FALSCHE_ZEILE + " exit(0);", ("kein_ergebnis", "kein_ergebnis")),
    "falsch": (FREIER_FALL, FALSCHE_ZEILE, ("absturz", "absturz")),
}


def abgabe_schreiben(ordner, regler, ende=""):
    """Legt die vier Dateien einer Abgabe in ordner an."""
    ordner.mkdir(parents=True)
    text = STEUERUNG.replace("REGLER", regler).replace("ENDE", ende)
    (ordner / "student_control.c").write_text(text, encoding="utf-8")
    (ordner / "steuerung.h").write_text("#define ZIEL 1\n", encoding="utf-8")
    (ordner / "lander_physik.h").write_text("int hilfe(void);\n", encoding="utf-8")
    (ordner / "lander_physik.c").write_text(
        '#include "lander_physik.h"\nint hilfe(void) { return 0; }\n', encoding="utf-8")


def startliste_schreiben(pfad, *starts, bezeichnung="Test"):
    pfad.write_text(json.dumps({"bezeichnung": bezeichnung, "starts": list(starts)}), encoding="utf-8")
    return pfad


def aufrufen(*argumente):
    """Ruft das Werkzeug im selben Prozess auf: Rückgabewert, Ausgabe, Fehlerausgabe."""
    ausgabe, fehler = io.StringIO(), io.StringIO()
    with contextlib.redirect_stdout(ausgabe), contextlib.redirect_stderr(fehler):
        rueckgabe = testlauf.main([str(argument) for argument in argumente])
    return rueckgabe, ausgabe.getvalue(), fehler.getvalue()


def csv_lesen(pfad):
    with pfad.open(encoding="utf-8-sig", newline="") as datei:
        return list(csv.DictReader(datei, delimiter=";"))


def person(kennung, *resttreibstoff, name="Start"):
    """Person ohne Flug; eine Zahl ist eine Landung mit diesem Rest, None ein Absturz."""
    fluege = []
    for nummer, rest in enumerate(resttreibstoff, start=1):
        start = testlauf.Start(nummer, name, 0, ["--szenario", "0"])
        werte = {"treibstoff": rest or 0, "zeit": 60.0, "x": 0.0, "y": 0.0, "hs": 0.0, "vs": -50.0}
        fluege.append(testlauf.Flug(start, "absturz" if rest is None else "gelandet", werte))
    return testlauf.Person(kennung, fluege)


class TemporaererOrdner(unittest.TestCase):
    def setUp(self):
        temporaer = tempfile.TemporaryDirectory(prefix="testat-")
        self.addCleanup(temporaer.cleanup)
        self.ordner = Path(temporaer.name)


# --- OHNE COMPILER -----------------------------------------------------------

class EingabeTests(TemporaererOrdner):
    def test_start_list_errors_are_named(self):
        faelle = {
            "kein JSON": ("{", "nicht lesbar"),
            "Liste statt Objekt": ("[]", '"starts"'),
            "ohne Starts": ('{"starts": []}', '"starts"'),
            "Start ohne Objekt": ('{"starts": [3]}', "Start 1: Erwartet"),
            "unbekannte Angabe": ('{"starts": [{}, {"start_z": 1}]}', "Start 2: unbekannte Angabe start_z"),
            "Text statt Zahl": ('{"starts": [{"wind": "3"}]}', "wind muss eine Zahl sein"),
            "Wahrheitswert": ('{"starts": [{"szenario": true}]}', "szenario muss eine Zahl sein"),
            "Schwerkraft": ('{"starts": [{"schwerkraft": 1.62}]}', "Marsschwerkraft"),
        }
        for fall, (text, meldung) in faelle.items():
            with self.subTest(fall=fall):
                liste = self.ordner / "liste.json"
                liste.write_text(text, encoding="utf-8")
                with self.assertRaisesRegex(testlauf.Bedienfehler, meldung):
                    testlauf.startliste_lesen(liste)
        with self.assertRaisesRegex(testlauf.Bedienfehler, "nicht lesbar"):
            testlauf.startliste_lesen(self.ordner / "fehlt.json")

    def test_start_list_becomes_engine_options(self):
        liste = startliste_schreiben(self.ordner / "liste.json", {"name": "A", "szenario": 2, "start_hs": -30.5},
                                     {}, bezeichnung="Probe")
        bezeichnung, starts = testlauf.startliste_lesen(liste)
        self.assertEqual(bezeichnung, "Probe")
        self.assertEqual(starts[0].optionen, ["--szenario", "2", "--start-hs", "-30.5"])
        self.assertEqual((starts[1].name, starts[1].szenario, starts[1].optionen), ("Start 2", 0, []))

    def test_example_list_contains_only_public_scenarios(self):
        dokument = json.loads(testlauf.BEISPIELLISTE.read_text(encoding="utf-8"))
        self.assertEqual([set(start) for start in dokument["starts"]], [{"name", "szenario"}] * 6)
        self.assertEqual([start["szenario"] for start in dokument["starts"]], [0, 1, 2, 3, 4, 5])
        self.assertIn("nicht die Startzustände des Testats", dokument["bezeichnung"])

    def test_persons_are_sorted_and_selected(self):
        for name in ("b", "A", ".git", "__MACOSX"):
            (self.ordner / name).mkdir()
        self.assertEqual([p.name for p in testlauf.personen_finden(self.ordner, [])], ["A", "b"])
        self.assertEqual([p.name for p in testlauf.personen_finden(self.ordner, ["b"])], ["b"])
        with self.assertRaisesRegex(testlauf.Bedienfehler, "Kein Unterordner für: C"):
            testlauf.personen_finden(self.ordner, ["b", "C"])

    @unittest.skipUnless(sys.platform == "linux", "nur Linux erlaubt solche Ordnernamen")
    def test_folder_name_must_be_utf8(self):
        os.mkdir(os.fsencode(self.ordner) + b"/M\x81ller")
        (self.ordner / "Müller").mkdir()
        with self.assertRaisesRegex(testlauf.Bedienfehler, "UTF-8"):
            testlauf.personen_finden(self.ordner, [])
        # Der falsche Ordner sperrt den Lauf für andere Personen nicht.
        self.assertEqual(len(testlauf.personen_finden(self.ordner, ["Müller"])), 1)

    def test_tilde_is_replaced_by_home(self):
        heim = str(self.ordner)
        with patch.dict(os.environ, {"HOME": heim, "USERPROFILE": heim}):
            argumente = testlauf.argumente_lesen(["~/abgaben", "~/liste.json", "--ausgabe", "~/erg"])
        self.assertEqual((argumente.abgaben, argumente.startliste, argumente.ausgabe),
                         (self.ordner / "abgaben", self.ordner / "liste.json", self.ordner / "erg"))

    def test_limits_must_be_positive_and_finite(self):
        for option, wert in (("--zeitgrenze", "0"), ("--zeitgrenze", "inf"), ("--zeitgrenze", "nan"),
                             ("--ausgabegrenze", "-1"), ("--ausgabegrenze", "inf"), ("--prozesse", "0")):
            with self.subTest(option=option, wert=wert), contextlib.redirect_stderr(io.StringIO()) as fehler:
                with self.assertRaises(SystemExit) as ende:
                    testlauf.argumente_lesen(["a", "b", option, wert])
                self.assertEqual(ende.exception.code, 2)
                self.assertIn("müssen positiv", fehler.getvalue())


class AbgabeTests(TemporaererOrdner):
    def test_files_directly_or_in_starter(self):
        abgabe_schreiben(self.ordner / "P" / "starter", FREIER_FALL)
        ort, maengel, hinweise = testlauf.abgabe_suchen(self.ordner / "P")
        self.assertEqual((ort.name, maengel, hinweise), ("starter", [], []))
        for datei in (self.ordner / "P" / "starter").iterdir():
            shutil.copy(datei, self.ordner / "P")
        ort, maengel, hinweise = testlauf.abgabe_suchen(self.ordner / "P")
        self.assertEqual((ort.name, maengel), ("P", []))
        self.assertIn("liegt mehrfach vor", hinweise[0])

    def test_deeper_files_are_located(self):
        abgabe_schreiben(self.ordner / "P" / "lab_11" / "starter", FREIER_FALL)
        _, maengel, hinweise = testlauf.abgabe_suchen(self.ordner / "P")
        self.assertEqual(len(maengel), 4)
        self.assertIn(f"student_control.c liegt in {Path('lab_11', 'starter')}", hinweise[0])

    @unittest.skipIf(os.name == "nt", "Verknüpfungen brauchen unter Windows besondere Rechte")
    def test_links_are_not_followed(self):
        abgabe_schreiben(self.ordner / "P", FREIER_FALL)
        (self.ordner / "P" / "steuerung.h").unlink()
        (self.ordner / "P" / "steuerung.h").symlink_to(self.ordner / "P" / "lander_physik.h")
        self.assertEqual(testlauf.abgabe_suchen(self.ordner / "P")[1], ["steuerung.h ist nur eine Verknüpfung"])

    def test_files_in_repository_cause_a_warning(self):
        for liste, ausgabe, anzahl in ((ROOT / "liste.json", ROOT / "erg", 2),
                                       (testlauf.BEISPIELLISTE, self.ordner / "erg", 0)):
            with contextlib.redirect_stderr(io.StringIO()) as fehler:
                testlauf.warnen(liste, ausgabe)
            self.assertEqual(fehler.getvalue().count("im öffentlichen Repository"), anzahl)

    def test_changed_engine_is_reported(self):
        abgabe_schreiben(self.ordner / "P", FREIER_FALL)
        original = (testlauf.ENGINE_ORDNER / "mars_lander.h").read_bytes()
        (self.ordner / "P" / "mars_lander.h").write_bytes(original.replace(b"\n", b"\r\n"))
        self.assertEqual(testlauf.abgabe_suchen(self.ordner / "P")[2], [])
        (self.ordner / "P" / "mars_lander.h").write_bytes(original + b"// neu\n")
        self.assertIn("mars_lander.h weicht vom Original ab", testlauf.abgabe_suchen(self.ordner / "P")[2][0])


class AuswertungTests(TemporaererOrdner):
    def test_impossible_result_line_is_rejected(self):
        start = testlauf.Start(1, "A", 0, [], treibstoff=1500, vs=0.0)
        werte = {"ergebnis": "gelandet", "code": 0, "szenario": 0, "zeit": 60.0, "x": 3000.0,
                 "y": 100.0, "hs": 0.0, "vs": -20.0, "treibstoff": 1290}
        # Bilanz: 3,711 * 60 - 20 = 202,7 l Mindestverbrauch
        faelle = {"möglich": ({}, ""), "zu viel Rest": ({"treibstoff": 1400}, "physikalisch nicht möglich"),
                  "anderer Code": ({"code": 1}, "passen nicht zusammen"),
                  "anderes Szenario": ({"szenario": 1}, "passen nicht zusammen"),
                  "Text": ({"zeit": "60"}, "ungültige Werte"), "Feld zu viel": ({"note": 1}, "andere Felder")}
        for fall, (aenderung, grund) in faelle.items():
            with self.subTest(fall=fall):
                zeile = json.dumps({**werte, **aenderung}).encode()
                self.assertIn(grund, testlauf.pruefe_werte(zeile, start)[1])
                self.assertEqual(testlauf.pruefe_werte(zeile, start)[1] == "", fall == "möglich")

    def test_best_list_has_five_places_and_shared_ranks(self):
        personen = [person("nie", None, None), person("siebter", 100, None), person("erster", 900, 100),
                    person("fuenfter_a", 500, None), person("fuenfter_b", 200, 300), person("vierter", 600, 0),
                    person("zweiter_a", 800, None), person("zweiter_b", 400, 400)]
        self.assertEqual([(rang, p.kennung) for rang, p in testlauf.rangliste(personen)],
                         [(1, "erster"), (2, "zweiter_a"), (2, "zweiter_b"), (4, "vierter"),
                          (5, "fuenfter_a"), (5, "fuenfter_b"), (7, "siebter")])
        seite = testlauf.html_bestenliste(personen)
        zeilen = re.findall(r'<tr><td class="zahl">(\d+)</td><th scope="row">(\w+)</th>'
                            r'<td class="zahl">(\d+)</td></tr>', seite)
        self.assertEqual(zeilen, [("1", "erster", "1000"), ("2", "zweiter_a", "800"), ("2", "zweiter_b", "800"),
                                  ("4", "vierter", "600"), ("5", "fuenfter_a", "500"), ("5", "fuenfter_b", "500")])
        self.assertNotIn("siebter", seite)
        self.assertNotIn("nie", seite)
        self.assertIn("Keine Landung.", testlauf.html_bestenliste([person("nie", None)]))
        sechs = [person(f"P{rang}", 700 - 100 * rang) for rang in range(1, 7)]
        self.assertEqual(re.findall(r'<th scope="row">(\w+)</th>', testlauf.html_bestenliste(sechs)),
                         ["P1", "P2", "P3", "P4", "P5"])

    def test_html_is_escaped(self):
        boese = person("<script>P&1", 100, name="<b>Start")
        starts = [flug.start for flug in boese.fluege]
        boese.hinweise.append("<i>Hinweis")
        for seite in (testlauf.html_uebersicht([boese], starts, [("<u>Angabe", "<u>Wert")]),
                      testlauf.html_bestenliste([boese])):
            self.assertIn("&lt;script&gt;P&amp;1", seite)
            for marke in ("<script", "<b>", "<i>", "<u>"):
                self.assertNotIn(marke, seite)

    def test_overview_names_the_starts(self):
        eine = person("P", 100, name="Szenario 2")
        seite = testlauf.html_uebersicht([eine], [flug.start for flug in eine.fluege], [])
        self.assertIn('Start 1<br><span class="klein">Szenario 2</span>', seite)

    def test_csv_is_safe_for_spreadsheets(self):
        personen = [person(kennung, 100, name="=2*3") for kennung in ("=1+1", "+1", "-1", "@SUMME(A1)", "P01")]
        testlauf.csv_schreiben(self.ordner / "uebersicht.csv", personen)
        self.assertTrue((self.ordner / "uebersicht.csv").read_bytes().startswith(b"\xef\xbb\xbfKennung;Start;"))
        zeilen = csv_lesen(self.ordner / "uebersicht.csv")
        self.assertEqual([zeile["Kennung"] for zeile in zeilen], ["'=1+1", "'+1", "'-1", "'@SUMME(A1)", "P01"])
        self.assertEqual({zeile["Bezeichnung"] for zeile in zeilen}, {"'=2*3"})
        self.assertEqual((zeilen[0]["Flugzeit in s"], zeilen[0]["Optionen"]), ("60,0", "szenario 0"))

    def test_readme_names_every_result(self):
        anleitung = (WERKZEUG / "README.md").read_text(encoding="utf-8")
        tabelle = anleitung.split("| Ergebnis | Bedeutung |")[1].split("\n\n")[0]
        erste_spalte = " ".join(zeile.split("|")[1] for zeile in tabelle.splitlines() if zeile)
        self.assertEqual(set(re.findall(r"`(\w+)`", erste_spalte)), set(testlauf.ERGEBNISSE))


class AbbruchTests(TemporaererOrdner):
    def werkzeug(self):
        starts = [testlauf.Start(1, "A", 0, []), testlauf.Start(2, "B", 0, [])]
        return testlauf.Testlauf("gcc", self.ordner, self.ordner / "erg", starts, 1.0, 10**5)

    def test_no_further_flight_after_abort(self):
        werkzeug = self.werkzeug()
        werkzeug.abbruch.set()
        with patch.object(werkzeug, "fliege") as fliege:
            with self.assertRaises(concurrent.futures.CancelledError):
                werkzeug._pruefe_flug(self.ordner, self.ordner, werkzeug.starts[0])
        fliege.assert_not_called()

    def test_disturbance_is_a_result(self):
        (self.ordner / "P").mkdir()
        werkzeug = self.werkzeug()
        with patch.object(werkzeug, "_pruefe_person", side_effect=OSError("Datenträger voll")):
            ergebnis = werkzeug.pruefe_person(self.ordner / "P")
        self.assertEqual([flug.ergebnis for flug in ergebnis.fluege], ["nicht_geprueft"] * 2)
        self.assertIn("Datenträger voll", ergebnis.hinweise[0])

    @unittest.skipUnless(hasattr(signal, "SIGHUP"), "SIGHUP gibt es unter Windows nicht")
    def test_ignored_signals_stay_ignored(self):
        """Unter nohup läuft das Werkzeug nach dem Schließen des Terminals weiter."""
        vorher = signal.signal(signal.SIGHUP, signal.SIG_IGN)
        self.addCleanup(signal.signal, signal.SIGHUP, vorher)
        sigterm = signal.getsignal(signal.SIGTERM)
        waehrend = []
        with patch.object(testlauf, "ausfuehren", side_effect=lambda _: waehrend.extend(
                signal.getsignal(s) for s in (signal.SIGHUP, signal.SIGTERM))):
            self.assertEqual(aufrufen("a", "b")[0], 0)
        self.assertEqual(waehrend, [signal.SIG_IGN, testlauf.abbrechen])
        self.assertEqual(signal.getsignal(signal.SIGTERM), sigterm)


@unittest.skipIf(shutil.which("git") is None or not (ROOT / ".git").exists(), "kein Git-Arbeitsordner")
class GitignoreTests(unittest.TestCase):
    def ignoriert(self, pfad):
        ergebnis = subprocess.run(["git", "check-ignore", "--no-index", "-q", pfad], cwd=ROOT,
                                  capture_output=True)
        self.assertIn(ergebnis.returncode, (0, 1), ergebnis.stderr)
        return ergebnis.returncode == 0

    def test_real_list_submissions_and_results_are_ignored(self):
        for pfad in ("tools/testat/starts.json", "tools/testat/P01/student_control.c",
                     "startzustaende_testat.json", "labs/startzustaende_2027.json",
                     "testat_ergebnis_1/uebersicht.html", "code/testat_ergebnis_probe/uebersicht.csv",
                     "abgaben/P01/student_control.c", "code/labs/abgaben/P01/starter/steuerung.h"):
            with self.subTest(pfad=pfad):
                self.assertTrue(self.ignoriert(pfad))

    def test_tool_itself_is_versioned(self):
        for pfad in ("tools/testat/testlauf.py", "tools/testat/README.md",
                     "tools/testat/startzustaende_beispiel.json", "tests/test_testat.py"):
            with self.subTest(pfad=pfad):
                self.assertFalse(self.ignoriert(pfad))


# --- MIT COMPILER ------------------------------------------------------------

@unittest.skipIf(shutil.which("gcc") is None, "gcc nicht verfügbar")
class TestlaufTests(unittest.TestCase):
    """Ein gemeinsamer Testlauf mit allen Steuerungen und zwei Starts."""

    @classmethod
    def setUpClass(cls):
        temporaer = tempfile.TemporaryDirectory(prefix="testat-")
        cls.addClassCleanup(temporaer.cleanup)
        cls.ordner = Path(temporaer.name)
        cls.abgaben = cls.ordner / "abgaben"
        for kennung, (regler, ende, _) in STEUERUNGEN.items():
            abgabe_schreiben(cls.abgaben / kennung, regler, ende)
        abgabe_schreiben(cls.abgaben / "unvollständig", FREIER_FALL)
        (cls.abgaben / "unvollständig" / "steuerung.h").unlink()
        cls.liste = startliste_schreiben(cls.ordner / "liste.json", {"name": "Szenario 0", "szenario": 0},
                                         {"name": "Szenario 1", "szenario": 1})
        cls.ausgabe = cls.ordner / "erg"
        cls.rueckgabe, cls.konsole, cls.fehler = aufrufen(
            cls.abgaben, cls.liste, "--ausgabe", cls.ausgabe, "--zeitgrenze", "1", "--ausgabegrenze", "0.1",
            "--prozesse", "3")
        cls.zeilen = csv_lesen(cls.ausgabe / "uebersicht.csv") if cls.rueckgabe == 0 else []

    def setUp(self):
        self.assertEqual(self.rueckgabe, 0, self.fehler)

    def person(self, kennung):
        return [zeile for zeile in self.zeilen if zeile["Kennung"] == kennung]

    def test_every_result_kind(self):
        erwartet = {kennung: ergebnisse for kennung, (_, _, ergebnisse) in STEUERUNGEN.items()}
        erwartet["unvollständig"] = ("datei_fehlt", "datei_fehlt")
        for kennung, ergebnisse in erwartet.items():
            with self.subTest(kennung=kennung):
                self.assertEqual(tuple(zeile["Ergebnis"] for zeile in self.person(kennung)), ergebnisse)
        # nicht_geprueft prüft test_disturbance_is_a_result
        self.assertEqual({ergebnis for paar in erwartet.values() for ergebnis in paar} | {"nicht_geprueft"},
                         set(testlauf.ERGEBNISSE))

    def test_only_landings_count(self):
        for zeile in self.zeilen:
            with self.subTest(kennung=zeile["Kennung"], start=zeile["Start"]):
                gelandet = zeile["Ergebnis"] == "gelandet"
                self.assertEqual(zeile["Highscore in l"], zeile["Resttreibstoff in l"] if gelandet else "0")
        self.assertGreater(int(self.person("landung")[0]["Highscore in l"]), 0)

    def test_reasons_are_reported(self):
        for kennung, text in (("nullzeiger", "ungültiger Speicherzugriff"), ("exit", "exit()"),
                              ("unvollständig", "steuerung.h fehlt"),
                              ("falsch_exit", "gibt selbst eine Ergebniszeile aus"),
                              ("falsch", "gibt selbst eine Ergebniszeile aus")):
            with self.subTest(kennung=kennung):
                self.assertIn(text, self.person(kennung)[0]["Hinweise"])
        self.assertEqual(self.person("absturz")[0]["Compilerwarnungen"], "1")
        self.assertIn("error", (self.ausgabe / "personen/semikolon/compiler.txt").read_text(encoding="utf-8"))

    def test_output_files_are_complete_and_limited(self):
        telemetrie = self.ausgabe / self.person("ausgabe")[0]["Telemetrie"]
        self.assertEqual(telemetrie.stat().st_size, 100_000)
        text = (self.ausgabe / self.person("landung")[0]["Telemetrie"]).read_text(encoding="utf-8")
        self.assertTrue(text.splitlines()[-1].startswith('{"ergebnis": "gelandet"'))
        self.assertNotIn("TESTLAUF-ENDE", text)
        self.assertEqual(self.person("semikolon")[0]["Telemetrie"], "")

    def test_empty_blackbox_has_no_link(self):
        uebersicht = (self.ausgabe / "uebersicht.html").read_text(encoding="utf-8")
        for kennung, inhalt in (("landung", b"t,x\n"), ("exit", b"")):
            with self.subTest(kennung=kennung):
                pfad = f"personen/{kennung}/start_01_blackbox.csv"
                self.assertEqual((self.ausgabe / pfad).read_bytes().replace(b"\r\n", b"\n"), inhalt)
                self.assertEqual(self.person(kennung)[0]["Blackbox"], pfad if inhalt else "")
                self.assertEqual(f'href="{pfad}"' in uebersicht, bool(inhalt))

    def test_best_list_hides_starts_and_failures(self):
        uebersicht = (self.ausgabe / "uebersicht.html").read_text(encoding="utf-8")
        highscore = (self.ausgabe / "highscore.html").read_text(encoding="utf-8")
        for text in ("--szenario", "Landungen", "Start 1", "Szenario", "absturz"):
            with self.subTest(text=text):
                self.assertIn(text, uebersicht)
                self.assertNotIn(text, highscore)
        self.assertIn('<th scope="row">landung</th>', highscore)
        self.assertEqual(highscore.count('<th scope="row">'), 1)

    def test_links_in_overview_exist(self):
        uebersicht = (self.ausgabe / "uebersicht.html").read_text(encoding="utf-8")
        ziele = set(re.findall(r'href="([^"]+)"', uebersicht))
        self.assertIn("personen/unvollst%C3%A4ndig/compiler.txt", ziele)
        for ziel in ziele:
            self.assertTrue((self.ausgabe / unquote(ziel)).is_file(), ziel)

    def test_console_counts(self):
        anzahl = len(STEUERUNGEN) + 1
        self.assertIn(f"Test: 2 Starts, {anzahl} Personen, davon 3 gleichzeitig\n", self.konsole)
        liste = startliste_schreiben(self.ordner / "einer.json", {"szenario": 0})
        ausgabe = self.ordner / "erg_einer"
        rueckgabe, konsole, fehler = aufrufen(self.abgaben, liste, "--nur", "landung", "--ausgabe", ausgabe,
                                              "--prozesse", "3")
        self.assertEqual(rueckgabe, 0, fehler)
        self.assertIn("Test: 1 Start, 1 Person\n", konsole)
        self.assertIn("landung: 1 von 1 gelandet, Warnungen: 0", konsole)
        self.assertIn("Personen gleichzeitig: 1<", (ausgabe / "uebersicht.html").read_text(encoding="utf-8"))

    def test_operating_errors_return_2(self):
        unmoeglich = startliste_schreiben(self.ordner / "unmoeglich.json", {"name": "tief", "start_y": 99})
        neu = self.ordner / "neu"
        faelle = {
            "Compiler": ((self.abgaben, self.liste, "--compiler", "gibt-es-nicht"), "nicht gefunden"),
            "Abgabeordner": ((self.ordner / "fehlt", self.liste), "nicht gefunden"),
            "Ausgabe vorhanden": ((self.abgaben, self.liste, "--ausgabe", self.ausgabe), "existiert bereits"),
            "Ausgabe in Abgaben": ((self.abgaben, self.liste, "--ausgabe", self.abgaben / "neu"),
                                   "nicht im Abgabeordner"),
            "Start unmöglich": ((self.abgaben, unmoeglich, "--ausgabe", neu), "Start 1 (tief) ist nicht möglich"),
        }
        for fall, (argumente, meldung) in faelle.items():
            with self.subTest(fall=fall):
                rueckgabe, _, fehler = aufrufen(*argumente)
                self.assertEqual(rueckgabe, 2)
                self.assertIn(meldung, fehler)
        self.assertFalse(neu.exists())

    @unittest.skipIf(os.name == "nt", "Hilfsskript für die Shell")
    def test_compiler_file_names_the_used_compiler(self):
        gcc = (self.ausgabe / "personen/landung/compiler.txt").read_text(encoding="utf-8")
        self.assertTrue(gcc.startswith("gcc -std=c17 -Wall -Wextra "), gcc)
        compiler = self.ordner / "kurs-cc"
        compiler.write_text('#!/bin/sh\nexec gcc "$@"\n', encoding="ascii")
        compiler.chmod(0o755)
        ausgabe = self.ordner / "erg_compiler"
        rueckgabe, _, fehler = aufrufen(self.abgaben, self.liste, "--nur", "landung", "--ausgabe", ausgabe,
                                        "--compiler", compiler)
        self.assertEqual(rueckgabe, 0, fehler)
        text = (ausgabe / "personen/landung/compiler.txt").read_text(encoding="utf-8")
        self.assertTrue(text.startswith("kurs-cc -std=c17 -Wall -Wextra "), text)


@unittest.skipIf(shutil.which("gcc") is None, "gcc nicht verfügbar")
@unittest.skipUnless(sys.platform == "linux", "sucht Restprozesse in /proc")
class SignalTests(TemporaererOrdner):
    @staticmethod
    def fluege(temporaer):
        """Prozessnummern der Abgaben, die in diesem temporären Ordner fliegen."""
        gefunden = []
        for eintrag in Path("/proc").glob("[0-9]*/cmdline"):
            with contextlib.suppress(OSError):
                befehl = eintrag.read_bytes()
                if befehl.startswith(os.fsencode(temporaer)) and b"/person_" in befehl:
                    gefunden.append(int(eintrag.parent.name))
        return gefunden

    def aufraeumen(self, temporaer, prozess):
        """Beendet Werkzeug und Flüge, auch wenn der Test fehlschlägt."""
        prozess.kill()
        prozess.wait()
        prozess.stderr.close()
        for nummer in self.fluege(temporaer):
            with contextlib.suppress(ProcessLookupError):
                os.kill(nummer, signal.SIGKILL)

    def warten(self, bedingung, frist=20.0):
        ende = time.monotonic() + frist
        while not bedingung():
            self.assertLess(time.monotonic(), ende, "Bedingung nicht rechtzeitig erfüllt")
            time.sleep(0.02)

    def test_signals_leave_nothing_behind(self):
        """Strg+C, kill und ein geschlossenes Terminal während einer Endlosschleife."""
        for name in ("P1", "P2"):
            abgabe_schreiben(self.ordner / "abgaben" / name, "while (1) { }")
        liste = startliste_schreiben(self.ordner / "liste.json", {}, {}, {})
        for nummer in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP):
            # Unter nohup oder im Hintergrund erbt das Werkzeug sonst ein ignoriertes Signal.
            self.addCleanup(signal.signal, nummer, signal.signal(nummer, signal.default_int_handler))
        laeufe = {}
        for name in ("SIGINT", "SIGTERM", "SIGHUP", "SIGKILL"):
            temporaer = self.ordner / f"tmp_{name}"
            temporaer.mkdir()
            laeufe[name] = temporaer, subprocess.Popen(
                [sys.executable, WERKZEUG / "testlauf.py", self.ordner / "abgaben", liste,
                 "--ausgabe", self.ordner / name, "--zeitgrenze", "1", "--prozesse", "1"],
                env={**os.environ, "TMPDIR": str(temporaer)},
                stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, text=True)
            self.addCleanup(self.aufraeumen, *laeufe[name])
        for name, (temporaer, prozess) in laeufe.items():
            self.warten(lambda: self.fluege(temporaer))
            prozess.send_signal(getattr(signal, name))
        for name, (temporaer, prozess) in laeufe.items():
            with self.subTest(signal=name):
                rueckgabe = prozess.wait(timeout=20)
                if name == "SIGKILL":    # hier hilft nur die Rechenzeitgrenze im Programm selbst
                    self.warten(lambda: not self.fluege(temporaer))
                    continue
                self.assertEqual(rueckgabe, 130)
                self.assertIn("Abgebrochen", prozess.stderr.read())
                self.assertEqual(self.fluege(temporaer), [])
                self.assertEqual(list(temporaer.iterdir()), [])
                self.assertEqual([p.name for p in (self.ordner / name / "personen").iterdir()], ["P1"])
                self.assertFalse((self.ordner / name / "personen/P1/start_03_telemetrie.txt").exists())


if __name__ == "__main__":
    unittest.main()
