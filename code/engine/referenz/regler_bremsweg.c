// Referenzregler Stufe "Bremsweg" (Ausbaustand Labor 5) – nur zur Kalibrierung
// der Szenarien, nicht die Musterlösung eines Labors.
// Freier Fall, bis der Bremsweg mit Vollgas (plus Reserve) die Höhe über dem
// Boden erreicht; danach Zweipunktregler (Stufe 5/3) knapp unter 30 m/s.
#include "mars_lander.h"

static double boden_y;  // Höhe des Bodens unter der Startposition

static double gelaende_hoehe(double x) {
    for (int i = 0; i < terrain_points - 1; i++) {
        if (x >= terrain[i].x && x <= terrain[i + 1].x) {
            double m = (terrain[i + 1].y - terrain[i].y) / (terrain[i + 1].x - terrain[i].x);
            return terrain[i].y + m * (x - terrain[i].x);
        }
    }
    return 0.0;
}

void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)y; (void)hs; (void)vs; (void)fuel;
    boden_y = gelaende_hoehe(x);
}

void student_control_logic(double x, double y, double hs, double vs, int fuel,
                           int *out_power, int *out_angle) {
    (void)x; (void)hs; (void)fuel;
    double v_ziel = 30.0;                          // Aufsetzgeschwindigkeit in m/s
    double a_brems = 5.0 - SCHWERKRAFT_MARS;       // Netto-Verzögerung mit Vollgas in m/s^2
    double v = -vs;                                // Sinkgeschwindigkeit, positiv nach unten
    double bremsweg = (v * v - v_ziel * v_ziel) / (2.0 * a_brems);
    int bremst = *out_power > 0;                   // vorbelegter Stellwert: Bremsphase läuft
    if (!bremst && y - boden_y > bremsweg + 20.0) {
        *out_power = 0;                            // freier Fall
    } else if (v > v_ziel - 2.0) {
        *out_power = 5;
    } else if (v < v_ziel - 8.0) {
        *out_power = 3;                            // sonst Stellwert halten
    } else if (!bremst) {
        *out_power = 5;
    }
    *out_angle = 0;
}

void student_finish(int ergebnis) { (void)ergebnis; }
