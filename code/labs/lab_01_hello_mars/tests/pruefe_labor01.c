// pruefe_labor01.c – Selbsttest für Labor 1. Diese Datei bitte nicht verändern.
//
// Aufruf aus dem Ordner starter/ (Windows: .\pruefe.exe statt ./pruefe):
//   gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor01.c student_control.c -o pruefe -lm
//   ./pruefe
//
// Ausgabe (eine Zeile JSON): {"tests": 2, "failures": [...], "errors": []}
// "failures" nennt die nicht bestandenen Tests. Rückgabewert 0: alles bestanden.
// Gibt Ihre Steuerung selbst etwas aus (Zusatzaufgabe Level 4), steht das
// vor dieser Zeile.
//
// Die Engine wird hier direkt eingebunden, damit der Test die Simulation ohne
// Animation aufrufen kann. Ihr main() wird dafür umbenannt.
#define main engine_main
#include "mars_lander_engine.c"
#undef main

int main(void) {
    const char *failures[2];
    int count = 0;

    // test_kein_absturz: Der Flug in Szenario 0 endet nicht mit einem Absturz.
    // (Läuft zuerst, damit der folgende Einzelaufruf den Flug nicht beeinflusst.)
    SimConfig cfg;
    SimState end;
    szenario_laden(0, &cfg);
    if (run_simulation(&cfg, 0, &end) == RESULT_CRASHED) {
        failures[count++] = "test_kein_absturz";
    }

    // test_wertebereich: Für den Startzustand von Szenario 0 liegen die Stellwerte
    // im zulässigen Bereich.
    int power = 0, angle = 0;   // vorbelegt wie in der Engine beim ersten Aufruf
    student_control_logic(cfg.start_x, cfg.start_y, 0.0, 0.0, cfg.treibstoff, &power, &angle);
    if (power < 0 || power > 5 || angle < -90 || angle > 90) {
        failures[count++] = "test_wertebereich";
    }

    printf("{\"tests\": 2, \"failures\": [");
    for (int i = 0; i < count; i++) {
        printf("%s\"%s\"", i > 0 ? ", " : "", failures[i]);
    }
    printf("], \"errors\": []}\n");
    return count == 0 ? 0 : 1;
}
