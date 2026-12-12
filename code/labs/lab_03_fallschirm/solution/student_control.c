#include <stdio.h>
#include "mars_lander.h"

// Labor 3: Der Fallschirm – Referenzlösung (Teile B bis E; Teil A ist das
// eigenständige Programm bodenkontakt.c)

// Teil C: Flugzeit seit dem Start in s. Außerhalb jeder Funktion angelegt,
// existiert die Variable während des ganzen Programmlaufs und behält ihren
// Wert zwischen den Aufrufen.
double flugzeit = 0.0;

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    (void)x;
    (void)hs;

    double boden_y = 100.0;    // Höhe der Landezone in m
    double abstand = y - boden_y;
    int reserve = 100;         // Reservegrenze in l

    // Zweipunktregler mit Hysterese: Vollgas unter der Einschaltschwelle
    // -30 m/s, Schub aus über der Ausschaltschwelle -20 m/s. Dazwischen
    // keine Zuweisung: *out_power behält den zuletzt gültigen Stellwert.
    // Schub nur, solange Treibstoff vorhanden ist.
    if (vs < -30.0 && fuel > 0) {
        *out_power = 5;
    } else if (vs > -20.0 || fuel <= 0) {
        *out_power = 0;
    }
    *out_angle = 0;

    printf("t = %5.1f s | H = %7.1f m | Abstand = %7.1f m"
           " | V = %7.1f m/s | Schub = %d",
           flugzeit, y, abstand, vs, *out_power);
    if (fuel < reserve) {
        printf(" | RESERVE");
    }
    printf("\n");

    flugzeit = flugzeit + SCHRITTWEITE;   // nächster Aufruf 0,1 s später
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
