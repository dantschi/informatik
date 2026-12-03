#include <stdio.h>
#include "mars_lander.h"

// --- HIER PROGRAMMIEREN SIE ---
// Labor 2: Der freie Fall
// Die Sonde fällt ohne Schub. Ihre Steuerung gibt in jedem Simulationsschritt
// (alle 0,1 s) eine Telemetriezeile aus. Starten Sie mit
//   ./lander --ohne-animation
// Die Aufgaben stehen im Laborblatt (Teile A bis C).

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    // (void) markiert Eingaben, die noch nicht genutzt werden (siehe Labor 1).
    // Löschen Sie eine Zeile, sobald Sie die Größe verwenden.
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;

    // TODO Teil A: Telemetriezeile mit Höhe y und Geschwindigkeit vs ausgeben.
    // TODO Teil B: Abstand zum Boden und Flugzeit berechnen und ergänzen.

    *out_power = 0;   // freier Fall: kein Schub
    *out_angle = 0;
}
