#include <stdio.h>
#include "mars_lander.h"

// --- HIER PROGRAMMIEREN SIE ---
// Labor 1:
// 1. Teil B: Übersetzen Sie das Programm und sehen Sie zu, wie die Sonde abstürzt.
// 2. TODO Teil C: Setzen Sie unten den Schub auf Vollgas (Schubstufe 5).
//    HINWEIS: *out_power ist ein Zeiger. Um den Wert zu setzen, schreiben Sie:
//             *out_power = 5;  (mit dem Stern davor!)
//    Was der Stern genau bedeutet, lernen Sie in Termin 7.
// 3. Übersetzen Sie neu und starten Sie das Programm. Was passiert jetzt?

void student_control_logic(double x, double y, double hs, double vs, int fuel, int *out_power, int *out_angle) {
    // Diese Eingaben verwenden Sie erst in späteren Laboren. (void) teilt dem
    // Compiler mit, dass sie absichtlich noch nicht genutzt werden; sonst meldet
    // -Wextra "unused parameter". Löschen Sie eine Zeile, sobald Sie die Größe nutzen.
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;

    *out_power = 0;   // TODO Teil C
    *out_angle = 0;
}

// --- ERST IN SPÄTEREN LABOREN ---
// Die Engine ruft diese beiden Funktionen einmal vor und einmal nach dem Flug
// auf. Sie bleiben vorerst leer, dürfen aber nicht gelöscht werden, sonst
// meldet der Linker "undefined reference". student_init() nutzen Sie in
// Zusatzaufgabe Level 4 und ab Labor 4, student_finish() ab Labor 8.

void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;
}

void student_finish(int ergebnis) {
    (void)ergebnis;
}
