#include <stdio.h>
#include "mars_lander.h"
// TODO Teil B: die Schnittstelle des neuen Moduls einbinden:
//              #include "lander_physik.h"

// --- HIER PROGRAMMIEREN SIE ---
// Labor 5: Refactoring – Der Flugcomputer
// Diese Datei ist der Aufholstand: der Pflichtstand von Labor 4 (Teile B bis
// D) mit den TODOs für Labor 5. Haben Sie Labor 4 vollständig bearbeitet,
// arbeiten Sie stattdessen mit Ihrer eigenen student_control.c weiter
// (Laborblatt, Vorbereitung). Die Aufgaben stehen im Laborblatt: Teil A ist
// ein eigenes Programm (heizung.c, widerstand.c), Teil B betrifft vor allem
// lander_physik.c, die Teile B bis D diese Datei. Ab Teil B steht
// lander_physik.c zusätzlich im Übersetzungsbefehl. Starten Sie mit
//   ./lander --ohne-animation

// Labor 3, Teil C: Flugzeit seit dem Start in s. Außerhalb jeder Funktion angelegt,
// existiert die Variable während des ganzen Programmlaufs und behält ihren
// Wert zwischen den Aufrufen.
double flugzeit = 0.0;

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    (void)x;
    (void)hs;

    // TODO Teil C: abstand mit abstand_ueber_grund(y) berechnen und
    //              boden_y löschen.
    double boden_y = 100.0;    // Höhe der Landezone in m
    double abstand = y - boden_y;
    int reserve = 100;         // Reservegrenze in l

    // TODO Teil D: vor dem Zweipunktregler den freien Fall bis zum
    //              Bremspunkt ergänzen (Regeltabelle im Laborblatt).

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
// Startzustand auf. Die Prognose rechnet mit eigenen Schleifen voraus, was
// bei Vollgas bzw. ganz ohne Schub geschähe; der Flug selbst beginnt erst
// danach.

void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x;
    (void)hs;

    // Labor 4, Teil B: Anfangszustand des Flugs. Die Initialisierung bei der
    // Definition geschieht nur einmal beim Programmstart, der Flug
    // beginnt dagegen mit diesem Aufruf.
    flugzeit = 0.0;
    printf("Vorflugprognose: H = %.1f m | V = %.1f m/s | Treibstoff = %d l\n",
           y, vs, fuel);

    double dt = SCHRITTWEITE;          // Schrittweite in s
    double verbrauch = 5.0 * dt;       // Vollgas: 5 l/s, also 0,5 l je Schritt

    // Labor 4, Teil B: Reicht der Treibstoff für 10 s Vollgas, also 100
    // Schritte? Ein Schritt ist möglich, wenn vorher mindestens 0,5 l im
    // Tank sind.
    double rest = fuel;                // Resttreibstoff in l
    int i;
    for (i = 0; i < 100; i++) {
        if (rest < verbrauch) {
            break;                     // Tank leer vor Ablauf der 10 s
        }
        rest = rest - verbrauch;
    }
    if (i == 100) {
        printf("  10 s Vollgas: reicht\n");
    } else {
        printf("  10 s Vollgas: reicht nicht, leer nach %.1f s\n", i * dt);
    }

    // Labor 4, Teil C: Brenndauer bei Vollgas. Abnehmende Größe: die Zahl
    // der noch möglichen Schritte 2 * rest sinkt je Durchlauf um 1.
    rest = fuel;
    int schritte = 0;
    while (rest >= verbrauch) {
        rest = rest - verbrauch;
        schritte++;
    }
    printf("  Brenndauer bei Vollgas: %.1f s\n", schritte * dt);

    // Labor 4, Teil D: freier Fall ohne Schub im Schrittverfahren der
    // Engine, bis die Höhe der Landezone erreicht oder unterschritten ist.
    // TODO Teil C: die Bedingung der Schleife mit abstand_ueber_grund(h)
    //              formulieren und boden_y löschen.
    double g = SCHWERKRAFT_MARS;       // Fallbeschleunigung in m/s^2
    double boden_y = 100.0;            // Höhe der Landezone in m
    double h = y;                      // Höhe in m
    double vy = vs;                    // Vertikalgeschwindigkeit in m/s,
                                       // positiv nach oben (wie vs)
    double t = 0.0;                    // Fallzeit in s
    while (h > boden_y) {
        vy = vy - g * dt;              // erst die Geschwindigkeit,
        h = h + vy * dt;               // dann die Höhe mit dem neuen vy
        t = t + dt;
    }
    printf("  Freier Fall bis zum Boden: %.1f s, Aufprall mit %.1f m/s\n",
           t, 0.0 - vy);
}

// --- ERST IN SPÄTEREN LABOREN ---
// Die Engine ruft student_finish() einmal nach dem Flug auf. Die Funktion
// bleibt vorerst leer, darf aber nicht gelöscht werden, sonst meldet der
// Linker "undefined reference". student_finish() nutzen Sie ab Labor 8.

void student_finish(int ergebnis) {
    (void)ergebnis;
}
