// game.cpp : la grille, le serpent, les pommes, le score et la machine à états
#include "game.h"
#include "config.h"

// ---------- Données ----------
// Corps du serpent : tableau circulaire. body[headIndex] est la tête ; en remontant
// le tableau vers l'arrière, on parcourt le corps jusqu'à la queue.
static Cell body[SNAKE_MAX_LENGTH];
static int headIndex = 0;
static int length = 0;

// Occupation de chaque case : vide, serpent ou pomme
static CellState grid[GRID_COLS][GRID_ROWS];

static Phase phase = Phase::Menu;
static Mode menuChoice = Mode::Solo;
static Direction lastMenuJoystick = Direction::None;

static Direction direction = Direction::Right;           // direction prise au dernier pas
static Direction requestedDirection = Direction::Right;  // demandée au joystick
static uint32_t lastStepMs = 0;

static bool hasApple = false;
static Cell apple = {0, 0};

static int score = 0;
static int bestScore = 0;          // gardé tant que la console reste allumée
static bool newRecord = false;
static EndCause endCause = EndCause::None;
static StepResult lastStep;

// ---------- Outils ----------
static bool isOpposite(Direction a, Direction b) {
    return (a == Direction::Up    && b == Direction::Down)  ||
           (a == Direction::Down  && b == Direction::Up)    ||
           (a == Direction::Left  && b == Direction::Right) ||
           (a == Direction::Right && b == Direction::Left);
}

static bool insideGrid(Cell c) {
    return c.col >= 0 && c.col < GRID_COLS && c.row >= 0 && c.row < GRID_ROWS;
}

// Pose une pomme sur une case libre tirée au hasard (C3).
// On tire un numéro parmi les cases libres, puis on va chercher la case qui porte ce
// numéro : ça marche même quand la grille est presque pleine, sans boucle d'essais.
// Renvoie false s'il n'y a plus aucune case libre.
static bool spawnApple() {
    int freeCells = GRID_COLS * GRID_ROWS - length;
    if (freeCells <= 0) {
        hasApple = false;
        return false;
    }
    int target = random(freeCells);   // 0 à freeCells - 1
    for (int c = 0; c < GRID_COLS; c++) {
        for (int r = 0; r < GRID_ROWS; r++) {
            if (grid[c][r] != CellState::Empty) continue;
            if (target == 0) {
                apple = {(int8_t)c, (int8_t)r};
                grid[c][r] = CellState::Apple;
                hasApple = true;
                return true;
            }
            target--;
        }
    }
    return false;
}

// Nouvelle partie : grille vide, serpent de 4 cases au centre vers la droite, une pomme
static void startGame(uint32_t nowMs) {
    for (int c = 0; c < GRID_COLS; c++) {
        for (int r = 0; r < GRID_ROWS; r++) {
            grid[c][r] = CellState::Empty;
        }
    }

    length = SNAKE_START_LENGTH;
    int startCol = GRID_COLS / 2;
    int startRow = GRID_ROWS / 2;
    for (int i = 0; i < length; i++) {
        // body[0] : la queue (à gauche) ... body[length - 1] : la tête
        Cell c = {(int8_t)(startCol - (length - 1) + i), (int8_t)startRow};
        body[i] = c;
        grid[c.col][c.row] = CellState::Snake;
    }
    headIndex = length - 1;

    direction = Direction::Right;
    requestedDirection = Direction::Right;
    score = 0;
    newRecord = false;
    endCause = EndCause::None;
    lastStepMs = nowMs;
    spawnApple();
}

static void endGame(EndCause cause) {
    endCause = cause;
    if (score > bestScore) {
        bestScore = score;
        newRecord = true;
    }
    phase = Phase::GameOver;
}

// Avance le serpent d'une case (C1), avec les pommes (C3) et les collisions (C4).
// Renvoie true si le serpent a bougé, false si la partie vient de se terminer.
static bool stepSnake() {
    // 1. Direction demandée, sauf demi-tour (C2). On compare à la direction
    //    réellement prise au dernier pas : deux virages rapides entre deux pas ne
    //    peuvent donc pas faire un demi-tour.
    if (!isOpposite(requestedDirection, direction)) {
        direction = requestedDirection;
    }

    // 2. Case visée par la tête
    Cell head = body[headIndex];
    Cell next = head;
    switch (direction) {
        case Direction::Up:    next.row--; break;
        case Direction::Down:  next.row++; break;
        case Direction::Left:  next.col--; break;
        case Direction::Right: next.col++; break;
        case Direction::None:  break;
    }

    // 3. Mur (C4)
    if (!insideGrid(next)) {
        endGame(EndCause::Wall);
        return false;
    }

    Cell tail = gameSnakeCell(length - 1);
    bool eating = grid[next.col][next.row] == CellState::Apple;

    // 4. Sans pomme, la queue libère sa case AVANT le test du corps :
    //    la tête a le droit d'entrer dans la case que la queue quitte au même moment.
    if (!eating) {
        grid[tail.col][tail.row] = CellState::Empty;
    }

    // 5. Corps (C4)
    if (grid[next.col][next.row] == CellState::Snake) {
        if (!eating) {
            grid[tail.col][tail.row] = CellState::Snake;   // on remet la grille telle quelle
        }
        endGame(EndCause::Body);
        return false;
    }

    // 6. La tête avance. Si on mange, la queue reste : le serpent grandit d'une case.
    headIndex = (headIndex + 1) % SNAKE_MAX_LENGTH;
    body[headIndex] = next;
    grid[next.col][next.row] = CellState::Snake;

    lastStep.oldHead = head;
    lastStep.newHead = next;
    lastStep.oldTail = tail;
    lastStep.tailFreed = !eating;
    lastStep.ate = eating;
    lastStep.appleSpawned = false;

    if (eating) {
        length++;
        score++;
        hasApple = false;
        if (spawnApple()) {
            lastStep.appleSpawned = true;
            lastStep.apple = apple;
        } else {
            endGame(EndCause::GridFull);   // plus une seule case libre : gagné !
        }
    }
    return true;
}

// ---------- Machine à états (C5) ----------
void gameInit() {
    phase = Phase::Menu;
    menuChoice = Mode::Solo;
}

bool gameUpdate(uint32_t nowMs, Direction joystick, bool startPressed) {
    switch (phase) {
        case Phase::Menu:
            // Haut / bas pour choisir le mode, une seule fois par mouvement du stick
            if (joystick != lastMenuJoystick && DUO_AVAILABLE) {
                if (joystick == Direction::Up)   menuChoice = Mode::Solo;
                if (joystick == Direction::Down) menuChoice = Mode::Duo;
            }
            lastMenuJoystick = joystick;
            if (startPressed && menuChoice == Mode::Solo) {
                startGame(nowMs);
                phase = Phase::Playing;
            }
            return false;

        case Phase::Playing:
            if (joystick != Direction::None) {
                requestedDirection = joystick;   // le demi-tour est filtré au pas
            }
            // Le serpent avance à son propre rythme, la boucle continue toutes les 16 ms
            if (nowMs - lastStepMs >= SNAKE_STEP_MS) {
                lastStepMs = nowMs;
                return stepSnake();
            }
            return false;

        case Phase::GameOver:
            if (startPressed) {
                phase = Phase::Menu;
            }
            return false;
    }
    return false;
}

// ---------- Lecture de l'état ----------
Phase gamePhase()                 { return phase; }
Mode gameMenuChoice()             { return menuChoice; }
const StepResult& gameLastStep()  { return lastStep; }
EndCause gameEndCause()           { return endCause; }
int gameScore()                   { return score; }
int gameBestScore()               { return bestScore; }
bool gameNewRecord()              { return newRecord; }
int gameLength()                  { return length; }
bool gameHasApple()               { return hasApple; }
Cell gameApple()                  { return apple; }
Direction gameDirection()         { return direction; }

Cell gameSnakeCell(int i) {
    return body[(headIndex - i + SNAKE_MAX_LENGTH) % SNAKE_MAX_LENGTH];
}

const char* directionName(Direction d) {
    switch (d) {
        case Direction::Up:    return "HAUT";
        case Direction::Down:  return "BAS";
        case Direction::Left:  return "GAUCHE";
        case Direction::Right: return "DROITE";
        default:               return "-";
    }
}
