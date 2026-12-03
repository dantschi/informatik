// fallrechner.c – Labor 2, Teil D
// Liest eine Fallhöhe in m ein und berechnet Fallzeit und Aufprall-
// geschwindigkeit im freien Fall auf dem Mars (ohne Luftwiderstand).
//
// Übersetzen und starten (Windows: .\fallrechner.exe):
//   gcc -std=c17 -Wall -Wextra fallrechner.c -o fallrechner -lm
//   ./fallrechner
#include <stdio.h>
#include <math.h>

int main(void) {
    double g = 3.711;   // Fallbeschleunigung Mars in m/s^2
    double h = 0.0;     // Fallhöhe in m

    printf("Fallhoehe in m: ");

    // TODO Teil D1: h mit scanf einlesen und den Rückgabewert prüfen.
    //   Bei ungültiger Eingabe "Ungueltige Eingabe" ausgeben und
    //   das Programm mit return 1; beenden.

    // TODO Teil D2: Fallzeit t = sqrt(2 * h / g) und Aufprall-
    //   geschwindigkeit v = g * t berechnen.

    // TODO Teil D3: beide Werte mit einer Nachkommastelle und Einheit
    //   ausgeben, etwa: Fallzeit: 37.4 s, Aufprall mit 138.9 m/s

    (void)g;   // löschen, sobald g verwendet wird
    (void)h;   // löschen, sobald h verwendet wird
    return 0;
}
