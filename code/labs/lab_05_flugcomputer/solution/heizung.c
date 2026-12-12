// heizung.c – Labor 5, Teil A (Referenzlösung)
// Heizleistung zweier gleicher Heizwiderstände der Sonde an der
// Bordspannung: einzeln, in Reihe und parallel geschaltet. Die
// Rechnungen stehen im Modul widerstand (widerstand.h, widerstand.c).
#include <stdio.h>
#include "widerstand.h"

int main(void) {
    double u = 28.0;   // Bordspannung in V
    double r = 24.0;   // ein Heizwiderstand in Ohm

    printf("Heizung an %.1f V, Heizwiderstaende je %.1f Ohm\n", u, r);
    printf("  einzeln:  %5.1f Ohm, %5.1f W\n", r, leistung(u, r));

    double r_reihe = reihenschaltung(r, r);
    printf("  in Reihe: %5.1f Ohm, %5.1f W\n",
           r_reihe, leistung(u, r_reihe));

    double r_par = parallelschaltung(r, r);
    printf("  parallel: %5.1f Ohm, %5.1f W\n", r_par, leistung(u, r_par));

    // Fehlerfall: ein Heizwiderstand durch 0 Ohm (Kurzschluss) ersetzt.
    // Die Funktion meldet nichts; der Aufrufer prüft den Fehlerwert und
    // entscheidet, was ausgegeben wird.
    double r_kurz = parallelschaltung(r, 0.0);
    if (r_kurz < 0.0) {
        printf("  parallel mit 0 Ohm: Vorbedingung verletzt (%.1f)\n",
               r_kurz);
    }
    return 0;
}
