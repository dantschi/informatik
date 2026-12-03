#include <stdio.h>
#include "mars_lander.h"

// Labor 2: Der freie Fall – Referenzlösung (Teile A und B)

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
