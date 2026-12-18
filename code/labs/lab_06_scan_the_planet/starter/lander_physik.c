// =====================================================================
// lander_physik.c – Physikfunktionen des Flugcomputers (Labor 5, 6)
// Definitionen zu den Deklarationen in lander_physik.h. Die
// Spezifikation jeder Funktion steht dort über ihrer Deklaration.
// Diese Datei ist der Aufholstand: die drei Funktionen aus Labor 5,
// Teil B, und als Platzhalter die neue Funktion gelaende_hoehe.
// =====================================================================
#include <math.h>              // sqrt() aus der Mathematikbibliothek (-lm)
#include "mars_lander.h"       // SCHWERKRAFT_MARS, Typ Point
#include "lander_physik.h"     // eigene Schnittstelle: LANDEZONE_HOEHE und
                               // die Deklarationen zum Vergleich

double gesamtgeschwindigkeit(double hs, double vs) {
    return sqrt(hs * hs + vs * vs);
}

double abstand_ueber_grund(double y) {
    return y - LANDEZONE_HOEHE;
}

double bremsweg(double v, int stufe) {
    double g = SCHWERKRAFT_MARS;   // Fallbeschleunigung in m/s^2
    // Gemischter Vergleich: stufe wird für den Vergleich in double
    // umgewandelt, 3 <= 3.711 ist wahr, 4 <= 3.711 falsch.
    if (stufe <= g) {
        return -1.0;               // Fehlerwert: Stufe bremst nicht
    }
    double a = stufe - g;          // Nettoverzögerung in m/s^2
    return v * v / (2.0 * a);
}

// --- HIER PROGRAMMIEREN SIE (Labor 6, Teil C) ---
// Platzhalter: lässt sich übersetzen, liefert aber 0.0. Ersetzen Sie die
// Zeilen mit (void) und return 0.0 durch die Berechnung nach der
// Spezifikation in lander_physik.h.
double gelaende_hoehe(Point gelaende[], int n, double x) {
    (void)gelaende;
    (void)n;
    (void)x;
    return 0.0;   // TODO Teil C: Fehlerwert -1.0 außerhalb des Geländes,
                  //              sonst lineare Interpolation
}
