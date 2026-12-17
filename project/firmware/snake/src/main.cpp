// main.cpp : Snake en solo sur la console (jalon 1, exigences C1 à C8)
//   Menu -> partie -> fin -> menu. Le serpent avance d'une case toutes les 150 ms,
//   tourne au joystick sans demi-tour, mange les pommes, grandit, et meurt sur un mur
//   ou sur son corps. Aucun delay() dans loop().
// Au démarrage : NE PAS toucher au joystick (calibration du centre).
// Moniteur série à 115200 : virages, pommes et fin de partie, rien d'autre.
#include <Arduino.h>
#include "config.h"
#include "input.h"
#include "game.h"
#include "renderer.h"

// Messages au moniteur série (debug) : seulement les virages, les pommes et la mort.
// Le moins possible : chaque message prend du temps à envoyer.
static void logChanges(Phase before, Direction dirBefore, bool moved) {
    if (!DEBUG_SERIAL) return;
    if (moved && gameDirection() != dirBefore) {
        Serial.printf("Direction %s\n", directionName(gameDirection()));
    }
    if (moved && gameLastStep().ate) {
        Serial.printf("Pomme : score %d\n", gameScore());
    }
    if (before == Phase::Playing && gamePhase() == Phase::GameOver) {
        const char* cause[] = {"-", "mur", "corps", "grille pleine"};
        Serial.printf("Fin (%s) : score %d\n", cause[(int)gameEndCause()], gameScore());
    }
}

void setup() {
    // Moins de MHz = moins de courant ; le jeu n'a pas besoin de 240 MHz
    setCpuFrequencyMhz(CPU_FREQ_MHZ);

    // Port série NON bloquant. Sur l'USB d'un PC, si aucun moniteur ne lit le port,
    // chaque print attendait jusqu'à 100 ms que le PC vide le tampon : le jeu
    // se figeait à chaque virage. Sur un chargeur secteur, il n'y a pas de PC,
    // donc pas d'attente : c'est pour ça que ça marchait sur secteur.
#if ARDUINO_USB_CDC_ON_BOOT && ARDUINO_USB_MODE
    Serial.setTxTimeoutMs(0);
#endif
    Serial.begin(115200);
    delay(1500);   // USB natif : laisser le temps au port d'apparaître (setup seulement)

    inputInit();
    rendererInit();
    gameInit();
    rendererDraw(false);   // premier écran : le menu
}

void loop() {
    static uint32_t lastFrameMs = 0;
    uint32_t nowMs = millis();
    if (nowMs - lastFrameMs < FRAME_TIME_MS) {
        return;   // pas encore l'heure de la prochaine image
    }
    lastFrameMs = nowMs;

    // 1. Lire les entrées
    Direction joystick = inputReadDirection();
    bool startPressed = inputStartPressed();

    // 2. Mettre à jour le jeu (le serpent n'avance que toutes les 150 ms)
    Phase phaseBefore = gamePhase();
    Direction dirBefore = gameDirection();
    bool moved = gameUpdate(nowMs, joystick, startPressed);

    // 3. Dessiner seulement ce qui a changé
    rendererDraw(moved);

    logChanges(phaseBefore, dirBefore, moved);
}
