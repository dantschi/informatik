// =====================================================================
// mars_lander.h – Schnittstelle zwischen Simulation und Ihrer Steuerung
// DHBW Mars Lander, Version 2.0. Diese Schnittstelle gilt unverändert
// für alle Labortermine von Labor 1 bis zum Testat.
// Laborprojekt Informatik I (T4EIT1002), DHBW Stuttgart, CC BY 4.0
//
// Diese Datei verändern Sie nicht. Was Sie heute noch nicht verstehen,
// brauchen Sie erst in späteren Laboren; die Kommentare nennen jeweils,
// ab wann.
// =====================================================================
#ifndef MARS_LANDER_H
#define MARS_LANDER_H

// --- KONSTANTEN DER SIMULATION (Bedeutung von #define: Termin 10) ---
#define SCHRITTWEITE 0.1            // Zeitschritt der Physik in s
#define SCHWERKRAFT_MARS 3.711      // Fallbeschleunigung auf dem Mars in m/s^2
#define LANDUNG_MAX_VS 40.0         // Betrag der Vertikalgeschwindigkeit beim Aufsetzen muss kleiner sein, in m/s
#define LANDUNG_MAX_HS 20.0         // Betrag der Horizontalgeschwindigkeit beim Aufsetzen muss kleiner sein, in m/s
#define LANDEZONE_MIN_BREITE 500.0  // ebene Abschnitte ab dieser Breite in m sind Landezonen
#define GELAENDE_MAX 32             // höchstens so viele Geländepunkte

// --- ERGEBNIS EINES FLUGS (Parameter von student_finish, ab Labor 8) ---
#define ERGEBNIS_GELANDET 0
#define ERGEBNIS_ABSTURZ 1
#define ERGEBNIS_SIGNAL_VERLOREN 2
#define ERGEBNIS_TREIBSTOFF_LEER 3

// --- DATENSTRUKTUREN (Strukturen: Termin 8) ---
typedef struct {
    double x;   // Weite in m
    double y;   // Höhe in m
} Point;

// --- GELÄNDE (ab Labor 6) ---
// Geländepunkte von links nach rechts; zwischen zwei Punkten verläuft das
// Gelände geradlinig. Das Gelände hängt vom Szenario ab und steht fest,
// bevor student_init aufgerufen wird.
extern Point terrain[];
extern int terrain_points;

// --- VON DER SIMULATION BEREITGESTELLT (ab Labor 11) ---
// Aktuelle Windgeschwindigkeit in m/s, positiv nach rechts (wachsendes x).
// Ohne Wind (Standard) liefert die Funktion 0.
double wind_messen(void);

// --- VON IHNEN ZU SCHREIBEN (in student_control.c) ---

// Wird genau einmal vor dem ersten Simulationsschritt mit dem Startzustand
// aufgerufen. Im Pflichtteil nutzen Sie die Funktion ab Labor 4; bis dahin
// bleibt sie leer, darf aber nicht fehlen.
void student_init(double x, double y, double hs, double vs, int fuel);

// Wird in jedem Simulationsschritt (alle 0,1 s Simulationszeit) aufgerufen.
// INPUTS (Lesen):
//   x, y       : Position (x = Weite, y = Höhe in Metern)
//   hs, vs     : Horizontal- und Vertikalgeschwindigkeit in m/s; vs < 0 bedeutet Sinken
//   fuel       : Tankinhalt in ganzen Litern
// OUTPUTS (Schreiben über Zeiger, Termin 7):
//   *out_power : Schubstufe 0 bis 5 (0 = Aus, 5 = Vollgas; Stufe p beschleunigt
//                mit p m/s^2 und verbraucht p Liter pro Sekunde)
//   *out_angle : Neigung in Grad (-90 = nach rechts, +90 = nach links, 0 = gerade)
// Beim Aufruf enthalten *out_power und *out_angle die zuletzt gültigen
// Stellwerte, also die Werte des vorigen Schritts nach der Begrenzung durch
// die Engine; beim ersten Aufruf sind beide 0. Weisen Sie nichts zu, bleiben
// sie erhalten wie bei einem Stellglied, das seinen Wert hält.
void student_control_logic(double x, double y, double hs, double vs, int fuel, int *out_power, int *out_angle);

// Wird genau einmal nach dem Ende des Flugs aufgerufen; ergebnis ist eine
// der Konstanten ERGEBNIS_... Bis Labor 7 bleibt die Funktion leer, darf
// aber nicht fehlen.
void student_finish(int ergebnis);

#endif
