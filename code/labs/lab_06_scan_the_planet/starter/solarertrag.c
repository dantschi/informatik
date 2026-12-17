// solarertrag.c – Labor 6, Teil A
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
    // TODO A2: Zeichen '#' schreiben, höchstens groesse - 1 Stück,
    //   danach das Nullzeichen. Die drei Zeilen unten ersetzen.
    (void)groesse;
    (void)laenge;
    text[0] = '\0';    // vorläufig: leerer String
}

int main(void) {
    // Mittlere Leistung des Moduls in W; Element i gilt für die Stunde ab
    // 6 + i Uhr (Annahme: Modul mit 400 W Nennleistung an einem Sommertag)
    double leistung[] = {18.0, 64.0, 131.0, 205.0, 262.0, 301.0,
                         327.0, 327.0, 296.0, 233.0, 152.0, 71.0};
    int n = sizeof leistung / sizeof leistung[0];   // Anzahl der Werte
    double dauer = 1.0;        // Dauer eines Stundenwerts in h
    char zeile[16];            // Balken: höchstens 15 Zeichen und '\0'

    printf("Solarmodul: %d Stundenwerte ab 6 Uhr\n", n);

    // A2: je Stunde eine Zeile mit Balken, ein Zeichen je volle 25 W
    for (int i = 0; i < n; i++) {
        balken(zeile, sizeof zeile, (int)(leistung[i] / 25.0));
        printf("%2d Uhr %4.0f W |%s\n", 6 + i, leistung[i], zeile);
    }

    // TODO A1: Spitzenstunde (erste Stunde mit der größten Leistung) und
    //   Tagesenergie in Wh mit einer Schleife über alle Werte bestimmen
    //   und in zwei Zeilen ausgeben (Format im Laborblatt).
    (void)dauer;

    // A3: Zusammenfassung als String
    char zusammenfassung[32] = "";   // Größe: Laborblatt, Teil A, Frage c)
    int noetig = 0;                  // Rückgabewert von snprintf
    // TODO A3: den Text mit snprintf in zusammenfassung schreiben und den
    //   Rückgabewert in noetig speichern (Format im Laborblatt).
    printf("%s\n", zusammenfassung);
    printf("  Laenge %d, benoetigt %d, Array %d Elemente\n",
           (int)strlen(zusammenfassung), noetig,
           (int)sizeof zusammenfassung);
    return 0;
}
