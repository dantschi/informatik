#include <stdio.h>
#include "mars_lander.h"

// --- REFERENZLÖSUNG LABOR 1 (Teil C) ---
// Die Sonde gibt ständig Vollgas. Schubstufe 5 beschleunigt mit 5 m/s^2 nach
// oben und übertrifft die Fallbeschleunigung von 3,711 m/s^2: Die Sonde steigt,
// verlässt den Anzeigebereich und meldet "Signal verloren" – der Absturz ist
// verhindert. Die Zusatzaufgaben (Teil D) sind in der Musterlösung beschrieben.

void student_control_logic(double x, double y, double hs, double vs, int fuel, int *out_power, int *out_angle) {
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;

    *out_power = 5;   // Teil C: Vollgas
    *out_angle = 0;
}
