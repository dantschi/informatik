// bauteile.c – Labor 8, Teil A (Referenzlösung)
// Stückliste der Sensorplatine einer Sonde. Jedes Bauteil ist eine
// Struktur, seine Art ein Aufzählungstyp. Eine Funktion gibt ein Bauteil
// über einen const-Zeiger aus, eine zweite ändert es über einen Zeiger.
//
// Übersetzen und starten (Windows: .\bauteile.exe):
//   gcc -std=c17 -Wall -Wextra bauteile.c -o bauteile
//   ./bauteile
#include <stdio.h>

// Art eines Bauteils. Die Konstanten haben die Werte 0, 1 und 2.
typedef enum { WIDERSTAND, KONDENSATOR, SPULE } Bauart;

// Ein Bauteil der Stückliste
typedef struct {
    char bezeichnung[8];   // Kennzeichen auf der Platine, etwa "R1"
    Bauart art;            // Widerstand, Kondensator oder Spule
    double nennwert;       // Widerstand in Ohm, Kapazität in nF,
                           // Induktivität in uH
    double toleranz;       // zulässige Abweichung vom Nennwert in %
} Bauteil;

// Gibt ein Bauteil als Zeile der Stückliste aus: Kennzeichen, Art,
// Nennwert mit Einheit, Toleranz und den Bereich vom kleinsten bis zum
// größten zulässigen Wert.
// Eingabe:      *b  Bauteil; die Funktion liest es nur (const-Zeiger)
// Vorbedingung: b zeigt auf ein Bauteil (nicht geprüft)
void bauteil_ausgeben(const Bauteil *b) {
    const char *art = "unbekannt";   // Text zur Art
    const char *einheit = "?";       // Einheit des Nennwerts
    switch (b->art) {
    case WIDERSTAND:
        art = "Widerstand";
        einheit = "Ohm";
        break;
    case KONDENSATOR:
        art = "Kondensator";
        einheit = "nF";
        break;
    case SPULE:
        art = "Spule";
        einheit = "uH";
        break;
    default:                         // kein Wert von Bauart: Text bleibt
        break;                       // "unbekannt"
    }
    double min = b->nennwert * (1.0 - b->toleranz / 100.0);
    double max = b->nennwert * (1.0 + b->toleranz / 100.0);
    printf("%-3s %-11s %7.1f %-3s %4.1f %% %7.1f ... %7.1f\n",
           b->bezeichnung, art, b->nennwert, einheit, b->toleranz, min, max);
}

// Ersetzt Nennwert und Toleranz eines Bauteils, etwa wenn ein anderer Typ
// eingebaut wird. Kennzeichen und Art bleiben.
// Ausgabe:      b->nennwert, b->toleranz  neue Werte
// Eingaben:     nennwert  neuer Nennwert in der Einheit der Art
//               toleranz  neue Toleranz in %
// Vorbedingung: b zeigt auf ein Bauteil (nicht geprüft)
void bauteil_ersetzen(Bauteil *b, double nennwert, double toleranz) {
    b->nennwert = nennwert;
    b->toleranz = toleranz;
}

int main(void) {
    // Stückliste der Sensorplatine
    Bauteil liste[] = {
        {"R1", WIDERSTAND, 10000.0, 1.0},
        {"R2", WIDERSTAND, 4700.0, 5.0},
        {"C1", KONDENSATOR, 100.0, 10.0},
        {"C2", KONDENSATOR, 4700.0, 20.0},
        {.art = SPULE, .bezeichnung = "L1", .toleranz = 20.0, .nennwert = 22.0},
        {.bezeichnung = "J1"},
    };
    int n = sizeof liste / sizeof liste[0];

    printf("Stueckliste: %d Bauteile, je %zu Byte\n", n, sizeof(Bauteil));
    for (int i = 0; i < n; i++) {
        bauteil_ausgeben(&liste[i]);
    }

    // R2 ist nicht lieferbar; eingebaut wird 5,1 kOhm mit 1 %.
    bauteil_ersetzen(&liste[1], 5100.0, 1.0);
    printf("Nach dem Ersatz:\n");
    bauteil_ausgeben(&liste[1]);
    return 0;
}
