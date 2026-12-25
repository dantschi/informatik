// =====================================================================
// lander_physik.c – Physikfunktionen des Flugcomputers (Labor 5–7)
// Definitionen zu den Deklarationen in lander_physik.h. Die
// Spezifikation jeder Funktion steht dort über ihrer Deklaration.
// Diese Datei ist der Aufholstand: die drei Funktionen aus Labor 5,
// Teil B, gelaende_hoehe aus Labor 6, Teil C, und als Platzhalter die
// neue Funktion finde_landezone.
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

double gelaende_hoehe(Point gelaende[], int n, double x) {
    // Fehlerfall: x links des ersten oder rechts des letzten Punkts
    if (x < gelaende[0].x || x > gelaende[n - 1].x) {
        return -1.0;
    }
    // Abschnitt von Punkt i bis Punkt i + 1 suchen, in dem x liegt.
    // i + 1 muss ein gültiger Index sein, deshalb läuft i nur bis n - 2.
    // Ein Punkt zwischen zwei Abschnitten gehört zu beiden; der linke
    // Abschnitt wird zuerst gefunden und liefert dort die Punkthöhe.
    for (int i = 0; i < n - 1; i++) {
        if (gelaende[i].x <= x && x <= gelaende[i + 1].x) {
            double dx = gelaende[i + 1].x - gelaende[i].x;   // in m, > 0
            double dy = gelaende[i + 1].y - gelaende[i].y;   // in m
            return gelaende[i].y + dy * (x - gelaende[i].x) / dx;
        }
    }
    // Nur für n == 1 erreicht: Dann ist x genau der einzige Punkt. Ohne
    // dieses return meldet GCC "control reaches end of non-void function".
    return gelaende[n - 1].y;
}

// --- HIER PROGRAMMIEREN SIE (Labor 7, Teil B) ---
// Platzhalter: lässt sich übersetzen, meldet aber immer "keine
// Landezone" und schreibt nichts. Ersetzen Sie die Zeilen mit (void) und
// return 0 durch die Suche nach der Spezifikation in lander_physik.h.
int finde_landezone(Point gelaende[], int n,
                    double *links, double *rechts, double *hoehe) {
    (void)gelaende;
    (void)n;
    (void)links;
    (void)rechts;
    (void)hoehe;
    return 0;   // TODO Teil B: breitesten ebenen Abschnitt suchen; ist er
                //              eine Landezone, die Ausgabeparameter
                //              setzen und 1 zurückgeben
}
