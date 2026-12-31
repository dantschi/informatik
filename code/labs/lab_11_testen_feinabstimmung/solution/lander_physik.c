// =====================================================================
// lander_physik.c – Physikfunktionen des Flugcomputers (Labor 5–7)
// Referenzlösung: gesamtgeschwindigkeit, abstand_ueber_grund und
// bremsweg aus Labor 5, Teil B; gelaende_hoehe aus Labor 6, Teil C;
// finde_landezone aus Labor 7, Teil B. In Labor 8 bis 11 ist das Modul
// unverändert; ab Labor 9 ruft die Steuerung finde_landezone nicht mehr
// auf (Auswahl der nächstgelegenen Landezone in student_control.c).
// Definitionen zu den Deklarationen in lander_physik.h; die
// Spezifikation steht dort.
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

int finde_landezone(Point gelaende[], int n,
                    double *links, double *rechts, double *hoehe) {
    // Breitesten ebenen Abschnitt suchen (Maximum mit Index). Punkt k wird
    // mit Punkt k + 1 verglichen, deshalb läuft k nur bis n - 2. Der
    // Vergleich mit == ist zulässig: Die Höhen sind ganze Meter, als
    // double exakt dargestellt und unverändert aus der Engine kopiert.
    int beste = -1;              // linker Punkt des breitesten Abschnitts;
                                 // -1: noch keiner gefunden
    double beste_breite = 0.0;   // seine Breite in m
    for (int k = 0; k < n - 1; k++) {
        double breite = gelaende[k + 1].x - gelaende[k].x;   // in m, > 0
        // nur bei echt größerer Breite: bei Gleichstand bleibt der linke
        if (gelaende[k].y == gelaende[k + 1].y && breite > beste_breite) {
            beste = k;
            beste_breite = breite;
        }
    }
    // Ohne ebenen Abschnitt ist beste_breite noch 0.0, also auch hier.
    if (beste_breite < LANDEZONE_MIN_BREITE) {
        return 0;                // keine Landezone: nichts schreiben
    }
    // Ergebnisse über die Adressen des Aufrufers zurückgeben
    *links = gelaende[beste].x;
    *rechts = gelaende[beste + 1].x;
    *hoehe = gelaende[beste].y;
    return 1;
}
