// Referenzregler Stufe "Ausbau" (Ausbaustand Labor 10/11) – nur zur
// Kalibrierung der Szenarien, nicht die Musterlösung eines Labors.
// Wählt in student_init() die nächstgelegene Landezone, fliegt in sicherer
// Höhe dorthin und landet. Wind wird über die Rückführung der
// Horizontalgeschwindigkeit und eine Vorsteuerung mit wind_messen() ausgeglichen.
#include <math.h>
#include "mars_lander.h"

#define WIND_VORSTEUERUNG 1   // 0: Wind nur über die Rückführung ausregeln

static double ziel_x, ziel_y, halbe_breite;

static double begrenzen(double v, double min, double max) {
    return v < min ? min : (v > max ? max : v);
}

// höchster Geländepunkt zwischen a und b (einschließlich der Ränder)
static double hoechster_boden(double a, double b, double y_a, double y_b) {
    double lo = a < b ? a : b, hi = a < b ? b : a;
    double max = y_a > y_b ? y_a : y_b;
    for (int i = 0; i < terrain_points; i++) {
        if (terrain[i].x >= lo && terrain[i].x <= hi && terrain[i].y > max) { max = terrain[i].y; }
    }
    return max;
}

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
    double beste = 1e9;
    for (int i = 0; i < terrain_points - 1; i++) {
        double breite = terrain[i + 1].x - terrain[i].x;
        if (terrain[i].y == terrain[i + 1].y && breite >= LANDEZONE_MIN_BREITE) {
            double mitte = (terrain[i].x + terrain[i + 1].x) / 2.0;
            if (fabs(mitte - x) < beste) {
                beste = fabs(mitte - x);
                ziel_x = mitte;
                ziel_y = terrain[i].y;
                halbe_breite = breite / 2.0;
            }
        }
    }
}

void student_control_logic(double x, double y, double hs, double vs, int fuel,
                           int *out_power, int *out_angle) {
    (void)fuel;
    double dx = ziel_x - x;
    int ueber_zone = fabs(dx) < halbe_breite - 100.0;

    // horizontal: Sollgeschwindigkeit proportional zur Entfernung, höchstens 40 m/s
    double hs_soll = ueber_zone ? 0.0 : begrenzen(0.04 * dx, -40.0, 40.0);
    double ax_soll = begrenzen(0.3 * (hs_soll - hs), -2.0, 2.0);
#if WIND_VORSTEUERUNG
    ax_soll -= 0.05 * wind_messen();    // Windbeschleunigung vorsteuern (Engine: 0,05 1/s)
#endif

    // vertikal: über der Zone sinken, sonst sichere Höhe über dem Gelände halten
    double h = y - ziel_y;
    double vs_soll;
    if (ueber_zone && fabs(hs) < 10.0) {
        vs_soll = -sqrt(25.0 * 25.0 + 2.0 * 1.0 * h);   // Bremsprofil: 1 m/s^2, Aufsetzen mit 25 m/s
    } else {
        double sicher = hoechster_boden(x, ziel_x, gelaende_hoehe(x), ziel_y) + 300.0;
        vs_soll = begrenzen(0.1 * (sicher - y), -20.0, 15.0);
    }
    double ay_soll = SCHWERKRAFT_MARS + 0.5 * (vs_soll - vs);

    // Schubvektor aus Soll-Beschleunigungen; kurz vor dem Aufsetzen gerade stellen
    double winkel = atan2(-ax_soll, ay_soll > 0.1 ? ay_soll : 0.1) * 180.0 / 3.14159265358979323846;
    winkel = begrenzen(winkel, -45.0, 45.0);
    if (h < 60.0) { winkel = 0.0; }
    double cos_w = cos(winkel * 3.14159265358979323846 / 180.0);
    double schub = ay_soll / cos_w;
    *out_angle = (int)lround(winkel);
    *out_power = (int)begrenzen(ceil(schub - 0.3), 0.0, 5.0);
}

void student_finish(int ergebnis) { (void)ergebnis; }
