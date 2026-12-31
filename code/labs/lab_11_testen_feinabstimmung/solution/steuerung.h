// =====================================================================
// steuerung.h – Typen und Funktionsdeklarationen der Steuerung (ab Labor 8)
// Laborprojekt Informatik I (T4EIT1002), DHBW Stuttgart, CC BY 4.0
//
// Referenzlösung Labor 11: Fassung aus Labor 10. Nach dem Testprotokoll
// geändert sind die Parameter NEIGUNG_REISE und HS_LANDEN; neu sind
// HOEHE_MAX und die Deklaration von gipfelhoehe.
// Die Definitionen der Funktionen stehen in student_control.c. Weil diese
// Datei alle Funktionen deklariert, spielt die Reihenfolge der
// Definitionen in student_control.c keine Rolle mehr.
// =====================================================================
#ifndef STEUERUNG_H
#define STEUERUNG_H

#include <stdint.h>              // Labor 10: uint8_t
#include "mars_lander.h"         // SCHRITTWEITE, Typ Point

// Labor 8, Teil C: Anzahl der Elemente (Plätze) der Blackbox, Platz für
// die letzten 50 s bei 10 Schritten je Sekunde
#define BLACKBOX_PLAETZE 500

// Labor 10, Teil B: Abstimmparameter des Reiseflugs
#define NEIGUNG_REISE 30.0      // größte Neigung in Grad (Labor 10: 22,
                                // geändert für Fall 06): Hält die Sonde
                                // die Höhe, bremst sie seitlich mit
                                // g * tan(30 Grad) = 2,1 m/s^2; aus 40 m/s
                                // steht sie nach 373 statt 533 m. Stufe 5
                                // hält die Höhe: 5 * cos(30 Grad) = 4,3
#define NEIGUNG_JE_HS 5.0       // Neigung in Grad je m/s Abweichung von der
                                // Sollgeschwindigkeit: ab 6 m/s voll
#define HS_REISE 30.0           // größte Sollgeschwindigkeit in m/s;
                                // Bremsweg bei 2,1 m/s^2: 210 m
#define HS_JE_METER 0.05        // Sollgeschwindigkeit in m/s je m Strecke:
                                // 30 m/s in 600 m Entfernung; Verzögerung
                                // höchstens 0,05 * 30 = 1,5 m/s^2
#define VS_TOLERANZ 0.5         // erlaubte Vertikalgeschwindigkeit beim
                                // Halten der Höhe in m/s
#define HS_LANDEN 8.0           // Landung erst unter diesem Betrag der
                                // Horizontalgeschwindigkeit in m/s (Labor
                                // 10: 5, geändert für Fall 07). Erlaubt
                                // sind beim Aufsetzen 20 m/s; ein früherer
                                // Wechsel spart Zeit und Treibstoff, der
                                // Aufsetzpunkt wird weiter geprüft
#define SINKZEIT 70.0           // Dauer des Sinkens in s, nach oben
                                // abgeschätzt (Szenario 0: 64,7 s). Sinkt
                                // die Sonde kürzer, setzt sie zwischen den
                                // beiden geprüften Stellen auf
#define HOEHE_MAX 2900.0        // Labor 11, Fall 08: höher soll die Sonde
                                // im Reiseflug nicht steigen, in m;
                                // oberhalb von 3000 m geht das Signal
                                // verloren

// Labor 10, Teil C: Masken und Grenzwerte der Warnungen
#define WARN_RESERVE (1u << 0)  // 0x01: weniger als RESERVE_GRENZE im Tank
#define WARN_TEMPO (1u << 1)    // 0x02: zu schnell zum Aufsetzen
#define WARN_NEIGUNG (1u << 2)  // 0x04: stärker geneigt als NEIGUNG_GRENZE
#define RESERVE_GRENZE 100      // Reservegrenze in l (seit Labor 3)
#define NEIGUNG_GRENZE 10       // in Grad; eigene Festlegung, die Engine
                                // prüft die Neigung beim Aufsetzen nicht

// Labor 9, Teil C: Phasen der Steuerung, die Zustände ihres
// Zustandsautomaten. Anfangszustand ist SEARCH.
typedef enum { SEARCH, CRUISE, LAND } Phase;

// Labor 9, Teil B: ebener Abschnitt des Geländes (Labor 6); eine
// Landezone ist er, wenn er mindestens LANDEZONE_MIN_BREITE breit ist
typedef struct {
    double links;     // linke Grenze in m
    double rechts;    // rechte Grenze in m
    double hoehe;     // Höhe in m
} Abschnitt;

// Labor 8, Teil B: Zustand der Sonde in einem Simulationsschritt, wie ihn
// die Telemetriezeile zeigt und die Blackbox speichert
typedef struct {
    double t;         // Flugzeit seit dem Start in s
    double x;         // Weite in m
    double y;         // Höhe in m
    double hs;        // Horizontalgeschwindigkeit in m/s, positiv nach rechts
    double vs;        // Vertikalgeschwindigkeit in m/s, negativ beim Sinken
    int fuel;         // Treibstoff in ganzen Litern
    double abstand;   // Abstand über dem Gelände unter der Sonde in m
    int schub;        // Schubstufe 0 bis 5, die der Regler gewählt hat
    Phase phase;      // Labor 9: Phase des Automaten nach den Übergängen
    int neigung;      // Labor 10: Neigung in Grad, negativ = nach rechts
    uint8_t warnungen; // Labor 10: ein Bit je Warnung, siehe WARN_...
} Sondenzustand;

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
void schubrampe(int *stufe, int ziel);

// Labor 8, Teil B: Zustand aus den Werten eines Schritts übernehmen.
// Ausgabe:      *z    Zustand der Sonde; die Funktion schreibt t, x, y,
//                     hs, vs und fuel aus den Eingaben und abstand =
//                     y - Geländehöhe an der Stelle x. Die Komponenten
//                     schub, phase, neigung und warnungen bleiben
//                     unverändert; sie setzt die Steuerung.
// Eingaben:     t     Flugzeit in s
//               x, y  Position in m, wie von der Engine übergeben
//               hs, vs Geschwindigkeiten in m/s, wie von der Engine
//               fuel  Treibstoff in l, wie von der Engine
// Vorbedingung: z zeigt auf eine Variable vom Typ Sondenzustand
//               (nicht geprüft)
void zustand_aktualisieren(Sondenzustand *z, double t, double x, double y,
                           double hs, double vs, int fuel);

// Labor 8, Teil B: Telemetriezeile ausgeben, Format wie seit Labor 3:
// Zeit, Höhe, Abstand, Vertikalgeschwindigkeit und Schubstufe, dahinter
// " | RESERVE", wenn das Bit WARN_RESERVE gesetzt ist, dann (Labor 9)
// " | " und der Name der Phase, dann (Labor 10) Weite,
// Horizontalgeschwindigkeit und Neigung und am Zeilenende " | W = " und
// die Warnungen als zweistellige Hexadezimalzahl.
// Eingabe:      *z  Zustand der Sonde; die Funktion liest ihn nur
//                   (const-Zeiger)
// Vorbedingung: z zeigt auf einen vollständig gesetzten Zustand
//               (nicht geprüft)
void telemetrie_ausgeben(const Sondenzustand *z);

// Labor 8, Teil C: Zustand in der Blackbox speichern.
// Eingabe:      *z  Zustand der Sonde; die Funktion liest ihn nur
//                   (const-Zeiger)
// Wirkung:      kopiert *z in den Ringpuffer der Blackbox an den
//               Schreibindex, rückt den Schreibindex um 1 weiter (nach
//               dem letzten Element wieder auf 0) und zählt die Anzahl
//               gültiger Datensätze bis höchstens BLACKBOX_PLAETZE hoch.
//               Ist der Puffer voll, überschreibt die Funktion den
//               ältesten Datensatz.
// Vorbedingung: z zeigt auf einen vollständig gesetzten Zustand
//               (nicht geprüft)
void blackbox_speichern(const Sondenzustand *z);

// Labor 9, Teil B: nächstgelegene Landezone suchen (Minimumsuche unter
// einer Bedingung).
// Eingaben:     abschnitte  Array der ebenen Abschnitte; die Funktion
//                           liest es nur
//               n           Anzahl der Abschnitte im Array
//               x           Position der Sonde in m
// Rückgabe:     Index des Abschnitts, der mindestens LANDEZONE_MIN_BREITE
//               breit ist und unter diesen den kleinsten Abstand zu x hat.
//               Abstand: 0, wenn links <= x <= rechts gilt (die Sonde ist
//               über dem Abschnitt), sonst die Entfernung von x zur
//               näheren Grenze. Bei gleichem Abstand gilt der kleinere
//               Index. -1, wenn kein Abschnitt breit genug ist, auch für
//               n == 0.
// Vorbedingung: 0 <= n <= Anzahl der Elemente von abschnitte (nicht
//               geprüft)
int naechste_landezone(const Abschnitt abschnitte[], int n, double x);

// Labor 9, Teil C: Name einer Phase für die Telemetrie.
// Eingabe:      p  Phase
// Rückgabe:     "SEARCH", "CRUISE" bzw. "LAND"; "unbekannt" für einen
//               Wert, der keiner Konstanten von Phase entspricht
const char *phase_name(Phase p);

// Labor 10, Teil B: Wert auf einen Bereich begrenzen.
// Eingaben:     wert    beliebige Zahl
//               grenze  größter erlaubter Betrag, in der Einheit von wert
// Rückgabe:     wert, wenn sein Betrag höchstens grenze ist, sonst grenze
//               bzw. -grenze
// Vorbedingung: grenze >= 0 (nicht geprüft)
double begrenzen(double wert, double grenze);

// Labor 10, Teil B: Neigung der Sonde im Reiseflug bestimmen.
// Eingaben:     strecke  Strecke zum Ziel in m, positiv, wenn das Ziel
//                        rechts von der Sonde liegt, sonst negativ
//               hs       Horizontalgeschwindigkeit in m/s, positiv nach
//                        rechts
// Rückgabe:     Neigung in ganzen Grad, negativ = nach rechts, positiv =
//               nach links, 0 = gerade; Betrag höchstens NEIGUNG_REISE
// Vorbedingung: keine
int reiseflug_neigung(double strecke, double hs);

// Labor 10, Teil B: Schubstufe zum Halten der Höhe im Reiseflug bestimmen.
// Eingabe:      vs  Vertikalgeschwindigkeit in m/s, negativ beim Sinken
// Rückgabe:     Zielstufe 0 bis 5 für die Schubrampe
// Vorbedingung: Betrag der Neigung höchstens NEIGUNG_REISE (nicht geprüft)
int reiseflug_stufe(double vs);

// Labor 11, Fall 08: Höhe, die eine steigende Sonde ohne Schub noch erreicht.
// Eingaben:     y   Höhe in m
//               vs  Vertikalgeschwindigkeit in m/s, positiv nach oben
// Rückgabe:     y + vs * vs / (2 * g) mit g = SCHWERKRAFT_MARS, wenn die
//               Sonde steigt (vs > 0), sonst y
// Vorbedingung: keine
double gipfelhoehe(double y, double vs);

// Labor 10, Teil C: Warnungen eines Schritts bestimmen, ein Bit je Warnung.
// Eingabe:      *z  Zustand der Sonde; die Funktion liest fuel, hs, vs und
//                   neigung (const-Zeiger)
// Rückgabe:     ein Byte; gesetzt sind die Bits
//               WARN_RESERVE, wenn fuel kleiner als RESERVE_GRENZE ist,
//               WARN_TEMPO, wenn die Sonde zum Aufsetzen zu schnell ist:
//                 Betrag von vs mindestens LANDUNG_MAX_VS oder Betrag von
//                 hs mindestens LANDUNG_MAX_HS,
//               WARN_NEIGUNG, wenn der Betrag von neigung größer als
//                 NEIGUNG_GRENZE ist;
//               alle übrigen Bits sind 0.
// Vorbedingung: z zeigt auf einen Zustand, in dem diese Komponenten
//               gesetzt sind (nicht geprüft)
uint8_t warnungen_bestimmen(const Sondenzustand *z);

#endif
