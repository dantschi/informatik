"""Mars-Lander-Engine 2.0: identische Kopien und kalibrierte Szenarien.

Die Engine liegt kanonisch in code/engine/; jedes Laborpaket enthält eine
unveränderte Kopie. Die Szenarientests übersetzen die Referenzregler aus
code/engine/referenz/ und werden übersprungen, wenn kein gcc vorhanden ist.
"""

import filecmp
import json
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest


ROOT = Path(__file__).resolve().parents[1]
ENGINE = ROOT / "code" / "engine"
ENGINE_FILES = ("mars_lander_engine.c", "mars_lander.h")
CFLAGS = ["-std=c17", "-Wall", "-Wextra", "-Werror", "-pedantic"]

# Erwartetes Ergebnis je Referenzregler und Szenario: (Code, Zeit in s,
# Resttreibstoff in l); Code 0 = gelandet, 1 = Absturz. Die einfachen Regler
# sollen genau dort scheitern, wo ein Szenario eine spätere Ausbaustufe
# verlangt. Die Werte stehen in KURSPLAN.md und code/engine/README.md; sie
# gelten für GCC unter Linux (x86-64).
ERWARTET = {
    "regler_hysterese": {0: (0, 80.8, 1235), 1: (0, 80.8, 35), 2: (1, 39.6, 1386),
                         3: (1, 80.8, 1235), 4: (1, 68.2, 1278), 5: (1, 34.5, 1404)},
    "regler_bremsweg": {0: (0, 55.5, 1323), 1: (0, 55.5, 123), 2: (1, 33.9, 1403),
                        3: (1, 89.7, 1193), 4: (1, 49.2, 1347), 5: (1, 29.7, 1424)},
    "regler_ausbau": {0: (0, 60.0, 1303), 1: (0, 60.0, 103), 2: (0, 91.8, 1167),
                      3: (0, 100.5, 1143), 4: (0, 74.2, 1243), 5: (0, 92.2, 1165)},
}

STEUERUNG = """#include "mars_lander.h"
void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
}
void student_control_logic(double x, double y, double hs, double vs, int fuel,
                           int *out_power, int *out_angle) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
    %s
    *out_angle = 0;
}
void student_finish(int ergebnis) { (void)ergebnis; }
"""
FREIER_FALL = STEUERUNG % "*out_power = 0;"
VOLLGAS = STEUERUNG % "*out_power = 5;"
FALLSCHIRM = STEUERUNG % "*out_power = vs < -20.0 ? 5 : 0;"


class EngineCopiesTests(unittest.TestCase):
    def test_lab_copies_identical(self):
        copies = sorted(ROOT.glob("code/labs/*/starter/mars_lander_engine.c"))
        self.assertTrue(copies, "kein Laborpaket mit Engine gefunden")
        for copy in copies:
            for name in ENGINE_FILES:
                with self.subTest(copy=str(copy.parent.relative_to(ROOT)), datei=name):
                    self.assertTrue(
                        filecmp.cmp(ENGINE / name, copy.parent / name, shallow=False),
                        f"{copy.parent / name} weicht von code/engine/{name} ab",
                    )


@unittest.skipIf(shutil.which("gcc") is None, "gcc nicht verfügbar")
class EngineScenarioTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory(prefix="mars-lander-")
        cls.work = Path(cls.tmp.name)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def build(self, source, name, *extra):
        exe = self.work / name
        result = subprocess.run(
            ["gcc", *CFLAGS, *extra, f"-I{ENGINE}", str(ENGINE / "mars_lander_engine.c"),
             str(source), "-o", str(exe), "-lm"],
            capture_output=True, text=True,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        return exe

    def source(self, name, text):
        path = self.work / f"{name}.c"
        path.write_text(text, encoding="utf-8")
        return path

    def run_json(self, exe, *args):
        result = subprocess.run(
            [str(exe), "--ohne-animation", "--ergebnis-json", *args],
            check=True, capture_output=True, text=True, timeout=30,
        )
        return json.loads(result.stdout.strip().splitlines()[-1])

    def test_reference_controllers(self):
        for regler, szenarien in ERWARTET.items():
            exe = self.build(ENGINE / "referenz" / f"{regler}.c", regler)
            for szenario, (code, zeit, treibstoff) in szenarien.items():
                with self.subTest(regler=regler, szenario=szenario):
                    ergebnis = self.run_json(exe, "--szenario", str(szenario))
                    self.assertEqual(ergebnis["code"], code, ergebnis)
                    self.assertEqual(ergebnis["szenario"], szenario)
                    self.assertEqual(ergebnis["zeit"], zeit, ergebnis)
                    self.assertEqual(ergebnis["treibstoff"], treibstoff, ergebnis)

    def test_wind(self):
        hysterese = self.build(ENGINE / "referenz" / "regler_hysterese.c", "hysterese_wind")
        ergebnis = self.run_json(hysterese, "--wind", "-6")
        self.assertEqual(ergebnis["ergebnis"], "absturz")
        self.assertLess(ergebnis["hs"], -20.0)
        ohne = (ENGINE / "referenz" / "regler_ausbau.c").read_text(encoding="utf-8")
        ohne = ohne.replace("#define WIND_VORSTEUERUNG 1", "#define WIND_VORSTEUERUNG 0")
        exe = self.build(self.source("ausbau_ohne_vorsteuerung", ohne), "ausbau_ohne")
        ergebnis = self.run_json(exe, "--szenario", "5")
        self.assertEqual(ergebnis["ergebnis"], "gelandet")
        self.assertEqual(ergebnis["treibstoff"], 1163)

    def test_lab_values_unchanged(self):
        """Zahlenwerte aus Laborblatt 1 und 2 (wie Engine v1.2)."""
        ergebnis = self.run_json(self.build(self.source("frei", FREIER_FALL), "frei"))
        self.assertEqual((ergebnis["ergebnis"], ergebnis["zeit"], ergebnis["x"]),
                         ("absturz", 37.4, 3000.0))
        self.assertAlmostEqual(ergebnis["vs"], -138.8, delta=0.05)
        vollgas = self.build(self.source("vollgas", VOLLGAS), "vollgas")
        ergebnis = self.run_json(vollgas)
        self.assertEqual((ergebnis["ergebnis"], ergebnis["zeit"], ergebnis["treibstoff"]),
                         ("signal_verloren", 21.6, 1392))
        ergebnis = self.run_json(vollgas, "--schwerkraft", "9.81")
        self.assertEqual((ergebnis["ergebnis"], ergebnis["zeit"]), ("absturz", 32.9))
        ergebnis = self.run_json(vollgas, "--treibstoff", "42", "--szenario", "1")
        self.assertEqual(ergebnis["ergebnis"], "treibstoff_leer")
        fallschirm = self.build(self.source("fallschirm", FALLSCHIRM), "fallschirm")
        ergebnis = self.run_json(fallschirm)
        self.assertEqual((ergebnis["ergebnis"], ergebnis["zeit"], ergebnis["treibstoff"]),
                         ("gelandet", 131.9, 1030))
        ergebnis = self.run_json(fallschirm, "--szenario", "1")
        self.assertEqual(ergebnis["ergebnis"], "treibstoff_leer")
        self.assertAlmostEqual(ergebnis["y"], 1019.0, delta=0.5)

    def test_optimized_build_warning_free(self):
        self.build(ENGINE / "referenz" / "regler_ausbau.c", "ausbau_o2", "-O2")

    def test_invalid_option_exit_code(self):
        exe = self.build(self.source("leer", FREIER_FALL), "leer")
        for args in (["--szenario", "6"], ["--treibstoff", "3.5"], ["--foo"], ["--wind"],
                     ["--schwerkraft", "0"], ["--start-y", "99"], ["--start-y", "0"]):
            with self.subTest(args=args):
                result = subprocess.run([str(exe), "--ohne-animation", *args],
                                        capture_output=True, text=True, timeout=30)
                self.assertEqual(result.returncode, 2)
                self.assertIn("Aufruf:", result.stderr)


if __name__ == "__main__":
    unittest.main()
