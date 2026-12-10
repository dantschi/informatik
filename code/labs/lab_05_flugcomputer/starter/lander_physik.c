// =====================================================================
// lander_physik.c – Physikfunktionen des Flugcomputers (Labor 5)
// Definitionen zu den Deklarationen in lander_physik.h. Die
// Spezifikation jeder Funktion steht dort über ihrer Deklaration.
// =====================================================================
#include <math.h>              // sqrt() aus der Mathematikbibliothek (-lm)
#include "mars_lander.h"       // SCHWERKRAFT_MARS
#include "lander_physik.h"     // eigene Schnittstelle: LANDEZONE_HOEHE und
                               // die Deklarationen zum Vergleich

// --- HIER PROGRAMMIEREN SIE (Labor 5, Teil A) ---
// Die drei Funktionen sind Platzhalter: Sie lassen sich übersetzen,
// liefern aber 0.0. Der Selbsttest meldet sie deshalb als failures.
// Ersetzen Sie jeweils die Zeilen mit (void) und return 0.0 durch die
// Berechnung nach der Spezifikation.

double gesamtgeschwindigkeit(double hs, double vs) {
    (void)hs;
    (void)vs;
    return 0.0;   // TODO Teil A: Betrag der Geschwindigkeit mit sqrt
}

double abstand_ueber_grund(double y) {
    (void)y;
    return 0.0;   // TODO Teil A: Abstand über der Landezone
}

double bremsweg(double v, int stufe) {
    (void)v;
    (void)stufe;
    return 0.0;   // TODO Teil A: Fehlerwert -1.0 für stufe <= g,
                  //              sonst v * v / (2 * (stufe - g))
}
