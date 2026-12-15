// include/config.h : brochage de la console et réglages du Snake
#pragma once

#include <Arduino.h>

// ---------- Brochage de la carte soudée ----------
constexpr int PIN_JOYSTICK_X      = D0;
constexpr int PIN_JOYSTICK_Y      = D1;
constexpr int PIN_JOYSTICK_SELECT = D2;
constexpr int PIN_SW1             = D5;
constexpr int PIN_SW2             = D6;

constexpr int PIN_TFT_RESET = D7;
constexpr int PIN_TFT_DC    = D8;
constexpr int PIN_TFT_SCK   = D9;
constexpr int PIN_TFT_MOSI  = D10;
constexpr int PIN_TFT_CS    = -1;   // CS relié à GND : pas de broche

// ---------- Écran et boucle de jeu ----------
constexpr int SCREEN_WIDTH     = 240;
constexpr int SCREEN_HEIGHT    = 320;
constexpr int SCORE_BAR_HEIGHT = 24;   // bandeau en haut
constexpr uint32_t FRAME_TIME_MS = 16; // une image toutes les 16 ms

// ---------- Grille ----------
constexpr int CELL_SIZE = 12;          // une case = 12 x 12 pixels
constexpr int GRID_COLS = 20;          // colonnes 0 à 19
constexpr int GRID_ROWS = 24;          // lignes 0 à 23
constexpr int GRID_X    = 0;                  // coin haut gauche de la grille, en pixels
constexpr int GRID_Y    = SCORE_BAR_HEIGHT;   // juste sous le bandeau

static_assert(GRID_X + GRID_COLS * CELL_SIZE <= SCREEN_WIDTH,  "Grille trop large pour l'écran");
static_assert(GRID_Y + GRID_ROWS * CELL_SIZE <= SCREEN_HEIGHT, "Grille trop haute pour l'écran");

// ---------- Serpent ----------
constexpr int      SNAKE_START_LENGTH = 4;
constexpr int      SNAKE_MAX_LENGTH   = GRID_COLS * GRID_ROWS;   // toute la grille
constexpr uint32_t SNAKE_STEP_MS      = 150;                     // une case toutes les 150 ms

// ---------- Joystick ----------
constexpr int   JOYSTICK_DEADZONE       = 300;
constexpr float JOYSTICK_TURN_THRESHOLD = 0.5f;   // inclinaison mini pour tourner
// Sens des axes par rapport à l'écran (mettre -1.0f pour inverser un axe)
constexpr float JOYSTICK_X_DIRECTION = -1.0f;     // inversé sur notre carte (vu avec le Pong)
constexpr float JOYSTICK_Y_DIRECTION = -1.0f;    // inversé aussi sur notre carte

// ---------- Menu ----------
constexpr bool DUO_AVAILABLE = false;   // le mode duo arrive avec le réseau (jalon 2)

// ---------- Consommation et moniteur série ----------
// Fréquence du processeur : 240 MHz par défaut, beaucoup plus qu'il n'en faut pour le
// Snake. 160 MHz consomme moins et laisse assez de marge pour le Wi-Fi au jalon 2.
constexpr uint32_t CPU_FREQ_MHZ = 160;
// Messages de debug au moniteur série (virages, pommes, fin de partie)
constexpr bool DEBUG_SERIAL = true;
