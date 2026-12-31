// =====================================================================
// student_control.c – PLATZHALTER, durch Ihre eigene Datei ersetzen
// Laborprojekt Informatik I (T4EIT1002), DHBW Stuttgart, CC BY 4.0
//
// Seit Labor 9 enthält das Paket keinen Aufholstand mehr. Ersetzen Sie
// diese Datei durch Ihre eigene student_control.c aus Labor 10, wie es die
// Vorbereitung im Laborblatt beschreibt. Der Platzhalter steht nur im
// Paket, damit es sich auch ohne Ihre Dateien übersetzen lässt; er
// steuert nichts, die Sonde fällt ungebremst.
// =====================================================================
#include <stdio.h>
#include "mars_lander.h"

void student_init(double x, double y, double hs, double vs, int fuel) {
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;
    printf("Platzhalter: Ersetzen Sie student_control.c durch Ihre eigene "
           "Datei aus Labor 10.\n");
}

void student_control_logic(double x, double y, double hs, double vs,
                           int fuel, int *out_power, int *out_angle) {
    (void)x;
    (void)y;
    (void)hs;
    (void)vs;
    (void)fuel;
    (void)out_power;
    (void)out_angle;
}

void student_finish(int ergebnis) {
    (void)ergebnis;
}
