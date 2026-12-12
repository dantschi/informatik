// =====================================================================
// widerstand.c – Modul widerstand (Labor 5, Teil A)
// Definitionen zu den Deklarationen in widerstand.h; die Spezifikation
// jeder Funktion steht dort.
// =====================================================================
#include "widerstand.h"   // eigene Schnittstelle: Deklarationen zum Vergleich

double reihenschaltung(double r1, double r2) {
    return r1 + r2;
}

// TODO Teil A3: parallelschaltung nach der Spezifikation in
//   widerstand.h definieren. Prüfen Sie zuerst die Vorbedingung und
//   geben Sie bei Verletzung den Fehlerwert zurück (Muster: leistung).

double leistung(double u, double r) {
    if (r <= 0.0) {
        return -1.0;              // Fehlerwert: Vorbedingung verletzt
    }
    return u * u / r;
}
