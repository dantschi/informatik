// pruefe_labor03.c – Selbsttest für Labor 3. Diese Datei bitte nicht verändern.
//
// Aufruf aus dem Ordner starter/ (Windows: .\pruefe.exe statt ./pruefe):
//   gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor03.c -o pruefe -lm
//   ./pruefe
//
// Ausgabe (eine Zeile JSON): {"tests": 8, "failures": [...], "errors": []}
// "failures" nennt die nicht bestandenen Tests. Rückgabewert 0: alles bestanden.
//
// Der Test bindet die Engine und Ihre student_control.c direkt ein; das main()
// der Engine wird dafür umbenannt. Damit der Test lesen kann, was Ihre
// Steuerung ausgibt, leitet er printf in Ihrer Datei in einen Puffer um. Die
// Tests laufen in der Reihenfolge dieser Datei: Die ersten beiden Aufrufe
// Ihrer Steuerung sind die ersten des Programms (Flugzeit 0,0 und 0,1 s).
// Die Stellwerte sind bei jedem Aufruf vorbelegt wie in der Engine.
//
// Hinweis für Lehrende: Die Engine steht vor allen anderen Includes, weil sie
// _POSIX_C_SOURCE vor dem ersten Systemheader festlegt. Ein Makro mit dem
// Namen einer Bibliotheksfunktion (#define printf ...) nach #include
// <stdio.h> ist nach C17 7.1.3 formal undefiniertes Verhalten. Es wird hier
// bewusst als Testtechnik eingesetzt und ist mit GCC, Clang und MinGW-GCC
// erprobt; in eigenem Code nicht nachahmen.
#define main engine_main
#include "mars_lander_engine.c"
#undef main

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Puffer für die Ausgaben der Steuerung. Läuft er voll, etwa während des
// ganzen Flugs in test_landung, werden weitere Ausgaben verworfen.
static char puffer[4096];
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
#undef printf

static int enthaelt(const char *text) {
    return strstr(puffer, text) != NULL;
}

static int beginnt_mit(const char *text) {
    return strncmp(puffer, text, strlen(text)) == 0;
}

// text_hinten steht in der Ausgabe hinter text_vorn.
static int steht_hinter(const char *text_vorn, const char *text_hinten) {
    const char *vorn = strstr(puffer, text_vorn);
    const char *hinten = strstr(puffer, text_hinten);
    return vorn != NULL && hinten != NULL && hinten > vorn;
}

// Genau eine Zeile: Das einzige Zeilenende steht am Schluss der Ausgabe.
static int eine_zeile(void) {
    int zeilen = 0;
    for (size_t i = 0; i < belegt; i++) {
        if (puffer[i] == '\n') { zeilen++; }
    }
    return zeilen == 1 && belegt > 0 && puffer[belegt - 1] == '\n';
}

// Ein Aufruf der Steuerung in 1234.57 m Höhe mit der Vertikalgeschwindigkeit
// vs und dem Treibstoff fuel. *out_power ist wie in der Engine mit dem
// zuletzt gültigen Stellwert schub_vorher vorbelegt, *out_angle mit 0.
// Liefert den neuen Schub und in *winkel den neuen Winkel; die Ausgabe der
// Steuerung steht danach im Puffer.
static int steuern(double vs, int fuel, int schub_vorher, int *winkel) {
    int power = schub_vorher;
    int angle = 0;
    puffer_leeren();
    student_control_logic(3000.0, 1234.57, 0.0, vs, fuel, &power, &angle);
    *winkel = angle;
    return power;
}

int main(void) {
    const char *failures[8];
    int count = 0;
    int w1 = 0, w2 = 0;

    // Aufruf 1 (Flugzeit 0,0 s) und Aufruf 2 (0,1 s). Die Sonde sinkt bereits
    // mit 50 m/s; das ist kein freier Fall aus der Ruhe.
    int schub = steuern(-50.0, 1500, 0, &w1);
    int zeile_ok = eine_zeile() && beginnt_mit("t = ")
                   && enthaelt("1234.6 m") && enthaelt("1134.6 m")
                   && enthaelt("-50.0 m/s") && !enthaelt("-1134.6 m");
    int erste_ok = beginnt_mit("t =   0.0 s");
    steuern(-50.0, 1500, schub, &w1);
    int zweite_ok = beginnt_mit("t =   0.1 s");

    // test_telemetrie: Vertrag aus Labor 2. Genau eine Zeile je Aufruf; sie
    // beginnt mit "t = " und enthält Höhe, Abstand zur Landezone (100 m) und
    // Vertikalgeschwindigkeit mit je einer Nachkommastelle und Einheit.
    if (!zeile_ok) {
        failures[count++] = "test_telemetrie";
    }

    // test_flugzeit: Die Flugzeit wird gezählt, nicht aus vs berechnet. Der
    // erste Aufruf zeigt "t =   0.0 s", der zweite "t =   0.1 s".
    if (!erste_ok || !zweite_ok) {
        failures[count++] = "test_flugzeit";
    }

    // test_einschalten: Unter der Einschaltschwelle -30 m/s schaltet der
    // Regler von 0 auf Vollgas 5, genau bei -30.0 m/s noch nicht. Der Winkel
    // bleibt 0.
    int e1 = steuern(-30.1, 1500, 0, &w1);
    int e2 = steuern(-30.0, 1500, 0, &w2);
    if (e1 != 5 || e2 != 0 || w1 != 0 || w2 != 0) {
        failures[count++] = "test_einschalten";
    }

    // test_ausschalten: Über der Ausschaltschwelle -20 m/s schaltet der Regler
    // von 5 auf 0, genau bei -20.0 m/s noch nicht.
    int a1 = steuern(-19.9, 1500, 5, &w1);
    int a2 = steuern(-20.0, 1500, 5, &w2);
    if (a1 != 0 || a2 != 5) {
        failures[count++] = "test_ausschalten";
    }

    // test_hysterese: Zwischen den Schwellwerten bleibt der Schaltzustand
    // erhalten: Bei -25 m/s bleibt 5 bei 5 und 0 bei 0.
    int h1 = steuern(-25.0, 1500, 5, &w1);
    int h2 = steuern(-25.0, 1500, 0, &w2);
    if (h1 != 5 || h2 != 0) {
        failures[count++] = "test_hysterese";
    }

    // test_kein_treibstoff: Bei leerem Tank (fuel 0) schaltet der Regler den
    // Schub ab, auch unter der Einschaltschwelle.
    int k = steuern(-50.0, 0, 5, &w1);
    if (k != 0) {
        failures[count++] = "test_kein_treibstoff";
    }

    // test_reserve: Bei 99 l enthält die Zeile RESERVE, bei 100 l nicht. Die
    // Zeile zeigt den neuen Stellwert als "Schub = ..." hinter den Feldern
    // aus Labor 2.
    steuern(-50.0, 99, 0, &w1);
    int r1 = eine_zeile() && enthaelt("RESERVE")
             && steht_hinter("m/s", "Schub = 5");
    steuern(-10.0, 100, 5, &w2);
    int r2 = eine_zeile() && !enthaelt("RESERVE")
             && steht_hinter("m/s", "Schub = 0");
    if (!r1 || !r2) {
        failures[count++] = "test_reserve";
    }

    // test_landung: Der Flug in Szenario 0 endet mit einer Landung. Die
    // Telemetrie des ganzen Flugs läuft in den Puffer.
    SimConfig cfg;
    SimState ende;
    szenario_laden(0, &cfg);
    puffer_leeren();
    if (run_simulation(&cfg, 0, &ende) != RESULT_LANDED) {
        failures[count++] = "test_landung";
    }

    printf("{\"tests\": 8, \"failures\": [");
    for (int i = 0; i < count; i++) {
        printf("%s\"%s\"", i > 0 ? ", " : "", failures[i]);
    }
    printf("], \"errors\": []}\n");
    return count == 0 ? 0 : 1;
}
