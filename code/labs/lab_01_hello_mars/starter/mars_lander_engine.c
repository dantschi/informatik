// =====================================================================
// DHBW MARS LANDER SIMULATION v2.0 – der Simulator ("Engine")
// Laborprojekt Informatik I (T4EIT1002), DHBW Stuttgart, CC BY 4.0
//
// Diese Datei verändern Sie im Labor NICHT. Sie bleibt von Labor 1 bis zum
// Testat dieselbe. Startzustand, Gelände, Schwerkraft und Wind wählen Sie
// über Kommandozeilenoptionen (Übersicht: ./lander --hilfe).
//
// Sprache: C17 (ISO/IEC 9899:2018). Übersetzen zusammen mit Ihrer Steuerung:
//   gcc -std=c17 -Wall -Wextra mars_lander_engine.c student_control.c -o lander -lm
// Starten (Windows: .\lander.exe statt ./lander):
//   ./lander                      Animation im Terminal, Szenario 0
//   ./lander --ohne-animation     ohne Grafik, nur Ausgaben und Endergebnis
//   ./lander --szenario 4         Startzustand und Gelände von Szenario 4
//
// Modell (didaktische Vereinfachung): Die Sonde ist ein Massepunkt. Schub
// und Neigung wirken sofort; die Masse bleibt trotz Treibstoffverbrauch
// gleich. Die Bewegung wird in Schritten von 0,1 s berechnet; Bodenkontakt
// wird jeweils am Ende eines Schritts geprüft. Schubstufe p (0 ... 5)
// beschleunigt mit p m/s^2 und verbraucht p Liter Treibstoff pro Sekunde.
// Gelandet ist die Sonde, wenn sie auf einem ebenen Geländeabschnitt von
// mindestens 500 m Breite mit |vs| < 40 m/s und |hs| < 20 m/s aufsetzt.
//
// Wind (nur mit --wind oder Szenario 5): Der Wind beschleunigt die Sonde
// waagrecht mit WIND_FAKTOR * w. Vereinfachung: Die Kraft hängt nur von
// der Windgeschwindigkeit w ab, nicht von der Geschwindigkeit der Sonde.
// w schwankt um den Mittelwert w0: w = w0 * (1 + 0,25 * sin(2 pi t / 7 s))
// plus eine Störung von höchstens +-1 m/s aus einem festen Pseudozufalls-
// generator, damit jeder Lauf gleich verläuft. Ohne Wind ist w = 0 und die
// Physik identisch mit v1.2.
//
// Änderungen gegenüber v1.1 (Vorjahr), Einzelheiten in code/engine/README.md
// des Kursrepositorys:
// - Schnittstelle vollständig: student_init() vor dem ersten Schritt,
//   student_finish() nach dem Flug, Konstanten im Header; *out_power und
//   *out_angle enthalten beim Aufruf die zuletzt gültigen Stellwerte.
// - Szenarien 0 bis 5 und Kommandozeilenoptionen statt Änderungen im Code.
// - terrain_points stimmt mit der Anzahl der Geländepunkte überein (bisher
//   Lesezugriff hinter das Array-Ende, undefiniertes Verhalten).
// - Bodenkontakt an der Geländehöhe statt erst bei y = 0; Landezone ist jeder
//   ebene Abschnitt ab 500 m Breite.
// - Treibstoffverbrauch p Liter pro Sekunde statt p Liter pro 0,1-s-Schritt;
//   Schub höchstens so groß, wie der verbleibende Treibstoff erlaubt.
// - Übersetzbar mit -std=c17 ohne Warnung (nanosleep statt usleep); ANSI-
//   Steuerzeichen statt system("cls"/"clear"), auch unter Windows.
// =====================================================================

#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L   // macht nanosleep bei -std=c17 sichtbar
#endif

#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "mars_lander.h"

// --- OS-SPEZIFISCHE FUNKTIONEN ---
#ifdef _WIN32
#include <windows.h>
static void wait_ms(int ms) { Sleep((DWORD)ms); }
static void enable_ansi(void) {
    // Aktiviert ANSI-Steuerzeichen (ENABLE_VIRTUAL_TERMINAL_PROCESSING = 0x0004)
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | 0x0004);
    }
}
#else
#include <time.h>
static void wait_ms(int ms) {
    struct timespec t = { .tv_sec = ms / 1000, .tv_nsec = (long)(ms % 1000) * 1000000L };
    nanosleep(&t, NULL);
}
static void enable_ansi(void) { }
#endif

// --- ANSI-ESCAPE TRICKS (Gegen Flackern) ---
// Funktioniert im VS Code Terminal und modernen Konsolen
static void hide_cursor(void) { printf("\033[?25l"); }
static void show_cursor(void) { printf("\033[?25h"); }
static void move_cursor_home(void) { printf("\033[H"); } // Springt nach oben links

// --- KONSTANTEN DER ENGINE (gemeinsame Konstanten stehen in mars_lander.h) ---
#define WIDTH 80             // Breite der Anzeige in Zeichen
#define HEIGHT 25            // Höhe der Anzeige in Zeilen
#define MAX_X 7000.0         // Breite der Welt in m
#define MAX_Y 3000.0         // Höhe der Welt in m
#define PI 3.14159265358979323846
#define WIND_FAKTOR 0.05     // Beschleunigung durch Wind je m/s Windgeschwindigkeit, in 1/s
#define WIND_PERIODE 7.0     // Periode der Böen in s
#define WIND_STARTWERT 20261u // Startwert des Pseudozufallsgenerators
#define SZENARIO_ANZAHL 6

// --- ANSI-FARBCODES ---
#define ANSI_RED     "\033[31m"
#define ANSI_YELLOW  "\033[33m"
#define ANSI_ORANGE  "\033[38;5;208m"  // Orange (256-color mode)
#define ANSI_RESET   "\033[0m"

// --- GELÄNDE ---
// Standardgelände (Szenarien 0 bis 3 und 5): eine Landezone 2500 ... 3500 m.
static const Point gelaende_standard[] = {
    {0, 1000}, {1000, 2000}, {1500, 1500}, {2000, 1000},
    {2500, 100}, {3500, 100}, // Landezone
    {4000, 800}, {5500, 1500}, {7000, 800}
};
// Gelände von Szenario 4: drei ebene Abschnitte; der linke ist mit 300 m zu
// schmal, Landezonen sind 2200 ... 2800 m und 4300 ... 5500 m.
static const Point gelaende_szenario4[] = {
    {0, 1500}, {800, 900}, {1100, 900}, {1700, 1600},
    {2200, 300}, {2800, 300}, {3400, 1000}, {3800, 700},
    {4300, 200}, {5500, 200}, {6200, 1300}, {7000, 900}
};
#define PUNKTE(feld) ((int)(sizeof feld / sizeof feld[0]))

// Aktuelles Gelände, sichtbar für die Steuerung (mars_lander.h). Vorbelegt mit
// dem Standardgelände; run_simulation() übernimmt das Gelände des Szenarios.
// Die Physik rechnet mit einer eigenen Kopie (world), damit ein versehentlicher
// Schreibzugriff der Steuerung auf terrain[] den Flug nicht verändert.
Point terrain[GELAENDE_MAX] = {
    {0, 1000}, {1000, 2000}, {1500, 1500}, {2000, 1000},
    {2500, 100}, {3500, 100},
    {4000, 800}, {5500, 1500}, {7000, 800}
};
int terrain_points = PUNKTE(gelaende_standard);

static Point world[GELAENDE_MAX];  // Gelände, mit dem die Physik rechnet
static int world_points = 0;

// Höhe des Geländes g (n Punkte) an der Stelle x: lineare Interpolation.
static double height_at(const Point *g, int n, double x) {
    for (int i = 0; i < n - 1; i++) {
        if (x >= g[i].x && x <= g[i + 1].x) {
            double m = (g[i + 1].y - g[i].y) / (g[i + 1].x - g[i].x);
            return g[i].y + m * (x - g[i].x);
        }
    }
    return 0.0; // außerhalb des beschriebenen Geländes
}

static double ground_height(double x) {
    return height_at(world, world_points, x);
}

// Liegt x auf einem ebenen Abschnitt, der mindestens LANDEZONE_MIN_BREITE breit
// ist? An einem Geländepunkt zählen beide angrenzenden Abschnitte.
static int in_landing_zone(double x) {
    for (int i = 0; i < world_points - 1; i++) {
        if (x >= world[i].x && x <= world[i + 1].x
            && world[i].y == world[i + 1].y
            && world[i + 1].x - world[i].x >= LANDEZONE_MIN_BREITE) {
            return 1;
        }
    }
    return 0;
}

// --- KONFIGURATION EINES FLUGS ---
typedef struct {
    int szenario;
    double start_x, start_y;    // Startposition in m
    double start_hs, start_vs;  // Startgeschwindigkeit in m/s
    int treibstoff;             // Starttreibstoff in Litern
    double schwerkraft;         // Fallbeschleunigung in m/s^2
    double wind;                // mittlere Windgeschwindigkeit w0 in m/s
    const Point *gelaende;
    int gelaende_punkte;
} SimConfig;

// Startzustand und Gelände der öffentlichen Szenarien 0 bis 5.
static int szenario_laden(int nr, SimConfig *cfg) {
    SimConfig c = {
        .szenario = nr, .start_x = 3000.0, .start_y = 2700.0,
        .start_hs = 0.0, .start_vs = 0.0, .treibstoff = 1500,
        .schwerkraft = SCHWERKRAFT_MARS, .wind = 0.0,
        .gelaende = gelaende_standard, .gelaende_punkte = PUNKTE(gelaende_standard)
    };
    switch (nr) {
    case 0: // über der Mitte der Landezone, in Ruhe
        break;
    case 1: // wie 0, aber knapper Treibstoff
        c.treibstoff = 300;
        break;
    case 2: // 1500 m links der Mitte der Landezone, in Ruhe
        c.start_x = 1500.0;
        break;
    case 3: // 2500 m rechts der Mitte, schon auf dem Weg nach links
        c.start_x = 5500.0;
        c.start_hs = -30.0;
        break;
    case 4: // wie 0, aber Gelände mit drei ebenen Abschnitten
        c.gelaende = gelaende_szenario4;
        c.gelaende_punkte = PUNKTE(gelaende_szenario4);
        break;
    case 5: // wie 2, mit Seitenwind von rechts
        c.start_x = 1500.0;
        c.wind = -6.0;
        break;
    default:
        return 0;
    }
    *cfg = c;
    return 1;
}

// --- ERGEBNIS EINER SIMULATION (Werte wie ERGEBNIS_... in mars_lander.h) ---
typedef enum {
    RESULT_LANDED = ERGEBNIS_GELANDET,
    RESULT_CRASHED = ERGEBNIS_ABSTURZ,
    RESULT_SIGNAL_LOST = ERGEBNIS_SIGNAL_VERLOREN,
    RESULT_OUT_OF_FUEL = ERGEBNIS_TREIBSTOFF_LEER
} SimResult;

typedef struct {
    double t, x, y, hs, vs; // Zeit in s, Position in m, Geschwindigkeit in m/s
    int fuel, power, angle;
    double wind;            // Windgeschwindigkeit im letzten Schritt in m/s
} SimState;

// --- WIND ---
static double current_wind = 0.0;           // Rückgabewert von wind_messen()
static uint32_t wind_random = WIND_STARTWERT;

double wind_messen(void) {
    return current_wind;
}

// Windgeschwindigkeit zur Zeit t für den Mittelwert w0 (siehe Dateikopf).
static double compute_wind(double w0, double t) {
    if (w0 == 0.0) { return 0.0; }
    wind_random = wind_random * 1664525u + 1013904223u;          // LCG modulo 2^32
    double noise = (double)(wind_random >> 8) / 8388608.0 - 1.0;  // -1 <= noise < 1
    return w0 * (1.0 + 0.25 * sin(2.0 * PI * t / WIND_PERIODE)) + noise;
}

// --- EXPLOSIONS-ANIMATION ---
static void show_explosion(double crash_x, double crash_y) {
    // Berechne Bildschirmposition (ähnlich wie in draw_scene)
    int s_col = (int)((crash_x / MAX_X) * WIDTH);
    int s_row = HEIGHT - 1 - (int)((crash_y / MAX_Y) * HEIGHT);

    // Stelle sicher, dass Position im gültigen Bereich ist
    if (s_col < 0) { s_col = 0; }
    if (s_col >= WIDTH - 1) { s_col = WIDTH - 2; }  // -2 damit 2x2 passt
    if (s_row < 0) { s_row = 0; }
    if (s_row >= HEIGHT - 1) { s_row = HEIGHT - 2; }

    // 2x2 Animationsframes mit bunten Zeichen
    const char *frames[][2] = {
        {ANSI_YELLOW "**" ANSI_RESET, ANSI_YELLOW "**" ANSI_RESET},  // Start
        {ANSI_ORANGE "##" ANSI_RESET, ANSI_ORANGE "##" ANSI_RESET},  // intensiv
        {ANSI_RED "XX" ANSI_RESET, ANSI_RED "XX" ANSI_RESET},        // sehr intensiv
        {ANSI_RED "##" ANSI_RESET, ANSI_RED "##" ANSI_RESET},        // Maximum
        {ANSI_ORANGE "**" ANSI_RESET, ANSI_ORANGE "**" ANSI_RESET},  // abklingend
        {ANSI_YELLOW ".." ANSI_RESET, ANSI_YELLOW ".." ANSI_RESET},  // Rauch
        {". ", " ."}                                                 // ausklingend
    };
    int num_frames = (int)(sizeof frames / sizeof frames[0]);

    for (int i = 0; i < num_frames; i++) {
        // Header-Zeile (1) + s_row Zeilen nach unten, dann s_col Spalten nach rechts
        printf("\033[%d;%dH%s", 2 + s_row, 1 + s_col, frames[i][0]);
        printf("\033[%d;%dH%s", 3 + s_row, 1 + s_col, frames[i][1]);
        fflush(stdout);
        wait_ms(120);
    }
    printf("\033[%d;1H", HEIGHT + 3); // Cursor unter die Statuszeile
}

// --- GRAFIK ENGINE ---
static void draw_scene(double ship_x, double ship_y) {
    char buffer[HEIGHT][WIDTH + 1];

    // 1. Buffer leeren
    for (int i = 0; i < HEIGHT; i++) {
        memset(buffer[i], ' ', WIDTH);
        buffer[i][WIDTH] = '\0';
    }

    // 2. Gelände zeichnen
    for (int col = 0; col < WIDTH; col++) {
        double world_x = (col / (double)WIDTH) * MAX_X;
        int screen_y = HEIGHT - 1 - (int)((ground_height(world_x) / MAX_Y) * HEIGHT);
        if (screen_y >= 0 && screen_y < HEIGHT) { buffer[screen_y][col] = '.'; }
        for (int k = screen_y + 1; k < HEIGHT; k++) { buffer[k][col] = '#'; }
    }

    // 3. Raumschiff zeichnen
    int s_col = (int)((ship_x / MAX_X) * WIDTH);
    int s_row = HEIGHT - 1 - (int)((ship_y / MAX_Y) * HEIGHT);
    if (s_row >= 0 && s_row < HEIGHT && s_col >= 0 && s_col < WIDTH) {
        buffer[s_row][s_col] = 'A';
    }

    // 4. Ausgabe (OHNE CLEAR SCREEN): nach oben links springen und überschreiben
    move_cursor_home();
    printf("--- DHBW MARS LANDER SIMULATION v2.0 ---\n");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", buffer[i]);
    }
}

static void print_status(const SimState *s, int with_wind) {
    // Die Leerzeichen am Ende löschen Reste von längeren alten Zahlen
    if (with_wind) {
        printf("H: %4.0fm | V-Speed: %5.1f | Fuel: %4d | Schub: %d | Ang: %3d | Wind: %+5.1f    \n",
               s->y, s->vs, s->fuel, s->power, s->angle, s->wind);
    } else {
        printf("H: %4.0fm | V-Speed: %5.1f | Fuel: %4d | Schub: %d | Ang: %3d      \n",
               s->y, s->vs, s->fuel, s->power, s->angle);
    }
}

// --- SIMULATION ---
// Führt einen Flug mit der Konfiguration cfg vom Startzustand bis zum Ende
// durch. Mit animated != 0 wird jeder Schritt im Terminal gezeichnet, sonst
// läuft alles ohne eigene Ausgabe der Engine.
static SimResult run_simulation(const SimConfig *cfg, int animated, SimState *end) {
    SimState s = {
        .t = 0.0, .x = cfg->start_x, .y = cfg->start_y, .hs = cfg->start_hs,
        .vs = cfg->start_vs, .fuel = cfg->treibstoff, .power = 0, .angle = 0, .wind = 0.0
    };
    long fuel_tenths = 10L * s.fuel;  // Treibstoff intern in 0,1 Liter
    double dt_physics = SCHRITTWEITE; // Physik rechnet mit 0,1-s-Schritten
    int dt_wait_ms = 50;              // Anzeige: 50 ms pro Schritt -> doppelte Echtzeit
    int with_wind = cfg->wind != 0.0;
    SimResult result;

    // Gelände des Szenarios übernehmen (Kopie für die Physik und für die
    // Steuerung), Wind zurücksetzen
    world_points = cfg->gelaende_punkte;
    terrain_points = cfg->gelaende_punkte;
    for (int i = 0; i < world_points; i++) {
        world[i] = cfg->gelaende[i];
        terrain[i] = cfg->gelaende[i];
    }
    wind_random = WIND_STARTWERT;
    current_wind = compute_wind(cfg->wind, s.t);
    s.wind = current_wind;

    if (animated) {
        enable_ansi();
        printf("--- DHBW MARS LANDER SIMULATION v2.0 --- Szenario %d ---\n", cfg->szenario);
        fflush(stdout);
    }
    student_init(s.x, s.y, s.hs, s.vs, s.fuel);
    if (animated) {
        printf("\nStartklar. Druecken Sie ENTER, um den Flug zu starten...");
        fflush(stdout);
        getchar();
        hide_cursor();
        printf("\033[2J");  // Bildschirm einmal zu Beginn löschen
    }

    for (;;) {
        int req_power = s.power, req_angle = s.angle;  // zuletzt gültige Stellwerte
        student_control_logic(s.x, s.y, s.hs, s.vs, s.fuel, &req_power, &req_angle);

        // Stellwerte auf den zulässigen Bereich begrenzen
        if (req_power > 5) { req_power = 5; }
        if (req_power < 0) { req_power = 0; }
        if (req_angle > 90) { req_angle = 90; }
        if (req_angle < -90) { req_angle = -90; }
        if (req_power > fuel_tenths) { req_power = (int)fuel_tenths; } // nur mit Treibstoff
        s.power = req_power;
        s.angle = req_angle;

        double rad = s.angle * (PI / 180.0);
        double a_x = -sin(rad) * s.power;
        double a_y = cos(rad) * s.power - cfg->schwerkraft;
        if (with_wind) { a_x += WIND_FAKTOR * s.wind; }

        // Physik-Update (Euler-Verfahren: erst Geschwindigkeit, dann Position)
        s.hs += a_x * dt_physics;
        s.vs += a_y * dt_physics;
        s.x += s.hs * dt_physics;
        s.y += s.vs * dt_physics;
        s.t += dt_physics;
        fuel_tenths -= s.power;         // p Liter/s = p Zehntelliter pro 0,1 s
        if (fuel_tenths < 0) { fuel_tenths = 0; }
        s.fuel = (int)(fuel_tenths / 10);

        if (s.x < 0.0 || s.x > MAX_X || s.y > MAX_Y) {
            result = RESULT_SIGNAL_LOST;
            break;
        }
        double ground = ground_height(s.x);
        if (s.y <= ground) {
            s.y = ground;
            int in_zone = in_landing_zone(s.x);
            result = (in_zone && fabs(s.vs) < LANDUNG_MAX_VS && fabs(s.hs) < LANDUNG_MAX_HS)
                     ? RESULT_LANDED : RESULT_CRASHED;
            break;
        }
        if (fuel_tenths <= 0) {
            result = RESULT_OUT_OF_FUEL;
            break;
        }
        if (animated) {
            draw_scene(s.x, s.y);
            print_status(&s, with_wind);
            fflush(stdout);
            wait_ms(dt_wait_ms);
        }
        current_wind = compute_wind(cfg->wind, s.t);  // Wind für den nächsten Schritt
        s.wind = current_wind;
    }

    if (animated) {
        draw_scene(s.x, s.y);
        print_status(&s, with_wind);
        if (result == RESULT_CRASHED) { show_explosion(s.x, s.y); }
        show_cursor();
        fflush(stdout);
    }
    student_finish((int)result);
    *end = s;
    return result;
}

static void print_result(SimResult result, const SimState *s) {
    switch (result) {
    case RESULT_LANDED:
        printf("\n>>> ERFOLG! Der Adler ist gelandet! <<<\n");
        break;
    case RESULT_CRASHED:
        printf("\n>>> CRASH! <<<\n");
        if (fabs(s->vs) >= LANDUNG_MAX_VS) { printf("Grund: Zu schnell (Max vertikal 40).\n"); }
        else if (fabs(s->hs) >= LANDUNG_MAX_HS) { printf("Grund: Zu schnell (Max horizontal 20).\n"); }
        else { printf("Grund: Landezone verfehlt.\n"); }
        break;
    case RESULT_SIGNAL_LOST:
        printf("\n>>> MISSION FAILED: Signal verloren! <<<\n");
        break;
    case RESULT_OUT_OF_FUEL:
        printf("\n>>> MISSION FAILED: Treibstoff leer! <<<\n");
        break;
    }
    printf("Endzustand nach %.1f s: x = %.0f m | H: %.0f m | H-Speed: %.1f | V-Speed: %.1f | Fuel: %d\n",
           s->t, s->x, s->y, s->hs, s->vs, s->fuel);
}

// Ergebnis als eine JSON-Zeile, immer die letzte Zeile der Ausgabe.
static void print_result_json(SimResult result, const SimState *s, const SimConfig *cfg) {
    static const char *names[] = { "gelandet", "absturz", "signal_verloren", "treibstoff_leer" };
    printf("{\"ergebnis\": \"%s\", \"code\": %d, \"szenario\": %d, \"zeit\": %.1f, "
           "\"x\": %.2f, \"y\": %.2f, \"hs\": %.2f, \"vs\": %.2f, \"treibstoff\": %d}\n",
           names[result], (int)result, cfg->szenario, s->t, s->x, s->y, s->hs, s->vs, s->fuel);
}

// --- KOMMANDOZEILE ---
static void print_usage(FILE *out) {
    fprintf(out,
        "Aufruf: ./lander [Optionen]   (Windows: .\\lander.exe [Optionen])\n"
        "  --ohne-animation     ohne Grafik: nur Ausgaben der Steuerung und Endergebnis\n"
        "  --szenario N         Startzustand und Gelaende von Szenario N (0 bis 5, Standard 0)\n"
        "  --start-x X          Startposition x in m (0 bis 7000)\n"
        "  --start-y Y          Starthoehe in m (0 bis 3000)\n"
        "  --start-hs HS        Start-Horizontalgeschwindigkeit in m/s (-200 bis 200)\n"
        "  --start-vs VS        Start-Vertikalgeschwindigkeit in m/s (-200 bis 200)\n"
        "  --treibstoff L       Starttreibstoff in ganzen Litern (0 bis 9999)\n"
        "  --schwerkraft G      Fallbeschleunigung in m/s^2 (0.1 bis 30, Mars 3.711)\n"
        "  --wind W             mittlere Windgeschwindigkeit in m/s, positiv nach rechts (-30 bis 30)\n"
        "  --ergebnis-json      zusaetzlich das Ergebnis als JSON-Zeile (letzte Zeile mit --ohne-animation)\n"
        "  --hilfe              diese Uebersicht\n"
        "Zahlen mit Dezimalpunkt, z. B. --schwerkraft 1.62. Die uebrigen Optionen\n"
        "ueberschreiben die Werte des Szenarios, unabhaengig von der Reihenfolge.\n"
        "Der Startpunkt muss ueber dem Gelaende liegen.\n");
}

// Liest eine Zahl aus text; gibt 1 zurück, wenn text vorhanden und vollständig
// eine Zahl im Bereich min ... max ist.
static int parse_number(const char *text, double min, double max, double *value) {
    if (text == NULL) { return 0; }
    char *rest;
    double v = strtod(text, &rest);
    if (rest == text || *rest != '\0' || !(v >= min && v <= max)) { return 0; }
    *value = v;
    return 1;
}

static int is_integer(double v) {
    return v == floor(v);
}

// --- HAUPTPROGRAMM ---
int main(int argc, char *argv[]) {
    int animated = 1, json = 0;
    double szenario = 0.0;
    double start_x = 0.0, start_y = 0.0, start_hs = 0.0, start_vs = 0.0;
    double treibstoff = 0.0, schwerkraft = 0.0, wind = 0.0;
    int set_x = 0, set_y = 0, set_hs = 0, set_vs = 0, set_fuel = 0, set_g = 0, set_wind = 0;

    for (int i = 1; i < argc; i++) {
        const char *opt = argv[i];
        const char *val = (i + 1 < argc) ? argv[i + 1] : NULL;
        int ok = 1, known = 1;
        if (strcmp(opt, "--ohne-animation") == 0) { animated = 0; continue; }
        if (strcmp(opt, "--ergebnis-json") == 0) { json = 1; continue; }
        if (strcmp(opt, "--hilfe") == 0) { print_usage(stdout); return 0; }
        if (strcmp(opt, "--szenario") == 0) {
            ok = parse_number(val, 0, SZENARIO_ANZAHL - 1, &szenario) && is_integer(szenario);
        } else if (strcmp(opt, "--start-x") == 0) {
            ok = set_x = parse_number(val, 0.0, MAX_X, &start_x);
        } else if (strcmp(opt, "--start-y") == 0) {
            ok = set_y = parse_number(val, 0.0, MAX_Y, &start_y);
        } else if (strcmp(opt, "--start-hs") == 0) {
            ok = set_hs = parse_number(val, -200.0, 200.0, &start_hs);
        } else if (strcmp(opt, "--start-vs") == 0) {
            ok = set_vs = parse_number(val, -200.0, 200.0, &start_vs);
        } else if (strcmp(opt, "--treibstoff") == 0) {
            ok = set_fuel = parse_number(val, 0.0, 9999.0, &treibstoff) && is_integer(treibstoff);
        } else if (strcmp(opt, "--schwerkraft") == 0) {
            ok = set_g = parse_number(val, 0.1, 30.0, &schwerkraft);
        } else if (strcmp(opt, "--wind") == 0) {
            ok = set_wind = parse_number(val, -30.0, 30.0, &wind);
        } else {
            ok = known = 0;
        }
        if (!known) {
            fprintf(stderr, "Unbekannte Option: %s\n\n", opt);
            print_usage(stderr);
            return 2;
        }
        if (!ok) {
            fprintf(stderr, "Fehlender oder ungueltiger Wert fuer %s%s%s\n\n",
                    opt, val != NULL ? ": " : "", val != NULL ? val : "");
            print_usage(stderr);
            return 2;
        }
        i++;  // Wert der Option überspringen
    }

    SimConfig cfg;
    if (!szenario_laden((int)szenario, &cfg)) { return 2; }  // durch den Parser ausgeschlossen
    if (set_x) { cfg.start_x = start_x; }
    if (set_y) { cfg.start_y = start_y; }
    if (set_hs) { cfg.start_hs = start_hs; }
    if (set_vs) { cfg.start_vs = start_vs; }
    if (set_fuel) { cfg.treibstoff = (int)treibstoff; }
    if (set_g) { cfg.schwerkraft = schwerkraft; }
    if (set_wind) { cfg.wind = wind; }
    if (cfg.start_y <= height_at(cfg.gelaende, cfg.gelaende_punkte, cfg.start_x)) {
        fprintf(stderr, "Startpunkt x = %.0f m, y = %.0f m liegt nicht ueber dem Gelaende.\n\n",
                cfg.start_x, cfg.start_y);
        print_usage(stderr);
        return 2;
    }

    SimState end;
    SimResult result = run_simulation(&cfg, animated, &end);
    print_result(result, &end);
    if (json) { print_result_json(result, &end, &cfg); }

    if (animated) {
        printf("\nDruecken Sie ENTER zum Beenden...");
        fflush(stdout);
        getchar();
    }
    return 0;
}
