// statusregister.c – Labor 10, Teil A
// Statusregister eines Akku-Ladegeräts: Jedes Bit eines 8-Bit-Werts meldet
// einen Zustand. Das Programm spielt einen Ladevorgang durch, ändert dabei
// einzelne Bits mit Masken und zeigt das Register nach jedem Schritt binär
// und hexadezimal. Vereinfachung: Das Register ist hier eine gewöhnliche
// Variable; in einem echten Ladegerät setzt die Hardware die Bits.
//
// Übersetzen und starten (Windows: .\statusregister.exe):
//   gcc -std=c17 -Wall -Wextra statusregister.c -o statusregister
//   ./statusregister
#include <stdint.h>
#include <stdio.h>

// Bits des Statusregisters (Bit 0 ist das niederwertigste, rechts):
//   Bit 0  NETZ     Netzspannung liegt an
//   Bit 1  LAEDT    Ladestrom fließt
//   Bit 2  VOLL     Akku ist voll
//   Bit 4  LEUCHTE  Kontrollleuchte ist an
//   Bit 7  FEHLER   Fehler erkannt, etwa Übertemperatur
//   Bit 3, 5 und 6 sind nicht belegt.
#define NETZ    (1u << 0)
#define LAEDT   (1u << 1)
// TODO A1: Masken VOLL, LEUCHTE und FEHLER ebenso definieren.

// Gibt den Inhalt eines 8-Bit-Registers binär aus: Bit 7 zuerst, ein
// Leerzeichen zwischen den beiden Vierergruppen, kein Zeilenende.
// Eingabe:      reg  Registerinhalt
void binaer_ausgeben(uint8_t reg) {
    // TODO A2: Schleife über die Bits 7 bis 0; je Bit "1" oder "0"
    //   ausgeben. Danach die beiden folgenden Zeilen löschen.
    (void)reg;
    printf("???? ????");
}

// Gibt eine Zeile mit Text und Registerinhalt aus.
void status_zeigen(const char *text, uint8_t reg) {
    printf("%-22s ", text);                // linksbündig, 22 Zeichen breit
    binaer_ausgeben(reg);
    printf("  0x%02X\n", reg);             // hexadezimal, zwei Stellen
}

// Meldet in einer Zeile, ob das Bit FEHLER im Register gesetzt ist.
// Eingabe:      reg  Registerinhalt
void fehler_melden(uint8_t reg) {
    // TODO A3: Bit FEHLER prüfen: wenn gesetzt,
    //   "Fehlerbit gesetzt: Ladegeraet pruefen" ausgeben, sonst
    //   "Kein Fehler", jeweils mit Zeilenende. Danach die Zeile mit
    //   (void) löschen.
    (void)reg;
}

int main(void) {
    uint8_t status = 0;                    // alle Bits 0
    status_zeigen("Start", status);

    // TODO A4: Unter jedem der folgenden Kommentare die genannten Bits von
    //   status mit Masken ändern; die übrigen Bits bleiben unverändert.
    // NETZ setzen
    status_zeigen("Netz eingesteckt", status);

    // LAEDT setzen
    status_zeigen("Laden beginnt", status);

    // LEUCHTE umschalten
    status_zeigen("Leuchte umgeschaltet", status);

    // LEUCHTE noch einmal umschalten
    status_zeigen("Leuchte umgeschaltet", status);

    // VOLL setzen und LAEDT löschen
    status_zeigen("Akku voll", status);

    // Randfall: Dieselbe Meldung kommt ein zweites Mal.
    // Wieder VOLL setzen und LAEDT löschen (dieselben Anweisungen)
    status_zeigen("Akku voll (nochmals)", status);
    fehler_melden(status);

    // FEHLER setzen
    status_zeigen("Fehler", status);
    fehler_melden(status);
    return 0;
}
