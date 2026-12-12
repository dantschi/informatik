// =====================================================================
// widerstand.h – Schnittstelle des Moduls widerstand (Labor 5, Teil A)
// Ersatzwiderstände und Leistung für die Heizung der Sonde. Die
// Funktionen rechnen nur: Sie geben nichts aus und liefern ihr
// Ergebnis als Rückgabewert. Die Definitionen stehen in widerstand.c.
// =====================================================================

// TODO Teil A1: Include-Guard ergänzen: hier #ifndef und #define mit
//   dem Namen WIDERSTAND_H, am Ende der Datei #endif.

// Ersatzwiderstand zweier in Reihe geschalteter Widerstände.
// Eingaben:     r1, r2  Widerstände in Ohm
// Rückgabe:     r1 + r2 in Ohm
// Vorbedingung: r1 >= 0 und r2 >= 0 (nicht geprüft, Aufrufer
//               verantwortlich)
double reihenschaltung(double r1, double r2);

// Ersatzwiderstand zweier parallel geschalteter Widerstände.
// Eingaben:     r1, r2  Widerstände in Ohm
// Rückgabe:     r1 * r2 / (r1 + r2) in Ohm;
//               Fehlerwert -1.0, wenn die Vorbedingung verletzt ist
// Vorbedingung: r1 > 0 und r2 > 0 (geprüft)
// TODO Teil A2: hier die Deklaration (den Prototyp) zu dieser
//   Spezifikation ergänzen; Name parallelschaltung.

// Leistung, die ein Widerstand an einer Gleichspannung aufnimmt.
// Eingaben:     u  Spannung am Widerstand in V
//               r  Widerstand in Ohm
// Rückgabe:     u * u / r in W;
//               Fehlerwert -1.0, wenn die Vorbedingung verletzt ist
// Vorbedingung: r > 0 (geprüft)
double leistung(double u, double r);
