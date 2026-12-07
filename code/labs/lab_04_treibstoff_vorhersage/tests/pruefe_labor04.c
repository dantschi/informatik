// pruefe_labor04.c – Selbsttest für Labor 4. Diese Datei bitte nicht verändern.
//
// Aufruf aus dem Ordner starter/ (Windows: .\pruefe.exe statt ./pruefe):
//   gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor04.c -o pruefe -lm
//   ./pruefe
//
// Ausgabe (eine Zeile JSON): {"tests": 13, "failures": [...], "errors": []}
// "failures" nennt die nicht bestandenen Tests. Rückgabewert 0: alles bestanden.
//
// Der Test bindet die Engine und Ihre student_control.c direkt ein; das main()
// der Engine wird dafür umbenannt. Damit der Test lesen kann, was Ihre
// Steuerung und Ihre Vorflugprognose ausgeben, leitet er printf in Ihrer
// Datei in einen Puffer um. Die Tests laufen in der Reihenfolge dieser Datei:
// Die ersten beiden Aufrufe Ihrer Steuerung sind die ersten des Programms
// (Flugzeit 0,0 und 0,1 s). Die Stellwerte sind bei jedem Aufruf vorbelegt
// wie in der Engine. Danach ruft der Test student_init() mehrmals direkt auf,
// so wie die Engine vor jedem Flug, und liest die Prognose aus dem Puffer.
// Endet eine Schleife in student_init() nicht, hängt der Test, ohne eine
// JSON-Zeile auszugeben; brechen Sie ihn dann mit Strg+C ab.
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

// Puffer für die Ausgaben der Steuerung und der Prognose. Läuft er voll, etwa
// während des ganzen Flugs in test_landung, werden weitere Ausgaben verworfen.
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

// text steht in der ersten Zeile der Ausgabe.
static int in_erster_zeile(const char *text) {
    const char *fund = strstr(puffer, text);
    const char *ende = strchr(puffer, '\n');
    return fund != NULL && (ende == NULL || fund < ende);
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

// Vorflugprognose wie vor einem Flug: student_init() mit dem Startzustand
// x = 3000 m, Höhe y, hs = 0, Vertikalgeschwindigkeit vs und Treibstoff fuel.
// Die Ausgabe der Prognose steht danach im Puffer.
static void prognose(double y, double vs, int fuel) {
    puffer_leeren();
    student_init(3000.0, y, 0.0, vs, fuel);
}

int main(void) {
    const char *failures[13];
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
    // Engine ruft dabei auch student_init() auf; Prognose und Telemetrie des
    // ganzen Flugs laufen in den Puffer.
    SimConfig cfg;
    SimState ende;
    szenario_laden(0, &cfg);
    puffer_leeren();
    if (run_simulation(&cfg, 0, &ende) != RESULT_LANDED) {
        failures[count++] = "test_landung";
    }

    // test_init_flugzeit: student_init() setzt die Flugzeit auf 0 zurück.
    // Nach den Aufrufen oben ist sie längst größer als 0; nach student_init()
    // beginnt die nächste Telemetriezeile mit "t =   0.0 s".
    steuern(-10.0, 1500, 0, &w1);
    prognose(2700.0, 0.0, 1500);
    steuern(-10.0, 1500, 0, &w1);
    if (!beginnt_mit("t =   0.0 s")) {
        failures[count++] = "test_init_flugzeit";
    }

    // test_kopfzeile: Die Prognose beginnt mit einer Zeile "Vorflugprognose"
    // mit Höhe, Vertikalgeschwindigkeit und Treibstoff des Startzustands.
    prognose(1234.57, -12.34, 321);
    if (!beginnt_mit("Vorflugprognose") || !in_erster_zeile("1234.6 m")
        || !in_erster_zeile("-12.3 m/s") || !in_erster_zeile("321 l")) {
        failures[count++] = "test_kopfzeile";
    }

    // test_prognose_10s: 10 s Vollgas sind 100 Schritte zu je 0,5 l. 1500 l
    // reichen; geprüft wird außerdem der Grenzfall aus Teil B a) des
    // Laborblatts und ein Tank, der vor Ablauf der 10 s leer ist (42 l).
    prognose(2700.0, 0.0, 1500);
    int p1 = enthaelt("10 s Vollgas: reicht\n");
    prognose(2700.0, 0.0, 50);
    int p2 = enthaelt("10 s Vollgas: reicht\n");
    prognose(2700.0, 0.0, 42);
    int p3 = enthaelt("10 s Vollgas: reicht nicht, leer nach 8.4 s");
    if (!p1 || !p2 || !p3) {
        failures[count++] = "test_prognose_10s";
    }

    // test_brenndauer: Schritte zu je 0,5 l zählen, solange mindestens 0,5 l
    // übrig sind: 1500 l reichen 300.0 s, 3 l 0.6 s, ein leerer Tank 0.0 s.
    prognose(2700.0, 0.0, 1500);
    int b1 = enthaelt("Brenndauer bei Vollgas: 300.0 s");
    prognose(2700.0, 0.0, 3);
    int b2 = enthaelt("Brenndauer bei Vollgas: 0.6 s");
    prognose(2700.0, 0.0, 0);
    int b3 = enthaelt("Brenndauer bei Vollgas: 0.0 s");
    if (!b1 || !b2 || !b3) {
        failures[count++] = "test_brenndauer";
    }

    // test_freier_fall: freier Fall im Schrittverfahren der Engine bis zur
    // Höhe der Landezone (100 m). Die Werte stammen aus Läufen der Engine
    // ohne Schub: aus 2700 m in Ruhe (Szenario 0, Labor 2), aus 1000 m in
    // Ruhe und aus 1000 m mit vs = -20 m/s.
    prognose(2700.0, 0.0, 1500);
    int f1 = enthaelt("Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s");
    prognose(1000.0, 0.0, 1500);
    int f2 = enthaelt("Freier Fall bis zum Boden: 22.0 s, Aufprall mit 81.6 m/s");
    prognose(1000.0, -20.0, 1500);
    int f3 = enthaelt("Freier Fall bis zum Boden: 17.3 s, Aufprall mit 84.2 m/s");
    if (!f1 || !f2 || !f3) {
        failures[count++] = "test_freier_fall";
    }

    printf("{\"tests\": 13, \"failures\": [");
    for (int i = 0; i < count; i++) {
        printf("%s\"%s\"", i > 0 ? ", " : "", failures[i]);
    }
    printf("], \"errors\": []}\n");
    return count == 0 ? 0 : 1;
}
