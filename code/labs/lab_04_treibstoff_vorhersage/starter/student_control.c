#include <stdio.h>
#include "mars_lander.h"

// --- HIER PROGRAMMIEREN SIE ---
// Labor 4: Treibstoff-Vorhersage
// Diese Datei ist der Aufholstand: der Pflichtstand von Labor 3 (Teile A bis
// D) mit den TODOs für Labor 4. Haben Sie Labor 3 vollständig bearbeitet,
// arbeiten Sie stattdessen mit Ihrer eigenen student_control.c weiter
// (Laborblatt, Vorbereitung). Die Aufgaben stehen im Laborblatt: Teil A
// betrifft verlustleistung.c, die Teile B bis D diese Datei; alle
// Ergänzungen gehören in student_init() am Ende der Datei. Starten Sie mit
//   ./lander --ohne-animation

// Labor 3, Teil C: Flugzeit seit dem Start in s. Außerhalb jeder Funktion angelegt,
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

// --- VORFLUGPROGNOSE (Labor 4) ---
// Die Engine ruft student_init() genau einmal vor dem ersten Schritt mit dem
// Startzustand auf. Hier entsteht heute Ihre Vorflugprognose.

void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;

    // TODO Teil B: flugzeit auf 0.0 setzen (ohne "double" davor) und die
    //              Kopfzeile der Prognose mit dem Startzustand ausgeben;
    //              dann dt, verbrauch und rest anlegen und mit einer
    //              for-Schleife über 100 Schritte prüfen, ob 10 s Vollgas
    //              reichen.
    // TODO Teil C: mit einer while-Schleife die Brenndauer bei Vollgas
    //              zählen.
    // TODO Teil D: mit einer while-Schleife den freien Fall bis zur
    //              Landezone vorausrechnen.
}

// --- ERST IN SPÄTEREN LABOREN ---
// Die Engine ruft student_finish() einmal nach dem Flug auf. Die Funktion
// bleibt vorerst leer, darf aber nicht gelöscht werden, sonst meldet der
// Linker "undefined reference". student_finish() nutzen Sie ab Labor 8.

void student_finish(int ergebnis) {
    (void)ergebnis;
}
