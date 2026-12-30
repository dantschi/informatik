// ampel.c – Labor 9, Teil A (Referenzlösung)
// Fußgängerampel als Zustandsautomat. Das Programm liest Ereignisse als
// Zeichen bis zum Ende der Eingabe: t = Taste gedrückt, z = Zeit des
// aktuellen Zustands abgelaufen. Nach jedem Ereignis gibt es aus, was die
// Ampel anzeigt.
//
// Übersetzen und starten (Windows: .\ampel.exe):
//   gcc -std=c17 -Wall -Wextra ampel.c -o ampel
//   echo "t z z z" | ./ampel
#include <stdio.h>

// Zustände der Ampel. Anfangszustand ist AUTOS_GRUEN.
typedef enum { AUTOS_GRUEN, AUTOS_GELB, FUSSGAENGER_GRUEN, AUTOS_ROTGELB }
    Ampelzustand;

// Gibt aus, was die Ampel im Zustand z anzeigt (eine Zeile).
// Eingabe:      z  Zustand
void lampen_ausgeben(Ampelzustand z) {
    switch (z) {
    case AUTOS_GRUEN:
        printf("Autos gruen   | Fussgaenger rot\n");
        break;
    case AUTOS_GELB:
        printf("Autos gelb    | Fussgaenger rot\n");
        break;
    case FUSSGAENGER_GRUEN:
        printf("Autos rot     | Fussgaenger gruen\n");
        break;
    case AUTOS_ROTGELB:
        printf("Autos rotgelb | Fussgaenger rot\n");
        break;
    default:                      // Wert ohne Konstante
        printf("Stoerung\n");
        break;
    }
}

// Folgezustand der Ampel bei einem Ereignis (Zustandsübergang).
// Eingaben:     zustand   aktueller Zustand
//               ereignis  't' (Taste) oder 'z' (Zeit abgelaufen)
// Rückgabe:     Folgezustand laut Zustandsdiagramm. Sieht der Zustand für
//               das Ereignis keinen Übergang vor, der aktuelle Zustand.
//               Bei einem Wert von zustand, der keiner Konstanten
//               entspricht, AUTOS_GELB: Zuerst werden die Autos angehalten.
// Vorbedingung: ereignis ist 't' oder 'z' (prüft main)
Ampelzustand schalten(Ampelzustand zustand, char ereignis) {
    Ampelzustand neu = zustand;          // ohne passenden Übergang: bleibt
    switch (zustand) {
    case AUTOS_GRUEN:
        if (ereignis == 't') {
            neu = AUTOS_GELB;            // Anforderung: Autos anhalten
        }                                // z: kein Zeitgeber aktiv
        break;
    case AUTOS_GELB:
        if (ereignis == 'z') {
            neu = FUSSGAENGER_GRUEN;
        }                                // t: Anforderung läuft schon
        break;
    case FUSSGAENGER_GRUEN:
        if (ereignis == 'z') {
            neu = AUTOS_ROTGELB;
        }
        break;
    case AUTOS_ROTGELB:
        if (ereignis == 'z') {
            neu = AUTOS_GRUEN;
        }
        break;
    default:                             // unerwarteter Wert: sicherer
        neu = AUTOS_GELB;                // Zustand, Autos anhalten
        break;
    }
    return neu;
}

int main(void) {
    Ampelzustand zustand = AUTOS_GRUEN;  // Anfangszustand
    char ereignis;                       // gelesenes Zeichen
    int anzahl = 0;                      // Anzahl der gültigen Ereignisse

    printf("Start   ");
    lampen_ausgeben(zustand);
    // Das Leerzeichen vor %c überspringt Leerzeichen und Zeilenenden; die
    // Schleife endet am Ende der Eingabe (scanf liefert dann EOF).
    while (scanf(" %c", &ereignis) == 1) {
        if (ereignis == 't' || ereignis == 'z') {
            zustand = schalten(zustand, ereignis);
            anzahl++;
            printf("%c  ->   ", ereignis);
            lampen_ausgeben(zustand);
        } else {
            printf("%c  ungueltig, ignoriert\n", ereignis);
        }
    }
    printf("Ende der Eingabe, gueltige Ereignisse: %d\n", anzahl);
    return 0;
}
