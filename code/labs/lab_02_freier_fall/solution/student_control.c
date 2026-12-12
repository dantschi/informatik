#include <stdio.h>
#include "mars_lander.h"

// Labor 2: Der freie Fall – Referenzlösung (Teile B und C)

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    (void)x;
    (void)hs;
    (void)fuel;

    double g = 3.711;          // Fallbeschleunigung Mars in m/s^2
    double boden_y = 100.0;    // Höhe der Landezone in m
    double abstand = y - boden_y;
    double t = (0.0 - vs) / g; // Flugzeit im freien Fall ab vs = 0

    printf("t = %5.1f s | H = %7.1f m | Abstand = %7.1f m"
           " | V = %7.1f m/s\n", t, y, abstand, vs);

    *out_power = 0;   // freier Fall: kein Schub
    *out_angle = 0;
}

// --- ERST IN SPÄTEREN LABOREN ---
// Die Engine ruft diese beiden Funktionen einmal vor und einmal nach dem Flug
// auf. Sie bleiben vorerst leer, dürfen aber nicht gelöscht werden, sonst
// meldet der Linker "undefined reference". student_init() nutzen Sie ab
// Labor 4, student_finish() ab Labor 8.

void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;
}

void student_finish(int ergebnis) {
    (void)ergebnis;
}
