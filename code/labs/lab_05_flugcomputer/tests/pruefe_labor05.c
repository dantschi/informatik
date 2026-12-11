// pruefe_labor05.c – Selbsttest für Labor 5. Diese Datei bitte nicht verändern.
//
// Aufruf aus dem Ordner starter/ (Windows: .\pruefe.exe statt ./pruefe):
//   gcc -std=c17 -Wall -Wextra -I. ../tests/pruefe_labor05.c lander_physik.c -o pruefe -lm
//   ./pruefe
//
// Ausgabe (eine Zeile JSON): {"tests": 19, "failures": [...], "errors": []}
// "failures" nennt die nicht bestandenen Tests. Rückgabewert 0: alles bestanden.
//
// Der Test bindet die Engine und Ihre student_control.c direkt ein; das main()
// der Engine wird dafür umbenannt. Ihr Modul lander_physik.c übersetzt GCC
// dagegen getrennt und bindet es dazu, genau wie beim Programm lander; es
// steht deshalb im Befehl. Damit der Test lesen kann, was Ihre Steuerung und
// Ihre Vorflugprognose ausgeben, leitet er printf in Ihrer student_control.c
// in einen Puffer um. Die Funktionen in lander_physik.c geben nichts aus.
//
// Die Tests laufen in der Reihenfolge dieser Datei: Die ersten beiden Aufrufe
// Ihrer Steuerung sind die ersten des Programms (Flugzeit 0,0 und 0,1 s).
// Die Stellwerte sind bei jedem Aufruf vorbelegt wie in der Engine. Endet
// eine Schleife in student_init() nicht, hängt der Test, ohne eine JSON-Zeile
// auszugeben; brechen Sie ihn dann mit Strg+C ab.
//
// Verträge früherer Labore: Telemetrieformat (Labor 2), gezählte Flugzeit,
// Hysterese, Treibstoffbedingung und Reserve-Warnung (Labor 3) sowie die
// Vorflugprognose (Labor 4) gelten weiter. Seit Labor 5 fällt die Sonde frei,
// bis der Abstand über Grund den Bremsweg mit Vollgas plus Sicherheitsabstand
// erreicht; erst danach regelt der Zweipunktregler aus Labor 3. Die
// Reglertests aus Labor 3 rufen die Steuerung deshalb 50 m über der
// Landezone auf, wo die Sonde bei jeder geprüften Geschwindigkeit (ab
// 15 m/s, Bremsweg ab 87 m) schon bremst, unabhängig vom Sicherheitsabstand; nur die Formatprüfung bleibt in
// 1234,57 m Höhe.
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

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Schnittstelle des Moduls; Ihre student_control.c bindet sie noch einmal
// ein, der Include-Guard verhindert die doppelte Verarbeitung.
#include "lander_physik.h"

#define Y_FORMAT 1234.57       // Höhe der Formatprüfung (Labor 2) in m
#define Y_BREMSEN 150.0        // 50 m über der Landezone: Bremsbereich

// Puffer für die Ausgaben der Steuerung und der Prognose. Läuft er voll, etwa
// während eines ganzen Flugs in test_landung, werden weitere Ausgaben
// verworfen.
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

// Gleitkommawerte nicht auf exakte Gleichheit prüfen: Die erwarteten Werte
// sind auf drei Nachkommastellen gerundet.
static int nahe(double ist, double soll) {
    return fabs(ist - soll) < 0.001;
}

// Ein Aufruf der Steuerung in der Höhe y mit der Vertikalgeschwindigkeit vs
// und dem Treibstoff fuel. *out_power ist wie in der Engine mit dem zuletzt
// gültigen Stellwert schub_vorher vorbelegt, *out_angle mit 0. Liefert den
// neuen Schub und in *winkel den neuen Winkel; die Ausgabe der Steuerung
// steht danach im Puffer.
static int steuern(double y, double vs, int fuel, int schub_vorher,
                   int *winkel) {
    int power = schub_vorher;
    int angle = 0;
    puffer_leeren();
    student_control_logic(3000.0, y, 0.0, vs, fuel, &power, &angle);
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

// Ein ganzer Flug im Szenario nr ohne Animation. Prognose und Telemetrie
// laufen in den Puffer.
static int flug_gelandet(int nr) {
    SimConfig cfg;
    SimState ende;
    szenario_laden(nr, &cfg);
    puffer_leeren();
    return run_simulation(&cfg, 0, &ende) == RESULT_LANDED;
}

int main(void) {
    const char *failures[19];
    int count = 0;
    int w1 = 0, w2 = 0;

    // Aufruf 1 (Flugzeit 0,0 s) und Aufruf 2 (0,1 s). Die Sonde sinkt bereits
    // mit 50 m/s; das ist kein freier Fall aus der Ruhe.
    int schub = steuern(Y_FORMAT, -50.0, 1500, 0, &w1);
    int zeile_ok = eine_zeile() && beginnt_mit("t = ")
                   && enthaelt("1234.6 m") && enthaelt("1134.6 m")
                   && enthaelt("-50.0 m/s") && !enthaelt("-1134.6 m");
    int erste_ok = beginnt_mit("t =   0.0 s");
    steuern(Y_FORMAT, -50.0, 1500, schub, &w1);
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

    // test_einschalten: Im Bremsbereich schaltet der Regler unter der
    // Einschaltschwelle -30 m/s von 0 auf Vollgas 5, genau bei -30.0 m/s
    // noch nicht. Der Winkel bleibt 0.
    int e1 = steuern(Y_BREMSEN, -30.1, 1500, 0, &w1);
    int e2 = steuern(Y_BREMSEN, -30.0, 1500, 0, &w2);
    if (e1 != 5 || e2 != 0 || w1 != 0 || w2 != 0) {
        failures[count++] = "test_einschalten";
    }

    // test_ausschalten: Über der Ausschaltschwelle -20 m/s schaltet der Regler
    // von 5 auf 0, genau bei -20.0 m/s noch nicht.
    int a1 = steuern(Y_BREMSEN, -19.9, 1500, 5, &w1);
    int a2 = steuern(Y_BREMSEN, -20.0, 1500, 5, &w2);
    if (a1 != 0 || a2 != 5) {
        failures[count++] = "test_ausschalten";
    }

    // test_hysterese: Zwischen den Schwellwerten bleibt der Schaltzustand
    // erhalten: Bei -25 m/s bleibt 5 bei 5 und 0 bei 0.
    int h1 = steuern(Y_BREMSEN, -25.0, 1500, 5, &w1);
    int h2 = steuern(Y_BREMSEN, -25.0, 1500, 0, &w2);
    if (h1 != 5 || h2 != 0) {
        failures[count++] = "test_hysterese";
    }

    // test_kein_treibstoff: Bei leerem Tank (fuel 0) schaltet der Regler den
    // Schub ab, auch unter der Einschaltschwelle.
    int k = steuern(Y_BREMSEN, -50.0, 0, 5, &w1);
    if (k != 0) {
        failures[count++] = "test_kein_treibstoff";
    }

    // test_reserve: Bei 99 l enthält die Zeile RESERVE, bei 100 l nicht. Die
    // Zeile zeigt den neuen Stellwert als "Schub = ..." hinter den Feldern
    // aus Labor 2.
    steuern(Y_BREMSEN, -50.0, 99, 0, &w1);
    int r1 = eine_zeile() && enthaelt("RESERVE")
             && steht_hinter("m/s", "Schub = 5");
    steuern(Y_BREMSEN, -15.0, 100, 5, &w2);
    int r2 = eine_zeile() && !enthaelt("RESERVE")
             && steht_hinter("m/s", "Schub = 0");
    if (!r1 || !r2) {
        failures[count++] = "test_reserve";
    }

    // test_landung: Der Flug in Szenario 0 endet mit einer Landung.
    if (!flug_gelandet(0)) {
        failures[count++] = "test_landung";
    }

    // test_init_flugzeit: student_init() setzt die Flugzeit auf 0 zurück.
    // Nach den Aufrufen oben ist sie längst größer als 0; nach student_init()
    // beginnt die nächste Telemetriezeile mit "t =   0.0 s".
    steuern(Y_FORMAT, -10.0, 1500, 0, &w1);
    prognose(2700.0, 0.0, 1500);
    steuern(Y_FORMAT, -10.0, 1500, 0, &w1);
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
    // reichen, genau 50 l auch; 42 l reichen nur 8,4 s.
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
    // Höhe der Landezone (100 m): aus 2700 m in Ruhe, aus 1000 m in Ruhe und
    // aus 1000 m mit vs = -20 m/s.
    prognose(2700.0, 0.0, 1500);
    int f1 = enthaelt("Freier Fall bis zum Boden: 37.4 s, Aufprall mit 138.8 m/s");
    prognose(1000.0, 0.0, 1500);
    int f2 = enthaelt("Freier Fall bis zum Boden: 22.0 s, Aufprall mit 81.6 m/s");
    prognose(1000.0, -20.0, 1500);
    int f3 = enthaelt("Freier Fall bis zum Boden: 17.3 s, Aufprall mit 84.2 m/s");
    if (!f1 || !f2 || !f3) {
        failures[count++] = "test_freier_fall";
    }

    // test_gesamtgeschwindigkeit (Labor 5, Unit-Test): Betrag aus beiden
    // Komponenten, unabhängig von deren Vorzeichen; Randfall Stillstand.
    if (!nahe(gesamtgeschwindigkeit(3.0, -4.0), 5.0)
        || !nahe(gesamtgeschwindigkeit(0.0, -50.0), 50.0)
        || !nahe(gesamtgeschwindigkeit(-30.0, 40.0), 50.0)
        || !nahe(gesamtgeschwindigkeit(0.0, 0.0), 0.0)) {
        failures[count++] = "test_gesamtgeschwindigkeit";
    }

    // test_abstand_ueber_grund: y - 100 m, auch genau auf und unter der
    // Landezone (negativ, kein Betrag).
    if (!nahe(abstand_ueber_grund(1234.57), 1134.57)
        || !nahe(abstand_ueber_grund(100.0), 0.0)
        || !nahe(abstand_ueber_grund(40.0), -60.0)) {
        failures[count++] = "test_abstand_ueber_grund";
    }

    // test_bremsweg: v * v / (2 * (stufe - 3.711)) für die bremsenden
    // Stufen 4 und 5; Randfall v = 0 ergibt den Weg 0.
    if (!nahe(bremsweg(40.0, 5), 620.636)
        || !nahe(bremsweg(40.0, 4), 2768.166)
        || !nahe(bremsweg(69.4, 5), 1868.254)
        || !nahe(bremsweg(0.0, 5), 0.0)) {
        failures[count++] = "test_bremsweg";
    }

    // test_bremsweg_fehlerwert: Die Stufen 0 bis 3 bremsen nicht
    // (stufe <= g); die Funktion liefert dann den Fehlerwert -1.0.
    int fehlerwert_ok = 1;
    for (int stufe = 0; stufe <= 3; stufe++) {
        if (!nahe(bremsweg(40.0, stufe), -1.0)) {
            fehlerwert_ok = 0;
        }
    }
    if (!fehlerwert_ok) {
        failures[count++] = "test_bremsweg_fehlerwert";
    }

    // test_bremspunkt: Oberhalb des Bremspunkts fällt die Sonde frei, auch
    // wenn sie schneller als 30 m/s sinkt. Bei 60 m/s beträgt der Bremsweg
    // mit Vollgas 1396.4 m, mit 100 m Sicherheitsabstand 1496.4 m: Bei
    // 1550 m Abstand kein Schub, bei 1450 m Vollgas. 2600 m Abstand bei
    // 50 m/s liegen weit über dem Bremspunkt (969.7 m + 100 m).
    int s1 = steuern(2700.0, -50.0, 1500, 0, &w1);
    int s2 = steuern(1650.0, -60.0, 1500, 0, &w1);
    int s3 = steuern(1550.0, -60.0, 1500, 0, &w1);
    if (s1 != 0 || s2 != 0 || s3 != 5) {
        failures[count++] = "test_bremspunkt";
    }

    // test_landung_szenario_1: Mit nur 300 l Treibstoff landet die Sonde,
    // wenn sie lange frei fällt und erst am Bremspunkt bremst.
    if (!flug_gelandet(1)) {
        failures[count++] = "test_landung_szenario_1";
    }

    printf("{\"tests\": 19, \"failures\": [");
    for (int i = 0; i < count; i++) {
        printf("%s\"%s\"", i > 0 ? ", " : "", failures[i]);
    }
    printf("], \"errors\": []}\n");
    return count == 0 ? 0 : 1;
}
