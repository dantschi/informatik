// =====================================================================
// widerstand.c – Modul widerstand (Labor 5, Teil A), Referenzlösung
// Definitionen zu den Deklarationen in widerstand.h; die Spezifikation
// jeder Funktion steht dort.
// =====================================================================
#include "widerstand.h"   // eigene Schnittstelle: Deklarationen zum Vergleich

double reihenschaltung(double r1, double r2) {
    return r1 + r2;
}

double parallelschaltung(double r1, double r2) {
    // Vorbedingung r1 > 0 und r2 > 0 verletzt, sobald ein Wert nicht positiv ist
    if (r1 <= 0.0 || r2 <= 0.0) {
        return -1.0;              // Fehlerwert: Vorbedingung verletzt
    }
    return r1 * r2 / (r1 + r2);
}

double leistung(double u, double r) {
    if (r <= 0.0) {
        return -1.0;              // Fehlerwert: Vorbedingung verletzt
    }
    return u * u / r;
}
