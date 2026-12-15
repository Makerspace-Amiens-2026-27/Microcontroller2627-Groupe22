// game.h : la grille, le serpent, les pommes, le score et la machine à états.
// Ce module ne sait rien de l'écran ni du réseau : il calcule, les autres affichent.
#pragma once

#include <Arduino.h>

enum class Direction : uint8_t { None, Up, Down, Left, Right };
enum class Phase     : uint8_t { Menu, Playing, GameOver };
enum class Mode      : uint8_t { Solo, Duo };
enum class CellState : uint8_t { Empty, Snake, Apple };
enum class EndCause  : uint8_t { None, Wall, Body, GridFull };

struct Cell {
    int8_t col;   // 0 à GRID_COLS - 1
    int8_t row;   // 0 à GRID_ROWS - 1
};

// Ce qui a changé pendant un pas du serpent : tout ce que l'écran doit redessiner
struct StepResult {
    Cell newHead;        // nouvelle tête
    Cell oldHead;        // ancienne tête, qui devient du corps
    Cell oldTail;        // ancienne queue
    bool tailFreed;      // false quand le serpent vient de grandir (la queue reste)
    bool ate;            // une pomme a été mangée
    bool appleSpawned;   // une nouvelle pomme est apparue
    Cell apple;          // sa position
};

void gameInit();   // au démarrage : phase Menu

// Appelée à chaque image (16 ms) avec les entrées du joueur.
// Renvoie true si le serpent a avancé d'une case pendant cet appel.
bool gameUpdate(uint32_t nowMs, Direction joystick, bool startPressed);

// Lecture de l'état, pour l'affichage et le moniteur série
Phase gamePhase();
Mode gameMenuChoice();
const StepResult& gameLastStep();
EndCause gameEndCause();
int gameScore();
int gameBestScore();
bool gameNewRecord();
int gameLength();
Cell gameSnakeCell(int i);   // i = 0 : la tête, i = longueur - 1 : la queue
bool gameHasApple();
Cell gameApple();
Direction gameDirection();
const char* directionName(Direction d);
