#include <stdio.h>
#include "mars_lander.h"
#include "lander_physik.h"    // Labor 5: Schnittstelle des Physikmoduls

// --- HIER PROGRAMMIEREN SIE ---
// Labor 6: Scan the Planet
// Diese Datei ist der Aufholstand: der Pflichtstand von Labor 5 (Teile B bis
// D) mit den TODOs für Labor 6. Haben Sie Labor 5 vollständig bearbeitet,
// arbeiten Sie stattdessen mit Ihrer eigenen student_control.c weiter
// (Laborblatt, Vorbereitung). Die Aufgaben stehen im Laborblatt: Teil A ist
// ein eigenes Programm (solarertrag.c), Teil B betrifft student_init() in
// dieser Datei, Teil C die Funktion gelaende_hoehe in lander_physik.c und
// den Abstand in dieser Datei. Übersetzen wie in Labor 5:
//   gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
// Starten mit
//   ./lander --ohne-animation
//   ./lander --ohne-animation --szenario 4

// Labor 3, Teil C: Flugzeit seit dem Start in s. Außerhalb jeder Funktion angelegt,
// existiert die Variable während des ganzen Programmlaufs und behält ihren
// Wert zwischen den Aufrufen.
double flugzeit = 0.0;

// TODO Teil B: hier die vier Variablen der Landezone anlegen
//              (zone_gefunden, zone_links, zone_rechts, zone_hoehe).

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    (void)x;
    (void)hs;

    // TODO Teil C: Abstand über dem Gelände unter der Sonde mit
    //              gelaende_hoehe(terrain, terrain_points, x) berechnen.
    double abstand = abstand_ueber_grund(y);   // über der Landezone in m
    int reserve = 100;            // Reservegrenze in l
    double sicherheit = 100.0;    // Sicherheitsabstand in m
    double v = 0.0 - vs;          // Sinkgeschwindigkeit in m/s, positiv
                                  // nach unten

    // Labor 5, Teil D: freier Fall bis zum Bremspunkt. v >= 0.0 steht
    // vorn, damit bremsweg() nur mit erfüllter Vorbedingung aufgerufen
    // wird (Kurzschlussauswertung). Ab dem Bremspunkt regelt der
    // Zweipunktregler mit Hysterese aus Labor 3: Vollgas unter -30 m/s,
    // Schub aus über -20 m/s, dazwischen keine Zuweisung (*out_power
    // behält den Stellwert); Schub nur, solange Treibstoff vorhanden ist.
    if (v >= 0.0 && abstand > bremsweg(v, 5) + sicherheit) {
        *out_power = 0;
    } else if (vs < -30.0 && fuel > 0) {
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
    // Engine, bis die Höhe der Landezone erreicht oder unterschritten ist
    // (Labor 5, Teil C: mit abstand_ueber_grund).
    // TODO Teil C: bis zur Geländehöhe unter dem Startpunkt x rechnen.
    double g = SCHWERKRAFT_MARS;       // Fallbeschleunigung in m/s^2
    double h = y;                      // Höhe in m
    double vy = vs;                    // Vertikalgeschwindigkeit in m/s,
                                       // positiv nach oben (wie vs)
    double t = 0.0;                    // Fallzeit in s
    while (abstand_ueber_grund(h) > 0.0) {
        vy = vy - g * dt;              // erst die Geschwindigkeit,
        h = h + vy * dt;               // dann die Höhe mit dem neuen vy
        t = t + dt;
    }
    printf("  Freier Fall bis zum Boden: %.1f s, Aufprall mit %.1f m/s\n",
           t, 0.0 - vy);

    // --- GELÄNDEANALYSE (Labor 6, Teil B) ---
    // TODO Teil B1: Kontrollausgabe aller Geländepunkte terrain[0] bis
    //               terrain[terrain_points - 1] (danach wieder löschen).
    // TODO Teil B2: ebene Abschnitte in drei Arrays speichern und ausgeben.
    // TODO Teil B3: breitesten Abschnitt als Landezone wählen, mit
    //               LANDEZONE_MIN_BREITE vergleichen, Statustext mit
    //               snprintf zusammensetzen und ausgeben.
}

// --- ERST IN SPÄTEREN LABOREN ---
// Die Engine ruft student_finish() einmal nach dem Flug auf. Die Funktion
// bleibt vorerst leer, darf aber nicht gelöscht werden, sonst meldet der
// Linker "undefined reference". student_finish() nutzen Sie ab Labor 8.

void student_finish(int ergebnis) {
    (void)ergebnis;
}
