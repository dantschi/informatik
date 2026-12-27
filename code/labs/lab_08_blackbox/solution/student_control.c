#include <stdio.h>
#include "mars_lander.h"
#include "lander_physik.h"    // Labor 5: Schnittstelle des Physikmoduls
#include "steuerung.h"        // Labor 8: Typen und Funktionen der Steuerung

// Labor 8: Telemetrie-Paket und Blackbox – Referenzlösung (Teile B und C;
// das Programm aus Teil A steht in bauteile.c). Grundlage ist der
// Pflichtstand von Labor 7. lander_physik.c ist unverändert.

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

// Labor 7, Teil C: Schaltzustand des Reglers, die Zielstufe 0 oder 5.
// Bisher hielt *out_power den Schaltzustand. Mit der Schubrampe enthält
// *out_power auch Zwischenstufen, deshalb steht die Zielstufe hier.
int zielstufe = 0;

// Labor 8, Teil C: Blackbox. Ringpuffer mit den letzten
// BLACKBOX_PLAETZE Zuständen; außerhalb jeder Funktion angelegt, damit er
// den ganzen Programmlauf lebt und student_finish() ihn ausgeben kann.
Sondenzustand blackbox[BLACKBOX_PLAETZE];
int blackbox_schreib = 0;      // Index, an dem der nächste Zustand landet
int blackbox_anzahl = 0;       // Anzahl gültiger Datensätze, höchstens
                               // BLACKBOX_PLAETZE

// Labor 7, Teil C: Schubrampe (Spezifikation in steuerung.h).
void schubrampe(int *stufe, int ziel) {
    if (*stufe < ziel) {
        *stufe = *stufe + 1;       // eine Stufe hoch
    } else if (*stufe > ziel) {
        *stufe = *stufe - 1;       // eine Stufe herunter
    }
}

// Labor 8, Teil B: Zustand aus den Werten eines Schritts übernehmen
// (Spezifikation in steuerung.h). z zeigt auf die Struktur des
// Aufrufers; jede Zuweisung über z-> ändert dessen Variable.
void zustand_aktualisieren(Sondenzustand *z, double t, double x, double y,
                           double hs, double vs, int fuel) {
    z->t = t;
    z->x = x;
    z->y = y;
    z->hs = hs;
    z->vs = vs;
    z->fuel = fuel;
    // Labor 6, Teil C: Abstand über dem Gelände unter der Sonde
    z->abstand = y - gelaende_hoehe(terrain, terrain_points, x);
}

// Labor 8, Teil B: Telemetriezeile ausgeben (Spezifikation in
// steuerung.h). Über den const-Zeiger darf die Funktion nur lesen.
void telemetrie_ausgeben(const Sondenzustand *z) {
    int reserve = 100;            // Reservegrenze in l
    printf("t = %5.1f s | H = %7.1f m | Abstand = %7.1f m"
           " | V = %7.1f m/s | Schub = %d",
           z->t, z->y, z->abstand, z->vs, z->schub);
    if (z->fuel < reserve) {
        printf(" | RESERVE");
    }
    printf("\n");
}

// Labor 8, Teil C: Zustand in der Blackbox speichern (Spezifikation in
// steuerung.h).
void blackbox_speichern(const Sondenzustand *z) {
    blackbox[blackbox_schreib] = *z;   // kopiert alle Komponenten
    // Schreibindex weiterrücken; nach BLACKBOX_PLAETZE - 1 folgt 0
    blackbox_schreib = (blackbox_schreib + 1) % BLACKBOX_PLAETZE;
    if (blackbox_anzahl < BLACKBOX_PLAETZE) {
        blackbox_anzahl++;             // ist der Puffer voll, bleibt es
    }                                  // bei BLACKBOX_PLAETZE
}

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    // Labor 8, Teil B: alle Werte dieses Schritts in einer Struktur
    Sondenzustand sonde;
    zustand_aktualisieren(&sonde, flugzeit, x, y, hs, vs, fuel);

    double sicherheit = 100.0;    // Sicherheitsabstand in m
    double v = 0.0 - vs;          // Sinkgeschwindigkeit in m/s, positiv
                                  // nach unten

    // Labor 5, Teil D: freier Fall bis zum Bremspunkt. v >= 0.0 steht
    // vorn, damit bremsweg() nur mit erfüllter Vorbedingung aufgerufen
    // wird (Kurzschlussauswertung). Ab dem Bremspunkt regelt der
    // Zweipunktregler mit Hysterese aus Labor 3: Vollgas unter -30 m/s,
    // Schub aus über -20 m/s, dazwischen keine Zuweisung (zielstufe
    // behält ihren Wert); Schub nur, solange Treibstoff vorhanden ist.
    // Labor 7, Teil C: Der Regler wählt nur die Zielstufe; die Schubrampe
    // führt die Stufe in *out_power schrittweise dorthin.
    if (v >= 0.0 && sonde.abstand > bremsweg(v, 5) + sicherheit) {
        zielstufe = 0;
    } else if (vs < -30.0 && fuel > 0) {
        zielstufe = 5;
    } else if (vs > -20.0 || fuel <= 0) {
        zielstufe = 0;
    }
    // out_power enthält schon die Adresse der Stufe in der Engine; sie
    // wird unverändert weitergegeben, also ohne &.
    schubrampe(out_power, zielstufe);
    *out_angle = 0;
    sonde.schub = *out_power;     // Labor 8: Stufe nach dem Regler

    telemetrie_ausgeben(&sonde);
    blackbox_speichern(&sonde);   // Labor 8, Teil C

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
    zielstufe = 0;                     // Labor 7, Teil C: Regler beginnt
                                       // mit Zielstufe 0
    blackbox_schreib = 0;              // Labor 8, Teil C: Blackbox leer
    blackbox_anzahl = 0;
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

    // Labor 7, Teil B: Landezone wählen mit finde_landezone aus dem Modul
    // lander_physik. Die Funktion schreibt Grenzen und Höhe über die
    // Adressen der drei Variablen, aber nur, wenn sie eine Landezone
    // findet; der Rückgabewert meldet, ob das so ist.
    zone_gefunden = finde_landezone(terrain, terrain_points,
                                    &zone_links, &zone_rechts, &zone_hoehe);

    // Statustext: höchstens "Landezone 7000-7000 m, Hoehe 3000 m",
    // also 35 Zeichen und das Nullzeichen.
    char status[36] = "keine Landezone";
    if (zone_gefunden) {
        snprintf(status, sizeof status, "Landezone %.0f-%.0f m, Hoehe %.0f m",
                 zone_links, zone_rechts, zone_hoehe);
    }
    printf("%s\n", status);
}

// --- BLACKBOX (Labor 8, Teil C) ---
// Die Engine ruft student_finish() einmal nach dem Flug auf. Die Funktion
// gibt den Inhalt der Blackbox in zeitlicher Reihenfolge als CSV auf die
// Standardfehlerausgabe stderr aus, damit die Telemetrie auf stdout
// unverändert bleibt. Umleiten in eine Datei:
//   ./lander --ohne-animation 2> blackbox.csv

void student_finish(int ergebnis) {
    (void)ergebnis;
    if (blackbox_anzahl == 0) {
        return;                        // kein Schritt gespeichert
    }
    // Ältester Datensatz: Solange der Puffer nicht voll ist, steht er bei
    // Index 0 (dann ist blackbox_schreib == blackbox_anzahl), danach am
    // Schreibindex, denn dort würde als Nächstes überschrieben. Beides
    // liefert dieselbe Formel; + BLACKBOX_PLAETZE hält den linken Operanden
    // von % nicht negativ.
    int start = (blackbox_schreib - blackbox_anzahl + BLACKBOX_PLAETZE)
                % BLACKBOX_PLAETZE;
    // Jüngster Datensatz: der zuletzt geschriebene, eins vor dem
    // Schreibindex. Seine Zeit ist das Ende des Flugs (Rückwärtszeit 0.0).
    int letzter = (blackbox_schreib - 1 + BLACKBOX_PLAETZE) % BLACKBOX_PLAETZE;
    double t_ende = blackbox[letzter].t;

    fprintf(stderr, "t,x,y,abstand,hs,vs,fuel,schub\n");
    for (int k = 0; k < blackbox_anzahl; k++) {
        const Sondenzustand *d = &blackbox[(start + k) % BLACKBOX_PLAETZE];
        fprintf(stderr, "%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%d,%d\n",
                d->t - t_ende, d->x, d->y, d->abstand, d->hs, d->vs,
                d->fuel, d->schub);
    }
}
