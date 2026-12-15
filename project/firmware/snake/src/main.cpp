// main.cpp : Snake en solo sur la console (jalon 1, exigences C1 à C8)
//   Menu -> partie -> fin -> menu. Le serpent avance d'une case toutes les 150 ms,
//   tourne au joystick sans demi-tour, mange les pommes, grandit, et meurt sur un mur
//   ou sur son corps. Aucun delay() dans loop().
// Au démarrage : NE PAS toucher au joystick (calibration du centre).
// Moniteur série à 115200 : changements de phase, directions, pommes, fin de partie.
#include <Arduino.h>
#include "config.h"
#include "input.h"
#include "game.h"
#include "renderer.h"

static const char* phaseName(Phase p) {
    switch (p) {
        case Phase::Menu:     return "Menu";
        case Phase::Playing:  return "Partie";
        case Phase::GameOver: return "Fin";
    }
    return "?";
}

// Messages au moniteur série pour suivre la partie (debug)
static void logChanges(Phase before, Direction dirBefore, bool moved) {
    if (gamePhase() != before) {
        Serial.printf("%s -> %s\n", phaseName(before), phaseName(gamePhase()));
        if (gamePhase() == Phase::GameOver) {
            const char* cause[] = {"-", "mur", "corps", "grille pleine"};
            Serial.printf("  fin : %s, score %d, record %d\n",
                          cause[(int)gameEndCause()], gameScore(), gameBestScore());
        }
    }
    if (moved) {
        Cell h = gameSnakeCell(0);
        if (gameDirection() != dirBefore) {
            Serial.printf("Direction %s (tete en %d,%d)\n", directionName(gameDirection()), h.col, h.row);
        }
        if (gameLastStep().ate) {
            Cell a = gameApple();
            Serial.printf("Pomme mangee : score %d, longueur %d, nouvelle pomme en %d,%d\n",
                          gameScore(), gameLength(), a.col, a.row);
        }
    }
}

void setup() {
    Serial.begin(115200);
    delay(1500);   // USB natif : laisser le temps au port d'apparaître
    Serial.println();
    Serial.println("=== Snake : jalon 1 (solo) ===");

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
