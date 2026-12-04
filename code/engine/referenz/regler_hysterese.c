// Referenzregler Stufe "Hysterese" (Ausbaustand Labor 3) – nur zur Kalibrierung
// der Szenarien, nicht die Musterlösung eines Labors.
// Zweipunktregler für die Sinkgeschwindigkeit: Vollgas unter -38 m/s, Schub
// aus über -30 m/s, dazwischen bleibt der vorbelegte Stellwert erhalten.
#include "mars_lander.h"

void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x; (void)y; (void)hs; (void)vs; (void)fuel;
}

void student_control_logic(double x, double y, double hs, double vs, int fuel,
                           int *out_power, int *out_angle) {
    (void)x; (void)y; (void)hs; (void)fuel;
    if (vs < -38.0) {
        *out_power = 5;
    } else if (vs > -30.0) {
        *out_power = 0;
    }
    *out_angle = 0;
}

void student_finish(int ergebnis) { (void)ergebnis; }
