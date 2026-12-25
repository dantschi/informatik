// adc.c – Labor 7, Teil A – Referenzlösung
// Rohwerte eines 10-Bit-Analog-Digital-Umsetzers in Spannung und Anteil am
// Messbereich umrechnen. Die Funktion liefert zwei Ergebnisse über
// Ausgabeparameter und meldet mit dem Rückgabewert, ob der Rohwert gültig
// war.
//
// Übersetzen und starten (Windows: .\adc.exe):
//   gcc -std=c17 -Wall -Wextra adc.c -o adc
//   ./adc
#include <stdio.h>

#define STUFEN 1024    // 10 Bit: 2^10 Rohwerte, 0 bis 1023
#define U_REF 4.096    // Referenzspannung in V (Annahme)

// Rechnet einen Rohwert in Spannung und Anteil am Messbereich um.
// Eingabe:      roh       Rohwert des Umsetzers
// Ausgaben:     *spannung Spannung in V: roh * U_REF / STUFEN
//               *prozent  Anteil am Messbereich in %: roh * 100.0 / STUFEN
// Rückgabe:     1, wenn 0 <= roh <= STUFEN - 1 (gültiger Rohwert);
//               sonst 0, und *spannung und *prozent bleiben unverändert.
// Vorbedingung: spannung und prozent zeigen auf double-Variablen des
//               Aufrufers (nicht geprüft)
int adc_umrechnen(int roh, double *spannung, double *prozent) {
    if (roh < 0 || roh > STUFEN - 1) {
        return 0;                  // ungültig: nichts schreiben
    }
    *spannung = roh * U_REF / STUFEN;        // in V
    *prozent = roh * 100.0 / STUFEN;         // in %; 100.0, nicht 100
    return 1;
}

// Gibt die Adresse aus, die im Parameter p steht, und die Adresse des
// Parameters p selbst.
void zeige_adresse(double *p) {
    printf("zeige_adresse: p         = %p\n", (void *)p);
    printf("zeige_adresse: &p        = %p\n", (void *)&p);
}

int main(void) {
    // Testwerte: gewöhnliche Werte und die Ränder des Messbereichs
    int rohwerte[] = {512, 1023, 1024, 0, -1, 300};
    int n = sizeof rohwerte / sizeof rohwerte[0];
    double spannung = 0.0;     // zuletzt gültige Spannung in V
    double prozent = 0.0;      // zuletzt gültiger Anteil in %

    printf("ADC: %d Stufen, U_ref = %.3f V, Stufenbreite %.1f mV\n",
           STUFEN, U_REF, 1000.0 * U_REF / STUFEN);

    // A2: je Testwert umrechnen; die Funktion schreibt über die Adressen
    // in spannung und prozent
    for (int i = 0; i < n; i++) {
        int ok = adc_umrechnen(rohwerte[i], &spannung, &prozent);
        if (ok) {
            printf("Rohwert %5d: %5.3f V, %5.1f %%\n",
                   rohwerte[i], spannung, prozent);
        } else {
            printf("Rohwert %5d: ungueltig, Anzeige bleibt %5.3f V\n",
                   rohwerte[i], spannung);
        }
    }

    // A3: Wo liegt spannung? Die Funktion erhält eine Kopie dieser Adresse.
    printf("main:          &spannung = %p\n", (void *)&spannung);
    zeige_adresse(&spannung);
    return 0;
}
