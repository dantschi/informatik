#include <stdio.h>
#include "mars_lander.h"
#include "lander_physik.h"    // Labor 5: Schnittstelle des Physikmoduls

// --- HIER PROGRAMMIEREN SIE ---
// Labor 7: Sanftes Aufsetzen
// Diese Datei ist der Aufholstand: der Pflichtstand von Labor 6 (Teile B
// und C) mit den TODOs für Labor 7. Haben Sie Labor 6 vollständig
// bearbeitet, arbeiten Sie stattdessen mit Ihrer eigenen student_control.c
// weiter (Laborblatt, Vorbereitung). Die Aufgaben stehen im Laborblatt:
// Teil A ist ein eigenes Programm (adc.c), Teil B betrifft die Funktion
// finde_landezone in lander_physik.c und student_init() in dieser Datei,
// Teil C die Schubrampe und den Regler in dieser Datei. Übersetzen wie in
// Labor 5 und 6:
//   gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c lander_physik.c -o lander -lm
// Starten mit
//   ./lander --ohne-animation
//   ./lander --ohne-animation --szenario 4

// Labor 3, Teil C: Flugzeit seit dem Start in s. Außerhalb jeder Funktion angelegt,
// existiert die Variable während des ganzen Programmlaufs und behält ihren
// Wert zwischen den Aufrufen.
double flugzeit = 0.0;

// Labor 6, Teil B: die gewählte Landezone. Außerhalb jeder Funktion
// angelegt wie flugzeit, damit die Steuerung sie in späteren Laboren auch
// im Flug verwenden kann; gesetzt in student_init().
int zone_gefunden = 0;         // 1, wenn es eine Landezone gibt, sonst 0
double zone_links = 0.0;       // linke Grenze der Landezone in m
double zone_rechts = 0.0;      // rechte Grenze der Landezone in m
double zone_hoehe = 0.0;       // Höhe der Landezone in m

// TODO Teil C: hier die Variable zielstufe anlegen (Laborblatt, Teil C).

// Labor 7, Teil C: Schubrampe.
// Führt die Schubstufe, auf die stufe zeigt, um höchstens eine Stufe an
// die Zielstufe heran.
// Ein- und Ausgabe: *stufe  aktuelle Schubstufe; die Funktion liest sie
//                           und schreibt die neue Stufe dorthin zurück
// Eingabe:          ziel    gewünschte Schubstufe 0 bis 5
// Ergebnis:     *stufe ist um 1 größer, wenn es kleiner als ziel war, um
//               1 kleiner, wenn es größer als ziel war, sonst unverändert.
// Vorbedingung: stufe zeigt auf eine int-Variable, die der Aufrufer mit
//               der aktuellen Stufe vorbelegt hat; bei out_power tut das
//               die Engine (nicht geprüft)
// Platzhalter: lässt sich übersetzen, ändert aber nichts.
void schubrampe(int *stufe, int ziel) {
    (void)stufe;
    (void)ziel;
    // TODO Teil C: *stufe um höchstens 1 an ziel heranführen
}

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    (void)hs;

    // Labor 6, Teil C: Abstand über dem Gelände unter der Sonde statt über
    // der festen Höhe der Landezone
    double abstand = y - gelaende_hoehe(terrain, terrain_points, x);   // in m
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
    // TODO Teil C: Der Regler wählt nur noch die Zielstufe (zielstufe
    //              statt *out_power); danach führt schubrampe() die Stufe
    //              in *out_power höchstens eine Stufe weit dorthin.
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
    (void)hs;

    // Labor 4, Teil B: Anfangszustand des Flugs. Die Initialisierung bei der
    // Definition geschieht nur einmal beim Programmstart, der Flug
    // beginnt dagegen mit diesem Aufruf.
    flugzeit = 0.0;
    // TODO Teil C: Anfangszustand der Zielstufe setzen.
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
    // Engine, bis der Boden erreicht oder unterschritten ist (Labor 6,
    // Teil C: Geländehöhe unter dem Startpunkt statt fester Höhe).
    double g = SCHWERKRAFT_MARS;       // Fallbeschleunigung in m/s^2
    double boden = gelaende_hoehe(terrain, terrain_points, x);   // in m
    double h = y;                      // Höhe in m
    double vy = vs;                    // Vertikalgeschwindigkeit in m/s,
                                       // positiv nach oben (wie vs)
    double t = 0.0;                    // Fallzeit in s
    while (h - boden > 0.0) {
        vy = vy - g * dt;              // erst die Geschwindigkeit,
        h = h + vy * dt;               // dann die Höhe mit dem neuen vy
        t = t + dt;
    }
    printf("  Freier Fall bis zum Boden: %.1f s, Aufprall mit %.1f m/s\n",
           t, 0.0 - vy);

    // --- GELÄNDEANALYSE (Labor 6, Teil B) ---
    // Ebene Abschnitte suchen: benachbarte Geländepunkte mit gleicher Höhe.
    // Jeder Abschnitt verbindet zwei Punkte; es gibt also höchstens
    // terrain_points - 1 <= GELAENDE_MAX - 1 Abschnitte, die Arrays reichen.
    double eben_links[GELAENDE_MAX];   // linke Grenze je Abschnitt in m
    double eben_rechts[GELAENDE_MAX];  // rechte Grenze je Abschnitt in m
    double eben_hoehe[GELAENDE_MAX];   // Höhe je Abschnitt in m
    int anzahl = 0;                    // Anzahl der gefundenen Abschnitte

    // Punkt k wird mit Punkt k + 1 verglichen. Der letzte gültige Index ist
    // terrain_points - 1, deshalb läuft k nur bis terrain_points - 2.
    // Der Vergleich mit == ist hier zulässig: Die Höhen sind ganze Meter,
    // als double exakt dargestellt und unverändert aus der Engine kopiert.
    for (int k = 0; k < terrain_points - 1; k++) {
        if (terrain[k].y == terrain[k + 1].y) {
            eben_links[anzahl] = terrain[k].x;
            eben_rechts[anzahl] = terrain[k + 1].x;
            eben_hoehe[anzahl] = terrain[k].y;
            anzahl++;
        }
    }

    printf("Gelaendeanalyse: %d Punkte, ebene Abschnitte: %d\n",
           terrain_points, anzahl);
    for (int k = 0; k < anzahl; k++) {
        double breite = eben_rechts[k] - eben_links[k];   // in m
        printf("  %4.0f ... %4.0f m in %4.0f m Hoehe, %4.0f m breit",
               eben_links[k], eben_rechts[k], eben_hoehe[k], breite);
        if (breite < LANDEZONE_MIN_BREITE) {
            printf(", zu schmal");
        }
        printf("\n");
    }

    // Breitesten Abschnitt wählen (Maximum mit Index wie in Teil A); er ist
    // die Landezone, wenn er mindestens LANDEZONE_MIN_BREITE breit ist.
    // Ohne ebenen Abschnitt gibt es keinen Index 0, deshalb anzahl > 0.
    // TODO Teil B: Diesen Block bis vor "char status" durch einen Aufruf
    //              von finde_landezone ersetzen (Laborblatt, Teil B).
    zone_gefunden = 0;
    if (anzahl > 0) {
        int b = 0;                     // Index des breitesten Abschnitts
        for (int k = 1; k < anzahl; k++) {
            if (eben_rechts[k] - eben_links[k]
                > eben_rechts[b] - eben_links[b]) {
                b = k;
            }
        }
        if (eben_rechts[b] - eben_links[b] >= LANDEZONE_MIN_BREITE) {
            zone_gefunden = 1;
            zone_links = eben_links[b];
            zone_rechts = eben_rechts[b];
            zone_hoehe = eben_hoehe[b];
        }
    }

    // Statustext: höchstens "Landezone 7000-7000 m, Hoehe 3000 m",
    // also 35 Zeichen und das Nullzeichen.
    char status[36] = "keine Landezone";
    if (zone_gefunden) {
        snprintf(status, sizeof status, "Landezone %.0f-%.0f m, Hoehe %.0f m",
                 zone_links, zone_rechts, zone_hoehe);
    }
    printf("%s\n", status);
}

// --- ERST IN SPÄTEREN LABOREN ---
// Die Engine ruft student_finish() einmal nach dem Flug auf. Die Funktion
// bleibt vorerst leer, darf aber nicht gelöscht werden, sonst meldet der
// Linker "undefined reference". student_finish() nutzen Sie ab Labor 8.

void student_finish(int ergebnis) {
    (void)ergebnis;
}
