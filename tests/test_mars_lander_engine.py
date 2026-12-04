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

# Erwartetes Ergebnis je Referenzregler und Szenario (0 = gelandet, 1 = Absturz,
# 3 = Treibstoff leer). Die einfachen Regler sollen genau dort scheitern, wo
# ein Szenario eine spätere Ausbaustufe verlangt.
ERWARTET = {
    "regler_hysterese": {0: 0, 1: 0, 2: 1, 3: 1, 4: 1, 5: 1},
    "regler_bremsweg": {0: 0, 1: 0, 2: 1, 3: 1, 4: 1, 5: 1},
    "regler_ausbau": {0: 0, 1: 0, 2: 0, 3: 0, 4: 0, 5: 0},
}

FREIER_FALL = """#include "mars_lander.h"
void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
}
void student_control_logic(double x, double y, double hs, double vs, int fuel,
                           int *out_power, int *out_angle) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
    *out_power = %d;
    *out_angle = 0;
}
void student_finish(int ergebnis) { (void)ergebnis; }
"""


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

    def build(self, source, name):
        exe = self.work / name
        subprocess.run(
            ["gcc", *CFLAGS, f"-I{ENGINE}", str(ENGINE / "mars_lander_engine.c"),
             str(source), "-o", str(exe), "-lm"],
            check=True, capture_output=True, text=True,
        )
        return exe

    def run_json(self, exe, *args):
        result = subprocess.run(
            [str(exe), "--ohne-animation", "--ergebnis-json", *args],
            check=True, capture_output=True, text=True, timeout=30,
        )
        return json.loads(result.stdout.strip().splitlines()[-1])

    def test_reference_controllers(self):
        for regler, szenarien in ERWARTET.items():
            exe = self.build(ENGINE / "referenz" / f"{regler}.c", regler)
            for szenario, code in szenarien.items():
                with self.subTest(regler=regler, szenario=szenario):
                    ergebnis = self.run_json(exe, "--szenario", str(szenario))
                    self.assertEqual(ergebnis["code"], code, ergebnis)
                    self.assertEqual(ergebnis["szenario"], szenario)

    def test_free_fall_matches_v12(self):
        source = self.work / "freier_fall.c"
        source.write_text(FREIER_FALL % 0, encoding="utf-8")
        ergebnis = self.run_json(self.build(source, "freier_fall"))
        self.assertEqual(ergebnis["ergebnis"], "absturz")
        self.assertEqual(ergebnis["zeit"], 37.4)
        self.assertAlmostEqual(ergebnis["vs"], -138.8, delta=0.05)
        self.assertEqual(ergebnis["x"], 3000.0)

    def test_options_override_scenario(self):
        source = self.work / "vollgas.c"
        source.write_text(FREIER_FALL % 5, encoding="utf-8")
        exe = self.build(source, "vollgas")
        ergebnis = self.run_json(exe, "--treibstoff", "42", "--szenario", "1")
        self.assertEqual(ergebnis["ergebnis"], "treibstoff_leer")
        ergebnis = self.run_json(exe, "--schwerkraft", "9.81")
        self.assertEqual(ergebnis["ergebnis"], "absturz")
        self.assertEqual(ergebnis["zeit"], 32.9)

    def test_invalid_option_exit_code(self):
        source = self.work / "leer.c"
        source.write_text(FREIER_FALL % 0, encoding="utf-8")
        exe = self.build(source, "leer")
        for args in (["--szenario", "6"], ["--treibstoff", "3.5"], ["--foo"], ["--wind"]):
            with self.subTest(args=args):
                result = subprocess.run([str(exe), "--ohne-animation", *args],
                                        capture_output=True, text=True, timeout=30)
                self.assertEqual(result.returncode, 2)
                self.assertIn("Aufruf:", result.stderr)


if __name__ == "__main__":
    unittest.main()
