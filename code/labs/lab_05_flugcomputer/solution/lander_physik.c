// =====================================================================
// lander_physik.c – Physikfunktionen des Flugcomputers (Labor 5)
// Referenzlösung zu Teil A. Definitionen zu den Deklarationen in
// lander_physik.h; die Spezifikation steht dort.
// =====================================================================
#include <math.h>              // sqrt() aus der Mathematikbibliothek (-lm)
#include "mars_lander.h"       // SCHWERKRAFT_MARS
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
