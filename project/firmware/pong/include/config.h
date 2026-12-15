// include/config.h : brochage de la console (XIAO ESP32S3 Plus) et réglages du Pong
#pragma once

#include <Arduino.h>

// Commandes de la carte soudée
constexpr int PIN_JOYSTICK_X      = D0;
constexpr int PIN_JOYSTICK_Y      = D1;
constexpr int PIN_JOYSTICK_SELECT = D2;
constexpr int PIN_BUTTON          = D5;   // SW1
constexpr int PIN_BUTTON_2        = D6;   // SW2 (pas utilisé par le Pong 1 joueur)

// Écran TFT ST7789 (SPI)
constexpr int PIN_TFT_RESET = D7;
constexpr int PIN_TFT_DC    = D8;
constexpr int PIN_TFT_SCK   = D9;
constexpr int PIN_TFT_MOSI  = D10;
constexpr int PIN_TFT_CS    = -1;   // CS relié à GND : pas de broche

// ---------- Pong (tuto « Collisions, machine à états et Pong ») ----------
// Écran en portrait
constexpr int SCREEN_WIDTH     = 240;
constexpr int SCREEN_HEIGHT    = 320;
constexpr int SCORE_BAR_HEIGHT = 24;     // bandeau score / vies en haut

// Boucle de jeu : une image toutes les 16 ms (environ 60 par seconde)
constexpr uint32_t FRAME_TIME_MS = 16;

// Raquette (en bas de l'écran)
constexpr int   PADDLE_WIDTH     = 40;
constexpr int   PADDLE_HEIGHT    = 6;
constexpr int   PADDLE_MARGIN    = 10;   // écart entre la raquette et le bas
constexpr float PADDLE_MAX_SPEED = 5.0f; // pixels par image, joystick à fond

// Balle
constexpr int   BALL_SIZE  = 6;
constexpr float BALL_SPEED = 3.0f;       // pixels par image

// Partie
constexpr uint32_t SERVE_DELAY_MS = 1000; // pause avant chaque service
constexpr int      START_LIVES    = 3;

// Anti « effet tunnel » : en une image, la balle ne doit pas pouvoir
// traverser la raquette sans la toucher
static_assert(BALL_SPEED < PADDLE_HEIGHT, "Balle trop rapide : elle peut traverser la raquette");
