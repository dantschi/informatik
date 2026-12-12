// bodenkontakt.c – Labor 3, Teil A
// Aufsetzerkennung: Aus der Höhe über Grund und den Kontaktsensoren der
// beiden Landebeine bestimmt das Programm den Status der Landung und ob
// das Triebwerk abgeschaltet werden darf. Die Messwerte geben Sie über
// die Tastatur in einer Zeile ein, etwa: 0.4 1 1
//
// Übersetzen und starten (Windows: .\bodenkontakt.exe):
//   gcc -std=c17 -Wall -Wextra bodenkontakt.c -o bodenkontakt
//   ./bodenkontakt
#include <stdio.h>

int main(void) {
    double hoehe = 0.0;   // Höhe über Grund (Radar) in m
    int links = 0;        // Sensor linkes Bein: 1 = Kontakt, 0 = keiner
    int rechts = 0;       // Sensor rechtes Bein: 1 = Kontakt, 0 = keiner
    int status = -1;      // 0 Sinkflug, 1 Endanflug, 2 Kontakt unbestätigt,
                          // 3 aufgesetzt; -1 = noch nicht bestimmt

    printf("Hoehe in m, Sensor links, Sensor rechts: ");

    // TODO A1: Die Bedingung erkennt bisher nur, ob drei Werte gelesen
    //   wurden. Ergänzen Sie sie: Auch eine negative Höhe und ein
    //   Sensorwert, der weder 0 noch 1 ist, sind Eingabefehler. Es bleibt
    //   bei einer einzigen Bedingung.
    if (scanf("%lf %d %d", &hoehe, &links, &rechts) != 3) {
        printf("Eingabefehler\n");
        return 1;
    }

    // TODO A2: status mit einer else-if-Kette bestimmen (Tabelle im
    //   Laborblatt, Teil A).

    // TODO A3: status mit printf und einer switch-Anweisung ausgeben,
    //   etwa: Status 3: Aufgesetzt, Triebwerk aus

    (void)status;   // löschen, sobald status verwendet wird
    return 0;
}
