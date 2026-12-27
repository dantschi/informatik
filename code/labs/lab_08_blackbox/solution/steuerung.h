// =====================================================================
// steuerung.h – Typen und Funktionsdeklarationen der Steuerung (ab Labor 8)
// Laborprojekt Informatik I (T4EIT1002), DHBW Stuttgart, CC BY 4.0
//
// Referenzlösung. Die Definitionen der Funktionen stehen in
// student_control.c. Weil diese Datei alle Funktionen deklariert, spielt
// die Reihenfolge der Definitionen in student_control.c keine Rolle mehr.
// =====================================================================
#ifndef STEUERUNG_H
#define STEUERUNG_H

#include "mars_lander.h"         // SCHRITTWEITE, Typ Point

// Labor 8, Teil C: Anzahl der Elemente (Plätze) der Blackbox, Platz für
// die letzten 50 s bei 10 Schritten je Sekunde
#define BLACKBOX_PLAETZE 500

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
//                     y - Geländehöhe an der Stelle x. Die Komponente
//                     schub bleibt unverändert; sie setzt der Regler.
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
// " | RESERVE", wenn weniger als 100 l im Tank sind.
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

#endif
