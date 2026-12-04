#include <stdio.h>
#include "mars_lander.h"

// --- HIER PROGRAMMIEREN SIE ---
// Labor 2: Der freie Fall
// Die Sonde fällt ohne Schub. Ihre Steuerung gibt in jedem Simulationsschritt
// (alle 0,1 s) eine Telemetriezeile aus. Starten Sie mit
//   ./lander --ohne-animation
// Die Aufgaben stehen im Laborblatt (Teile A bis C).

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    // (void) markiert Eingaben, die noch nicht genutzt werden (siehe Labor 1).
    // Löschen Sie eine Zeile, sobald Sie die Größe verwenden.
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;

    // TODO Teil B: Variablen g, boden_y, abstand und t anlegen. Sie stehen
    //              hier, oberhalb der Ausgabe, weil eine Variable vor ihrer
    //              Verwendung deklariert sein muss.

    // TODO Teil A: Telemetriezeile mit Höhe y und Geschwindigkeit vs ausgeben.
    //              In Teil B um Flugzeit t und Abstand erweitern.

    *out_power = 0;   // freier Fall: kein Schub
    *out_angle = 0;
}

// --- ERST IN SPÄTEREN LABOREN ---
// Die Engine ruft diese beiden Funktionen einmal vor und einmal nach dem Flug
// auf. Sie bleiben vorerst leer, dürfen aber nicht gelöscht werden, sonst
// meldet der Linker "undefined reference". student_init() nutzen Sie ab
// Labor 4, student_finish() ab Labor 8.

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
