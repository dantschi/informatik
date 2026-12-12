#include <stdio.h>
#include "mars_lander.h"

// --- HIER PROGRAMMIEREN SIE ---
// Labor 3: Der Fallschirm
// Diese Datei ist der Aufholstand: der Pflichtstand von Labor 2 (Teile B und
// C) mit den TODOs für Labor 3. Haben Sie Labor 2 vollständig bearbeitet,
// arbeiten Sie stattdessen mit Ihrer eigenen student_control.c weiter
// (Laborblatt, Vorbereitung). Die Aufgaben für diese Datei stehen im
// Laborblatt (Teile B bis E); Teil A ist das eigenständige Programm
// bodenkontakt.c. Starten Sie mit
//   ./lander --ohne-animation

// TODO Teil C: Variable flugzeit hier anlegen, außerhalb jeder Funktion.

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    (void)x;
    (void)hs;
    (void)fuel;

    double g = 3.711;          // Fallbeschleunigung Mars in m/s^2
    double boden_y = 100.0;    // Höhe der Landezone in m
    double abstand = y - boden_y;
    double t = (0.0 - vs) / g; // Flugzeit im freien Fall ab vs = 0

    // TODO Teil B: Zweipunktregler. Er ersetzt die Zeile *out_power = 0
    //              unten und steht hier, vor der Ausgabe, damit die
    //              Telemetrie den neuen Stellwert zeigt.
    // TODO Teil D: Hysterese mit Einschalt- und Ausschaltschwelle.
    // TODO Teil E: Reservegrenze anlegen; Schub nur mit Treibstoff.

    // TODO Teil B: Telemetriezeile hinten um den Schub erweitern.
    // TODO Teil C: flugzeit statt t ausgeben und nach der Ausgabe erhöhen;
    //              g und t entfernen.
    // TODO Teil E: unterhalb der Reservegrenze RESERVE anhängen.
    printf("t = %5.1f s | H = %7.1f m | Abstand = %7.1f m"
           " | V = %7.1f m/s\n", t, y, abstand, vs);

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
