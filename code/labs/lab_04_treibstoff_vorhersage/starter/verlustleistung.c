// verlustleistung.c – Labor 4, Teil A
// Liest einen Widerstandswert ein, gibt Strom und Verlustleistung für die
// Spannungen 0 bis 12 V aus und sucht, ab welcher Spannung die
// Belastbarkeit des Widerstands überschritten wird.
//
// Übersetzen und starten (Windows: .\verlustleistung.exe):
//   gcc -std=c17 -Wall -Wextra verlustleistung.c -o verlustleistung
//   ./verlustleistung
#include <stdio.h>

int main(void) {
    int r = 0;              // Widerstand in Ohm
    int gelesen = 0;        // Rückgabewert von scanf
    double p_max = 0.25;    // Belastbarkeit in W (Annahme)

    // TODO A1: mit einer do-while-Schleife den Widerstand abfragen:
    //   Aufforderung "Widerstand in Ohm (10 bis 1000): " ausgeben und r
    //   mit scanf einlesen. Wiederholen, solange eine Zahl gelesen wurde,
    //   die außerhalb von 10 bis 1000 liegt. Wurde keine Zahl gelesen:
    //   "Eingabefehler" ausgeben und das Programm mit return 1; beenden.

    // TODO A2: unter dem Tabellenkopf mit einer for-Schleife für
    //   U = 0, 1, ..., 12 V je eine Zeile mit U, dem Strom in mA und der
    //   Leistung in mW ausgeben (Format im Laborblatt).
    printf("  U in V |  I in mA |  P in mW\n");

    // TODO A3: mit einer while-Schleife in Schritten von 0,1 V die
    //   kleinste Spannung suchen, bei der die Leistung größer als p_max
    //   ist, und sie ausgeben: Belastbarkeit ueberschritten ab 5.1 V

    (void)r;         // löschen, sobald r verwendet wird
    (void)gelesen;   // löschen, sobald gelesen verwendet wird
    (void)p_max;     // löschen, sobald p_max verwendet wird
    return 0;
}
