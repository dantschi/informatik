// solarertrag.c – Labor 6, Teil A – Referenzlösung
// Tagesertrag eines Solarmoduls aus Stundenwerten der Leistung:
// Spitzenstunde, Tagesenergie, Balkendiagramm aus Zeichen und eine
// Zusammenfassung als String.
//
// Übersetzen und starten (Windows: .\solarertrag.exe):
//   gcc -std=c17 -Wall -Wextra solarertrag.c -o solarertrag
//   ./solarertrag
#include <stdio.h>
#include <string.h>    // strlen

// Schreibt einen Balken aus Zeichen '#' als String in das Array text.
// Eingaben:     text     char-Array, in das die Funktion schreibt
//               groesse  Anzahl der Elemente von text
//               laenge   gewünschte Anzahl der Zeichen '#'
// Ergebnis:     text enthält laenge Zeichen '#', höchstens aber
//               groesse - 1, und danach das Nullzeichen '\0'.
//               Für laenge <= 0 ist text der leere String.
// Vorbedingung: groesse >= 1 (nicht geprüft)
void balken(char text[], int groesse, int laenge) {
    int i = 0;
    // Grenzprüfung: Das letzte Element text[groesse - 1] bleibt für das
    // Nullzeichen frei.
    while (i < laenge && i < groesse - 1) {
        text[i] = '#';
        i++;
    }
    text[i] = '\0';    // i ist höchstens groesse - 1, also ein gültiger Index
}

int main(void) {
    // Mittlere Leistung des Moduls in W; Element i gilt für die Stunde ab
    // 6 + i Uhr (Annahme: Modul mit 400 W Nennleistung an einem Sommertag)
    double leistung[] = {18.0, 64.0, 131.0, 205.0, 262.0, 301.0,
                         327.0, 327.0, 296.0, 233.0, 152.0, 71.0};
    int n = sizeof leistung / sizeof leistung[0];   // Anzahl der Elemente
    double dauer = 1.0;        // Dauer eines Stundenwerts in h
    char zeile[16];            // Balken: höchstens 15 Zeichen und '\0'

    printf("Solarmodul: %d Stundenwerte ab 6 Uhr\n", n);

    // A2: je Stunde eine Zeile mit Balken, ein Zeichen je volle 25 W
    for (int i = 0; i < n; i++) {
        balken(zeile, sizeof zeile, (int)(leistung[i] / 25.0));
        printf("%2d Uhr %4.0f W |%s\n", 6 + i, leistung[i], zeile);
    }

    // A1: Spitzenstunde (erstes Maximum mit Index) und Tagesenergie
    int i_max = 0;             // Kandidat: Index des bisher größten Werts
    for (int i = 1; i < n; i++) {
        if (leistung[i] > leistung[i_max]) {
            i_max = i;         // nur bei echt größerem Wert: erste Stunde
        }
    }
    double energie = 0.0;      // Tagesenergie in Wh
    for (int i = 0; i < n; i++) {
        energie = energie + leistung[i] * dauer;   // W * h = Wh
    }
    printf("Spitzenstunde: %d Uhr mit %.0f W\n", 6 + i_max, leistung[i_max]);
    printf("Tagesenergie: %.0f Wh\n", energie);

    // A3: Zusammenfassung als String; für die Werte dieses Tages 35 Zeichen
    // und '\0'
    char zusammenfassung[36] = "";
    int noetig = snprintf(zusammenfassung, sizeof zusammenfassung,
                          "Spitze %.0f W um %d Uhr, Tag %.0f Wh",
                          leistung[i_max], 6 + i_max, energie);
    printf("%s\n", zusammenfassung);
    // Kürzung erkennen: Rückgabewert >= Größe des Arrays
    if (noetig >= (int)sizeof zusammenfassung) {
        printf("  gekuerzt: %d von %d Zeichen gespeichert\n",
               (int)strlen(zusammenfassung), noetig);
    }
    return 0;
}
