// renderer.cpp : tout ce qui est dessiné sur l'écran
#include "renderer.h"
#include "config.h"
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

static Adafruit_ST7789 tft(&SPI, PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RESET);

static const uint16_t COLOR_BACKGROUND = ST77XX_BLACK;
static const uint16_t COLOR_TEXT       = ST77XX_WHITE;
static uint16_t colorHead;    // calculées dans rendererInit() avec color565()
static uint16_t colorBody;
static uint16_t colorApple;
static uint16_t colorGrey;
static uint16_t colorGridLine;   // quadrillage très discret

// Ce qui est actuellement affiché
static int drawnScore = -1;
static Mode drawnMenuChoice = Mode::Solo;

// ---------- Outils ----------
// Passage case -> pixels : le seul endroit où on parle en pixels
static void drawCell(Cell c, uint16_t color) {
    int x = GRID_X + c.col * CELL_SIZE;
    int y = GRID_Y + c.row * CELL_SIZE;
    // 1 pixel de marge : on voit chaque case du serpent séparément
    tft.fillRect(x + 1, y + 1, CELL_SIZE - 2, CELL_SIZE - 2, color);
}

static void drawApple(Cell c) {
    int cx = GRID_X + c.col * CELL_SIZE + CELL_SIZE / 2;
    int cy = GRID_Y + c.row * CELL_SIZE + CELL_SIZE / 2;
    tft.fillCircle(cx, cy, CELL_SIZE / 2 - 2, colorApple);
}

static void drawCenteredText(const char* text, int y, int size, uint16_t color) {
    int width = strlen(text) * 6 * size;   // police de base : 6 px par caractère
    tft.setTextSize(size);
    tft.setTextColor(color, COLOR_BACKGROUND);   // fond noir : écrase l'ancien texte
    tft.setCursor((SCREEN_WIDTH - width) / 2, y);
    tft.print(text);
}

// ---------- Menu ----------
static void drawMenuChoices() {
    bool solo = gameMenuChoice() == Mode::Solo;
    drawCenteredText(solo ? "> SOLO <" : "  SOLO  ", 140, 3, COLOR_TEXT);
    if (DUO_AVAILABLE) {
        drawCenteredText(solo ? "  DUO   " : "> DUO  <", 180, 3, COLOR_TEXT);
    } else {
        drawCenteredText("  DUO   ", 180, 3, colorGrey);
        drawCenteredText("(bientot)", 210, 1, colorGrey);
    }
    drawnMenuChoice = gameMenuChoice();
}

static void drawMenuScreen() {
    char text[24];
    tft.fillScreen(COLOR_BACKGROUND);
    drawCenteredText("SNAKE", 50, 5, colorBody);
    drawMenuChoices();
    snprintf(text, sizeof(text), "Record : %d", gameBestScore());
    drawCenteredText(text, 245, 2, COLOR_TEXT);
    drawCenteredText("Appuie sur le stick", 285, 1, colorGrey);
}

// ---------- Partie ----------
static void drawScoreBar() {
    char text[16];
    tft.setTextSize(2);
    tft.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);

    snprintf(text, sizeof(text), "Score %-3d", gameScore());
    tft.setCursor(4, 4);
    tft.print(text);

    // Le record affiché suit le score dès qu'il le dépasse
    int best = max(gameScore(), gameBestScore());
    snprintf(text, sizeof(text), "Max %-3d", best);
    tft.setCursor(SCREEN_WIDTH - 4 - 7 * 12, 4);   // 7 caractères de 12 px
    tft.print(text);

    drawnScore = gameScore();
}

static void drawPlayingScreen() {
    tft.fillScreen(COLOR_BACKGROUND);
    drawScoreBar();

    // Quadrillage léger, dessiné une seule fois par partie. Les lignes tombent sur le
    // bord gauche et le bord haut de chaque case, et drawCell() laisse 1 pixel de marge :
    // le serpent et les pommes ne les effacent donc jamais.
    for (int c = 1; c < GRID_COLS; c++) {
        tft.drawFastVLine(GRID_X + c * CELL_SIZE, GRID_Y, GRID_ROWS * CELL_SIZE, colorGridLine);
    }
    for (int r = 1; r < GRID_ROWS; r++) {
        tft.drawFastHLine(GRID_X, GRID_Y + r * CELL_SIZE, GRID_COLS * CELL_SIZE, colorGridLine);
    }

    // Limites de la grille : sous le bandeau et en bas (les murs)
    tft.drawFastHLine(0, GRID_Y - 1, SCREEN_WIDTH, COLOR_TEXT);
    tft.drawFastHLine(0, GRID_Y + GRID_ROWS * CELL_SIZE, SCREEN_WIDTH, COLOR_TEXT);

    for (int i = gameLength() - 1; i >= 1; i--) {
        drawCell(gameSnakeCell(i), colorBody);
    }
    drawCell(gameSnakeCell(0), colorHead);
    if (gameHasApple()) {
        drawApple(gameApple());
    }
}

// À chaque pas, 2 ou 3 cases seulement (C6)
static void drawStep(const StepResult& r) {
    if (r.tailFreed) {
        drawCell(r.oldTail, COLOR_BACKGROUND);   // la queue libère sa case
    }
    drawCell(r.oldHead, colorBody);              // l'ancienne tête devient du corps
    drawCell(r.newHead, colorHead);              // nouvelle tête (efface la pomme mangée)
    if (r.appleSpawned) {
        drawApple(r.apple);
    }
}

// ---------- Fin de partie ----------
static void drawGameOverScreen() {
    char text[24];
    tft.fillScreen(COLOR_BACKGROUND);
    if (gameEndCause() == EndCause::GridFull) {
        drawCenteredText("BRAVO !", 70, 4, colorBody);
        drawCenteredText("Grille pleine", 115, 2, COLOR_TEXT);
    } else {
        drawCenteredText("PERDU", 70, 4, colorApple);
        drawCenteredText(gameEndCause() == EndCause::Wall ? "Dans le mur" : "Tu t'es mordu",
                         115, 2, COLOR_TEXT);
    }
    snprintf(text, sizeof(text), "Score : %d", gameScore());
    drawCenteredText(text, 160, 3, COLOR_TEXT);
    snprintf(text, sizeof(text), "Record : %d", gameBestScore());
    drawCenteredText(text, 200, 2, COLOR_TEXT);
    if (gameNewRecord()) {
        drawCenteredText("Nouveau record !", 225, 2, colorHead);
    }
    drawCenteredText("Appuie pour revenir au menu", 285, 1, colorGrey);
}

// ---------- Point d'entrée ----------
void rendererInit() {
    SPI.begin(PIN_TFT_SCK, -1, PIN_TFT_MOSI, PIN_TFT_CS);   // pas de MISO
    tft.init(SCREEN_WIDTH, SCREEN_HEIGHT, SPI_MODE3);       // mode 3 car CS à GND
    tft.invertDisplay(false);
    tft.setRotation(2);                                     // portrait
    colorHead  = tft.color565(120, 255, 120);   // vert clair
    colorBody  = tft.color565(0, 170, 0);       // vert foncé
    colorApple = tft.color565(230, 30, 30);     // rouge
    colorGrey  = tft.color565(110, 110, 110);
    colorGridLine = tft.color565(35, 35, 35);   // à peine visible, juste pour se repérer
}

void rendererDraw(bool snakeMoved) {
    static bool firstDraw = true;
    static Phase drawnPhase = Phase::Menu;

    Phase phase = gamePhase();
    if (firstDraw || phase != drawnPhase) {   // changement de phase : écran complet
        firstDraw = false;
        drawnPhase = phase;
        switch (phase) {
            case Phase::Menu:     drawMenuScreen();     break;
            case Phase::Playing:  drawPlayingScreen();  break;
            case Phase::GameOver: drawGameOverScreen(); break;
        }
        return;
    }

    if (phase == Phase::Menu && gameMenuChoice() != drawnMenuChoice) {
        drawMenuChoices();
    } else if (phase == Phase::Playing) {
        if (snakeMoved) {
            drawStep(gameLastStep());
        }
        if (gameScore() != drawnScore) {
            drawScoreBar();
        }
    }
}
