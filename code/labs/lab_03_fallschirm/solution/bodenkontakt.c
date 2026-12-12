// bodenkontakt.c – Labor 3, Teil A (Referenzlösung)
// Aufsetzerkennung: Aus der Höhe über Grund und den Kontaktsensoren der
// beiden Landebeine bestimmt das Programm den Status der Landung und ob
// das Triebwerk abgeschaltet werden darf.
#include <stdio.h>

int main(void) {
    double hoehe = 0.0;   // Höhe über Grund (Radar) in m
    int links = 0;        // Sensor linkes Bein: 1 = Kontakt, 0 = keiner
    int rechts = 0;       // Sensor rechtes Bein: 1 = Kontakt, 0 = keiner
    int status = -1;      // 0 Sinkflug, 1 Endanflug, 2 Kontakt unbestätigt,
                          // 3 aufgesetzt; -1 = noch nicht bestimmt

    printf("Hoehe in m, Sensor links, Sensor rechts: ");

    // Eine Bedingung: scanf steht links, die Vergleiche werden nur nach
    // erfolgreichem Lesen ausgewertet (Kurzschlussauswertung).
    if (scanf("%lf %d %d", &hoehe, &links, &rechts) != 3 || hoehe < 0.0
        || links < 0 || links > 1 || rechts < 0 || rechts > 1) {
        printf("Eingabefehler\n");
        return 1;
    }

    // Von der engsten zur weitesten Bedingung prüfen
    if (links == 1 && rechts == 1 && hoehe < 1.0) {
        status = 3;   // beide Beine stehen: Triebwerk aus
    } else if (links == 1 || rechts == 1) {
        status = 2;   // Kontakt gemeldet, aber nicht bestätigt
    } else if (hoehe < 50.0) {
        status = 1;   // Endanflug ohne Bodenkontakt
    } else {
        status = 0;   // Sinkflug
    }

    printf("Status %d: ", status);
    switch (status) {
    case 0:
        printf("Sinkflug\n");
        break;
    case 1:
        printf("Endanflug\n");
        break;
    case 2:
        printf("Kontakt unbestaetigt, Triebwerk bleibt an\n");
        break;
    case 3:
        printf("Aufgesetzt, Triebwerk aus\n");
        break;
    default:
        printf("unbekannt\n");
        break;
    }
    return 0;
}
