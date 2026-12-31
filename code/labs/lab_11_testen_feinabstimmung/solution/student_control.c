#include <stdio.h>
#include <math.h>             // Labor 10: fabs
#include "mars_lander.h"
#include "lander_physik.h"    // Labor 5: Schnittstelle des Physikmoduls
#include "steuerung.h"        // Labor 8: Typen und Funktionen der Steuerung

// Labor 11: Projektwerkstatt 2, Testen und Feinabstimmung – Referenzlösung.
// Grundlage ist die Referenzlösung von Labor 10. Geändert nach dem
// Testprotokoll (testprotokoll.txt in diesem Ordner), je Fehlschlag eine
// Sache: Fall 06 NEIGUNG_REISE, Fall 07 HS_LANDEN (beide in steuerung.h),
// Fall 08 die neue Funktion gipfelhoehe mit ihrer Abfrage in der Phase
// CRUISE. lander_physik.c ist unverändert. Andere Verfahren und andere
// Korrekturen sind ebenso richtig (siehe Laborblatt).

// Labor 3, Teil C: Flugzeit seit dem Start in s. Außerhalb jeder Funktion angelegt,
// existiert die Variable während des ganzen Programmlaufs und behält ihren
// Wert zwischen den Aufrufen.
double flugzeit = 0.0;

// Labor 9, Teil B: die ebenen Abschnitte des Geländes als Array von
// Strukturen (bis Labor 8 drei parallele Arrays in student_init()).
// Außerhalb jeder Funktion angelegt, damit die Phase SEARCH im Flug darauf
// zugreifen kann; gefüllt in student_init(). Es gibt höchstens
// terrain_points - 1 <= GELAENDE_MAX - 1 Abschnitte, das Array reicht.
Abschnitt abschnitte[GELAENDE_MAX];
int abschnitt_anzahl = 0;      // Anzahl der gefundenen Abschnitte

// Labor 7, Teil C: Schaltzustand des Reglers, die Zielstufe 0 oder 5.
// Bisher hielt *out_power den Schaltzustand. Mit der Schubrampe enthält
// *out_power auch Zwischenstufen, deshalb steht die Zielstufe hier.
int zielstufe = 0;

// Labor 9, Teil C: Zustandsvariable des Automaten und gewählte Landezone.
// Außerhalb jeder Funktion, damit sie zwischen den Aufrufen erhalten
// bleiben und student_init() den Anfangszustand setzen kann.
Phase phase = SEARCH;          // aktuelle Phase, Anfangszustand SEARCH
int zone = -1;                 // Index der gewählten Landezone in
                               // abschnitte, -1: noch keine gewählt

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
// Labor 9, Teil C: Die Phase steht als neues Feld hinter der Warnung.
// Labor 10: Weite, Horizontalgeschwindigkeit, Neigung und Warnungen am Ende.
void telemetrie_ausgeben(const Sondenzustand *z) {
    printf("t = %5.1f s | H = %7.1f m | Abstand = %7.1f m"
           " | V = %7.1f m/s | Schub = %d",
           z->t, z->y, z->abstand, z->vs, z->schub);
    if ((z->warnungen & WARN_RESERVE) != 0) {   // Labor 10: Bit prüfen
        printf(" | RESERVE");
    }
    printf(" | %s", phase_name(z->phase));   // Labor 9
    printf(" | x = %6.1f m | hs = %5.1f m/s | Neigung = %3d",
           z->x, z->hs, z->neigung);         // Labor 10
    printf(" | W = 0x%02X", z->warnungen);   // Labor 10, Teil C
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

// Labor 9, Teil B: nächstgelegene Landezone suchen (Spezifikation in
// steuerung.h). Minimumsuche unter einer Bedingung (Termin 9): Kandidat
// ist nur ein Abschnitt, der breit genug ist; unter den Kandidaten
// gewinnt der mit dem kleinsten Abstand.
int naechste_landezone(const Abschnitt abschnitte[], int n, double x) {
    int beste = -1;                // Index des besten Kandidaten; -1: noch
                                   // keiner gefunden
    double bester_abstand = 0.0;   // sein Abstand zu x in m
    for (int i = 0; i < n; i++) {
        double breite = abschnitte[i].rechts - abschnitte[i].links;  // in m
        if (breite >= LANDEZONE_MIN_BREITE) {
            double abstand = 0.0;  // in m; 0, wenn x über dem Abschnitt
            if (x < abschnitte[i].links) {
                abstand = abschnitte[i].links - x;
            } else if (x > abschnitte[i].rechts) {
                abstand = x - abschnitte[i].rechts;
            }
            // Kurzschluss: bester_abstand zählt erst, wenn es einen
            // Kandidaten gibt; < behält bei Gleichstand den kleineren Index
            if (beste == -1 || abstand < bester_abstand) {
                beste = i;
                bester_abstand = abstand;
            }
        }
    }
    return beste;
}

// Labor 9, Teil C: Name einer Phase (Spezifikation in steuerung.h).
// Die Stringliterale bestehen den ganzen Programmlauf; die Funktion darf
// deshalb Zeiger auf sie zurückgeben.
const char *phase_name(Phase p) {
    switch (p) {
    case SEARCH:
        return "SEARCH";
    case CRUISE:
        return "CRUISE";
    case LAND:
        return "LAND";
    default:                       // Wert ohne Konstante
        return "unbekannt";
    }
}

// Labor 10, Teil B: Wert begrenzen (Spezifikation in steuerung.h)
double begrenzen(double wert, double grenze) {
    if (wert > grenze) {
        return grenze;
    }
    if (wert < -grenze) {
        return -grenze;
    }
    return wert;
}

// Labor 10, Teil B: Neigung im Reiseflug (Spezifikation in steuerung.h).
// Verfahren: Die Sollgeschwindigkeit ist proportional zur Strecke und hat
// deren Vorzeichen, höchstens HS_REISE; sie nimmt also vor dem Ziel von
// selbst ab. Die Neigung ist proportional zur Abweichung der
// Horizontalgeschwindigkeit davon, höchstens NEIGUNG_REISE. Ist die Sonde
// zu schnell nach rechts (hs > hs_soll), wird die Neigung positiv, also
// nach links; der Schub bremst dann. Die Umwandlung schneidet auf ganze
// Grad ab.
int reiseflug_neigung(double strecke, double hs) {
    double hs_soll = begrenzen(HS_JE_METER * strecke, HS_REISE);   // in m/s
    return (int)begrenzen(NEIGUNG_JE_HS * (hs - hs_soll), NEIGUNG_REISE);
}

// Labor 10, Teil B: Schubstufe zum Halten der Höhe (Spezifikation in
// steuerung.h). Bis 30 Grad Neigung steigt die Sonde mit Stufe 5, ändert mit
// Stufe 4 ihre Vertikalgeschwindigkeit nur langsam und sinkt mit Stufe 3.
int reiseflug_stufe(double vs) {
    if (vs < -VS_TOLERANZ) {
        return 5;                  // sinkt: mehr Schub
    }
    if (vs > VS_TOLERANZ) {
        return 3;                  // steigt: weniger Schub
    }
    return 4;
}

// Labor 11, Fall 08: Gipfelhöhe ohne Schub (Spezifikation in steuerung.h).
// Dieselbe Formel wie beim Bremsweg: Die Schwerkraft bremst das Steigen mit g.
double gipfelhoehe(double y, double vs) {
    if (vs <= 0.0) {
        return y;                  // steigt nicht
    }
    return y + vs * vs / (2.0 * SCHWERKRAFT_MARS);
}

// Labor 10, Teil C: Warnungen in einem Byte (Spezifikation in steuerung.h).
// Jede Bedingung setzt nur ihr eigenes Bit.
uint8_t warnungen_bestimmen(const Sondenzustand *z) {
    uint8_t w = 0;                 // keine Warnung
    if (z->fuel < RESERVE_GRENZE) {
        w |= WARN_RESERVE;
    }
    if (fabs(z->vs) >= LANDUNG_MAX_VS || fabs(z->hs) >= LANDUNG_MAX_HS) {
        w |= WARN_TEMPO;
    }
    if (z->neigung > NEIGUNG_GRENZE || z->neigung < -NEIGUNG_GRENZE) {
        w |= WARN_NEIGUNG;
    }
    return w;
}

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    // Labor 8, Teil B: alle Werte dieses Schritts in einer Struktur
    Sondenzustand sonde;
    zustand_aktualisieren(&sonde, flugzeit, x, y, hs, vs, fuel);

    // Labor 9, Teil C: Zustandsautomat mit den Phasen SEARCH, CRUISE und
    // LAND. Ist eine Landezone gewählt und die Sonde über ihr? Die
    // Kurzschlussauswertung liest abschnitte[zone] nur, wenn zone gültig
    // ist.
    int ueber_zone = zone >= 0 && abschnitte[zone].links <= sonde.x
                     && sonde.x <= abschnitte[zone].rechts;

    // Labor 10, Teil B: Kann die Sonde jetzt senkrecht landen? Sie muss über
    // der Zone und horizontal langsam genug sein. In LAND neigt sie sich
    // nicht mehr und treibt mit hs weiter; auch nach der Sinkzeit muss sie
    // deshalb noch über der Zone sein.
    int landen = 0;
    if (ueber_zone && fabs(sonde.hs) < HS_LANDEN) {
        double x_aufsetzen = sonde.x + sonde.hs * SINKZEIT;   // in m
        landen = abschnitte[zone].links <= x_aufsetzen
                 && x_aufsetzen <= abschnitte[zone].rechts;
    }

    switch (phase) {                   // 1. Übergänge
    case SEARCH:
        if (landen) {
            phase = LAND;              // über der Zone und langsam genug
        } else if (zone >= 0) {
            phase = CRUISE;            // Zone gewählt, Landung noch nicht
        }                              // möglich; sonst: weiter suchen
        break;
    case CRUISE:
        if (landen) {
            phase = LAND;
        }
        break;
    case LAND:                         // bleibt bis zum Ende des Flugs
        break;
    default:                           // unerwarteter Wert: sicherer
        phase = LAND;                  // Zustand, senkrecht bremsen
        break;
    }

    double sicherheit = 100.0;    // Sicherheitsabstand in m
    double v = 0.0 - vs;          // Sinkgeschwindigkeit in m/s, positiv
                                  // nach unten
    int neigung = 0;              // Labor 10: Neigung in Grad; nur CRUISE
                                  // neigt die Sonde

    switch (phase) {                   // 2. Aktionen
    case SEARCH:
        // Landezone wählen und den Statustext aus Labor 6 ausgeben; Schub
        // aus, solange gesucht wird
        zone = naechste_landezone(abschnitte, abschnitt_anzahl, sonde.x);
        if (zone >= 0) {
            printf("Landezone %.0f-%.0f m, Hoehe %.0f m\n",
                   abschnitte[zone].links, abschnitte[zone].rechts,
                   abschnitte[zone].hoehe);
        } else {
            printf("keine Landezone\n");
        }
        zielstufe = 0;
        break;
    case CRUISE:
        // Labor 10, Teil B: Reiseflug zur Mitte der gewählten Zone. In
        // CRUISE ist immer eine Zone gewählt (siehe Übergänge).
        neigung = reiseflug_neigung((abschnitte[zone].links
                                     + abschnitte[zone].rechts) / 2.0
                                    - sonde.x, sonde.hs);
        zielstufe = reiseflug_stufe(sonde.vs);
        // Labor 11, Fall 08: nicht aus der Welt steigen. Stufe 3 bremst das
        // Steigen der aufrechten Sonde nur mit 0,7 m/s^2, ohne Schub sind
        // es 3,7 m/s^2.
        if (sonde.vs > 0.0 && gipfelhoehe(sonde.y, sonde.vs) > HOEHE_MAX) {
            zielstufe = 0;
        }
        break;
    case LAND:
    default:                           // nie erreicht (siehe Übergänge)
        // Labor 5, Teil D: freier Fall bis zum Bremspunkt. v >= 0.0 steht
        // vorn, damit bremsweg() nur mit erfüllter Vorbedingung aufgerufen
        // wird (Kurzschlussauswertung). Ab dem Bremspunkt regelt der
        // Zweipunktregler mit Hysterese aus Labor 3: Vollgas unter
        // -30 m/s, Schub aus über -20 m/s, dazwischen keine Zuweisung
        // (zielstufe behält ihren Wert); Schub nur, solange Treibstoff
        // vorhanden ist. Labor 7, Teil C: Der Regler wählt nur die
        // Zielstufe; die Schubrampe führt die Stufe dorthin.
        if (v >= 0.0 && sonde.abstand > bremsweg(v, 5) + sicherheit) {
            zielstufe = 0;
        } else if (vs < -30.0 && fuel > 0) {
            zielstufe = 5;
        } else if (vs > -20.0 || fuel <= 0) {
            zielstufe = 0;
        }
        break;
    }

    // out_power enthält schon die Adresse der Stufe in der Engine; sie
    // wird unverändert weitergegeben, also ohne &.
    schubrampe(out_power, zielstufe);
    *out_angle = neigung;         // Labor 10: 0 außerhalb von CRUISE
    sonde.schub = *out_power;     // Labor 8: Stufe nach dem Regler
    sonde.phase = phase;          // Labor 9: Phase dieses Schritts
    sonde.neigung = *out_angle;   // Labor 10: Neigung dieses Schritts
    sonde.warnungen = warnungen_bestimmen(&sonde);   // Labor 10, Teil C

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
    phase = SEARCH;                    // Labor 9, Teil C: Anfangszustand
    zone = -1;                         // des Automaten, noch keine Zone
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

    // --- GELÄNDEANALYSE (Labor 6, Teil B; Labor 9, Teil B) ---
    // Ebene Abschnitte suchen: benachbarte Geländepunkte mit gleicher Höhe.
    // Jeder Abschnitt ist ein Element des Arrays abschnitte.
    // Punkt k wird mit Punkt k + 1 verglichen. Der letzte gültige Index ist
    // terrain_points - 1, deshalb läuft k nur bis terrain_points - 2.
    // Der Vergleich mit == ist hier zulässig: Die Höhen sind ganze Meter,
    // als double exakt dargestellt und unverändert aus der Engine kopiert.
    abschnitt_anzahl = 0;
    for (int k = 0; k < terrain_points - 1; k++) {
        if (terrain[k].y == terrain[k + 1].y) {
            Abschnitt a = {.links = terrain[k].x, .rechts = terrain[k + 1].x,
                           .hoehe = terrain[k].y};
            abschnitte[abschnitt_anzahl] = a;   // kopiert alle Komponenten
            abschnitt_anzahl++;
        }
    }

    printf("Gelaendeanalyse: %d Punkte, ebene Abschnitte: %d\n",
           terrain_points, abschnitt_anzahl);
    for (int k = 0; k < abschnitt_anzahl; k++) {
        double breite = abschnitte[k].rechts - abschnitte[k].links;  // in m
        printf("  %4.0f ... %4.0f m in %4.0f m Hoehe, %4.0f m breit",
               abschnitte[k].links, abschnitte[k].rechts,
               abschnitte[k].hoehe, breite);
        if (breite < LANDEZONE_MIN_BREITE) {
            printf(", zu schmal");
        }
        printf("\n");
    }
    // Labor 9, Teil C: Die Landezone wählt jetzt die Phase SEARCH im
    // ersten Schritt; sie gibt dort auch den Statustext aus Labor 6 aus.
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
