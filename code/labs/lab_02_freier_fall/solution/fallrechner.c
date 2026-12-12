// fallrechner.c – Labor 2, Teil A (Referenzlösung)
// Liest eine Fallhöhe in m ein und berechnet Fallzeit und Aufprall-
// geschwindigkeit im freien Fall auf dem Mars (ohne Luftwiderstand).
#include <stdio.h>
#include <math.h>

int main(void) {
    double g = 3.711;   // Fallbeschleunigung Mars in m/s^2
    double h = 0.0;     // Fallhöhe in m

    printf("Fallhoehe in m: ");
    if (scanf("%lf", &h) != 1) {
        printf("Ungueltige Eingabe\n");
        return 1;
    }

    double t = sqrt(2.0 * h / g);   // aus h = g * t^2 / 2
    double v = g * t;

    printf("Fallzeit: %.1f s, Aufprall mit %.1f m/s\n", t, v);
    return 0;
}
