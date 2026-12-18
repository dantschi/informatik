// =====================================================================
// lander_physik.h – Schnittstelle des Moduls lander_physik (Labor 5, 6)
// Laborprojekt Informatik I (T4EIT1002), DHBW Stuttgart, CC BY 4.0
//
// Diese Datei ist vorgegeben, damit alle dieselbe Schnittstelle
// verwenden. Verändern Sie die Deklarationen nicht; spätere Labore bauen
// auf ihnen auf. Die Definitionen der Funktionen (die Funktionsrümpfe)
// stehen in lander_physik.c. Die Funktionen rechnen nur: Sie geben nichts
// aus und ändern keine Variablen außerhalb.
//
// Labor 6: Diese Fassung ergänzt die Fassung aus Labor 5 um die Funktion
// gelaende_hoehe am Ende der Datei; sonst ist sie unverändert.
// =====================================================================
#ifndef LANDER_PHYSIK_H
#define LANDER_PHYSIK_H

#include "mars_lander.h"        // Labor 6: Typ Point für gelaende_hoehe

#define LANDEZONE_HOEHE 100.0   // Höhe der Landezone in m (bis Labor 6 fest)

// Betrag der Geschwindigkeit der Sonde.
// Eingaben:     hs  Horizontalgeschwindigkeit in m/s
//               vs  Vertikalgeschwindigkeit in m/s (beliebiges Vorzeichen)
// Rückgabe:     Betrag sqrt(hs * hs + vs * vs) in m/s, nie negativ
// Vorbedingung: keine
double gesamtgeschwindigkeit(double hs, double vs);

// Abstand der Sonde über der Landezone.
// Eingabe:      y  Höhe der Sonde in m
// Rückgabe:     y - LANDEZONE_HOEHE in m; negativ, wenn die Sonde tiefer
//               als die Landezone ist
// Vorbedingung: keine
double abstand_ueber_grund(double y);

// Bremsweg bis zum Stillstand bei konstanter Schubstufe.
// Eingaben:     v      Sinkgeschwindigkeit in m/s (Betrag, positiv nach
//                      unten)
//               stufe  Schubstufe; Stufe p beschleunigt mit p m/s^2
// Rückgabe:     Weg in m, nach dem die Sonde mit Stufe stufe von v auf 0
//               abgebremst ist: v * v / (2 * (stufe - g)) mit
//               g = SCHWERKRAFT_MARS.
//               Fehlerwert -1.0, wenn stufe <= g: Die Stufen 0 bis 3
//               bremsen nicht, die Sonde wird mit ihnen nie langsamer.
// Vorbedingungen: stufe > g (geprüft, sonst Fehlerwert -1.0);
//                 v >= 0 (nicht geprüft, Aufrufer verantwortlich)
double bremsweg(double v, int stufe);

// Labor 6: Höhe des Geländes an der Stelle x.
// Eingaben:     gelaende  Array der Geländepunkte von links nach rechts,
//                         etwa terrain
//               n         Anzahl der Punkte in gelaende, etwa
//                         terrain_points
//               x         Weite in m
// Rückgabe:     Höhe des Geländes in m. Zwischen zwei benachbarten
//               Punkten verläuft das Gelände geradlinig (lineare
//               Interpolation); liegt x genau auf einem Punkt, ist es
//               dessen Höhe.
//               Fehlerwert -1.0, wenn x links des ersten oder rechts
//               des letzten Punkts liegt.
// Vorbedingungen: gelaende[0].x <= x <= gelaende[n - 1].x (geprüft,
//                 sonst Fehlerwert -1.0); n >= 1, die x-Werte der Punkte
//                 steigen streng an, keine Höhe ist negativ (nicht
//                 geprüft, Aufrufer verantwortlich)
double gelaende_hoehe(Point gelaende[], int n, double x);

#endif
