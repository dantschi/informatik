// heizung.c – Labor 5, Teil A
// Heizleistung zweier gleicher Heizwiderstände der Sonde an der
// Bordspannung: einzeln, in Reihe und parallel geschaltet. Die
// Rechnungen stehen im Modul widerstand (widerstand.h, widerstand.c).
//
// Übersetzen und starten (Windows: .\heizung.exe):
//   gcc -std=c17 -Wall -Wextra heizung.c widerstand.c -o heizung
//   ./heizung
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

    // TODO Teil A4: Ersatzwiderstand der Parallelschaltung beider
    //   Heizwiderstände mit parallelschaltung berechnen und wie oben
    //   mit seiner Leistung ausgeben (Zeile "  parallel: ...").

    // TODO Teil A5: Fehlerfall: parallelschaltung(r, 0.0) aufrufen.
    //   Liefert die Funktion den Fehlerwert (Ergebnis kleiner als 0),
    //   die Zeile "  parallel mit 0 Ohm: Vorbedingung verletzt (-1.0)"
    //   ausgeben, den Wert in Klammern mit %.1f.

    return 0;
}
