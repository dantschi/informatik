// verlustleistung.c – Labor 4, Teil A (Referenzlösung)
// Liest einen Widerstandswert ein, gibt Strom und Verlustleistung für die
// Spannungen 0 bis 12 V aus und sucht, ab welcher Spannung die
// Belastbarkeit des Widerstands überschritten wird.
#include <stdio.h>

int main(void) {
    int r = 0;              // Widerstand in Ohm
    int gelesen = 0;        // Rückgabewert von scanf
    double p_max = 0.25;    // Belastbarkeit in W (Annahme)

    // A1: fragen, solange eine Zahl außerhalb von 10 bis 1000 gelesen
    // wurde; mindestens eine Abfrage ist immer nötig.
    do {
        printf("Widerstand in Ohm (10 bis 1000): ");
        gelesen = scanf("%d", &r);
    } while (gelesen == 1 && (r < 10 || r > 1000));
    if (gelesen != 1) {
        printf("Eingabefehler\n");
        return 1;
    }

    // A2: feste Anzahl von Zeilen: Zählschleife über U = 0, 1, ..., 12 V
    printf("  U in V |  I in mA |  P in mW\n");
    for (int u = 0; u <= 12; u++) {
        double strom = 1000.0 * u / r;          // Strom in mA
        double leistung = 1000.0 * u * u / r;   // Leistung in mW
        printf("  %6d | %8.1f | %8.1f\n", u, strom, leistung);
    }

    // A3: Anzahl der Schritte vorab unbekannt: in Schritten von 0,1 V
    // weiterzählen, solange die Leistung zulässig ist
    int zehntel = 0;        // Spannung in Schritten von 0,1 V
    double spannung = 0.0;  // Spannung in V
    while (spannung * spannung / r <= p_max) {
        zehntel++;
        spannung = zehntel / 10.0;
    }
    printf("Belastbarkeit ueberschritten ab %.1f V\n", spannung);
    return 0;
}
