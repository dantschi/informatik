#ifndef MARS_LANDER_H
#define MARS_LANDER_H

// --- DATENSTRUKTUREN ---
typedef struct {
    double x;
    double y;
} Point;

// --- GLOBALE VARIABLEN (ZUGRIFF AUF DAS GELÄNDE) ---
// Das brauchen wir erst später (Labor 6), aber es ist gut, 
// wenn die Schnittstelle jetzt schon stabil ist.
extern Point terrain[];
extern int terrain_points;

// --- DIE SCHNITTSTELLE ---
// Diese Funktion wird von der Engine (Main Loop) immer wieder aufgerufen.
//
// INPUTS (Lesen):
//   x, y       : Position (x = Weite, y = Höhe in Metern)
//   hs, vs     : Geschwindigkeit (Horizontal, Vertikal in m/s)
//   fuel       : Tankinhalt (Liter)
//
// OUTPUTS (Schreiben via Pointer):
//   *out_power : Schubstufe 0 bis 5 (0 = Aus, 5 = Vollgas; Stufe p beschleunigt mit p m/s^2)
//   *out_angle : Winkel (-90 = Rechts, +90 = Links, 0 = Gerade)
void student_control_logic(double x, double y, double hs, double vs, int fuel, int *out_power, int *out_angle);

#endif
