// pruefe_labor02.c – Selbsttest für Labor 2. Diese Datei bitte nicht verändern.
//
// Aufruf aus dem Ordner starter/ (Windows: .\pruefe.exe statt ./pruefe):
//   gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor02.c -o pruefe -lm
//   ./pruefe
//
// Ausgabe (eine Zeile JSON): {"tests": 4, "failures": [...], "errors": []}
// "failures" nennt die nicht bestandenen Tests. Rückgabewert 0: alles bestanden.
//
// Der Test bindet student_control.c und fallrechner.c direkt ein. Damit er
// lesen kann, was Ihr Code ausgibt, leitet er printf in einen Puffer um; das
// main() des Fallrechners wird dafür umbenannt. Eingaben für den Fallrechner
// schreibt der Test in die Datei pruefe_eingabe.txt und löscht sie danach.
//
// Hinweis für Lehrende: Ein Makro mit dem Namen einer Bibliotheksfunktion
// (#define printf ...) nach #include <stdio.h> ist nach C17 7.1.3 formal
// undefiniertes Verhalten. Es wird hier bewusst als Testtechnik eingesetzt
// und ist mit GCC, Clang und MinGW-GCC erprobt; in eigenem Code nicht
// nachahmen.
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static char puffer[8192];
static size_t belegt = 0;

static int test_printf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    int n = vsnprintf(puffer + belegt, sizeof puffer - belegt, format, args);
    va_end(args);
    if (n > 0) {
        belegt += (size_t)n;
        if (belegt >= sizeof puffer) { belegt = sizeof puffer - 1; }
    }
    return n;
}

static void puffer_leeren(void) {
    belegt = 0;
    puffer[0] = '\0';
}

#define printf test_printf
#include "student_control.c"
#define main fallrechner_main
#include "fallrechner.c"
#undef main
#undef printf

#define EINGABEDATEI "pruefe_eingabe.txt"

// Schreibt text in die Eingabedatei und verbindet sie mit stdin.
static int eingabe_setzen(const char *text) {
    FILE *f = fopen(EINGABEDATEI, "w");
    if (f == NULL) { return 0; }
    fputs(text, f);
    fclose(f);
    return freopen(EINGABEDATEI, "r", stdin) != NULL;
}

static int enthaelt(const char *text) {
    return strstr(puffer, text) != NULL;
}

int main(void) {
    const char *failures[4];
    int count = 0;

    // test_kein_schub: Im freien Fall bleiben Schub und Winkel 0. Die Stellwerte
    // sind vorbelegt wie in der Engine (zuletzt gültige Werte, hier 0).
    int power = 0, angle = 0;
    puffer_leeren();
    student_control_logic(3000.0, 1234.57, 0.0, -12.34, 1500,
                          &power, &angle);
    if (power != 0 || angle != 0) {
        failures[count++] = "test_kein_schub";
    }

    // test_telemetrie: genau eine Zeile mit Flugzeit, Höhe, Abstand zum
    // Boden und Vertikalgeschwindigkeit, je eine Nachkommastelle und Einheit.
    // Erwartet für y = 1234.57 m und vs = -12.34 m/s: 3.3 s, 1234.6 m,
    // 1134.6 m und -12.3 m/s. Vorzeichenfehler (-3.3 s, -1134.6 m) fallen
    // ausdrücklich durch.
    int zeilen = 0;
    for (size_t i = 0; i < belegt; i++) {
        if (puffer[i] == '\n') { zeilen++; }
    }
    int zeile_ok = zeilen == 1 && belegt > 0 && puffer[belegt - 1] == '\n';
    if (!zeile_ok || !enthaelt("3.3 s") || !enthaelt("1234.6 m")
        || !enthaelt("1134.6 m") || !enthaelt("-12.3 m/s")
        || enthaelt("-3.3 s") || enthaelt("-1134.6 m")) {
        failures[count++] = "test_telemetrie";
    }

    // test_fallrechner: Eingabe 2600 liefert 37.4 s und 138.9 m/s.
    if (!eingabe_setzen("2600\n")) {
        printf("{\"tests\": 4, \"failures\": [], "
               "\"errors\": [\"eingabedatei\"]}\n");
        return 2;
    }
    puffer_leeren();
    int rc = fallrechner_main();
    if (rc != 0 || !enthaelt("37.4 s") || !enthaelt("138.9 m/s")) {
        failures[count++] = "test_fallrechner";
    }

    // test_fallrechner_eingabefehler: Eingabe abc endet mit Rückgabewert 1.
    if (!eingabe_setzen("abc\n")) {
        printf("{\"tests\": 4, \"failures\": [], "
               "\"errors\": [\"eingabedatei\"]}\n");
        return 2;
    }
    puffer_leeren();
    rc = fallrechner_main();
    if (rc != 1) {
        failures[count++] = "test_fallrechner_eingabefehler";
    }
    remove(EINGABEDATEI);

    printf("{\"tests\": 4, \"failures\": [");
    for (int i = 0; i < count; i++) {
        printf("%s\"%s\"", i > 0 ? ", " : "", failures[i]);
    }
    printf("], \"errors\": []}\n");
    return count == 0 ? 0 : 1;
}
