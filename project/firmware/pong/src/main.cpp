// main.cpp : Pong 1 joueur sur la carte soudée (tuto « Collisions, machine à états et Pong »)
//   Étape 1 : données du jeu regroupées (Paddle, Ball, Game)
//   Étape 2 : raquette pilotée par le joystick
//   Étape 3 : balle, murs et raquette (collisions)
//   Étape 4 : service, vies et score
//   Étape 5 : machine à états Title -> Playing -> GameOver -> Title
//   Étape 6 : affichage sans scintillement
// Commandes : joystick gauche/droite = raquette, appui sur le stick (ou SW1) = démarrer / rejouer.
// Au démarrage : NE PAS toucher au joystick (calibration du centre).
// Moniteur série à 115200 : affiche les changements d'état.
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "config.h"

// Sur notre carte, le joystick est monté à l'envers par rapport à l'écran :
// sans le -1, la raquette partait à gauche quand on poussait à droite
// (mettre 1.0f sur une carte où le sens est déjà bon)
constexpr float JOYSTICK_X_DIRECTION = -1.0f;

// =====================================================================
// Entrées : boutons avec anti-rebond et joystick (repris du TD2)
// =====================================================================
constexpr int PRESSED_LEVEL         = LOW;   // les boutons relient la broche à GND
constexpr unsigned long DEBOUNCE_MS = 30;
constexpr int JOYSTICK_DEADZONE     = 300;

struct Button {
    int pin;
    int stableLevel;              // dernier niveau confirmé
    int lastRead;                 // dernière lecture brute
    unsigned long lastChangeMs;   // date du dernier mouvement du signal
};

Button selectButton = {PIN_JOYSTICK_SELECT, !PRESSED_LEVEL, !PRESSED_LEVEL, 0};
Button sw1Button    = {PIN_BUTTON,          !PRESSED_LEVEL, !PRESSED_LEVEL, 0};   // SW1 (D5)

// Renvoie true une seule fois par appui (pas tant que le bouton reste enfoncé)
bool justPressed(Button& b) {
    int level = digitalRead(b.pin);
    if (level != b.lastRead) {
        b.lastRead = level;
        b.lastChangeMs = millis();
    }
    if (millis() - b.lastChangeMs > DEBOUNCE_MS && level != b.stableLevel) {
        b.stableLevel = level;
        return level == PRESSED_LEVEL;
    }
    return false;
}

int joystickCenterX = 2048;

void calibrateJoystick() {
    long sum = 0;
    for (int i = 0; i < 16; i++) {
        sum += analogRead(PIN_JOYSTICK_X);
        delay(2);   // seulement dans setup()
    }
    joystickCenterX = sum / 16;
}

// Lecture brute (0..4095) -> valeur entre -1.0 et +1.0, 0 dans la zone morte
float normalizeJoystick(int raw, int center) {
    int offset = raw - center;
    if (abs(offset) < JOYSTICK_DEADZONE) {
        return 0.0f;
    }
    int range = (offset > 0) ? (4095 - center) : center;
    return constrain((float)offset / range, -1.0f, 1.0f);
}

// =====================================================================
// Étape 1 : les données du jeu
// Les positions (x, y) sont le coin en haut à gauche de chaque rectangle.
// =====================================================================
enum class GameState { Title, Playing, GameOver };

struct Paddle {
    float x;
    float y;
};

struct Ball {
    float x;
    float y;
    float vx;   // vitesse en pixels par image
    float vy;
};

struct Game {
    GameState state;
    Paddle paddle;
    Ball ball;
    int score;
    int lives;
    uint32_t serveTimeMs;   // moment où la balle a été posée au centre
};

Game game;

// =====================================================================
// Étape 2 : la raquette
// =====================================================================
static void movePaddle(Game& g, float joystickX) {
    g.paddle.x += joystickX * PADDLE_MAX_SPEED;   // vitesse proportionnelle à l'inclinaison
    g.paddle.x = constrain(g.paddle.x, 0.0f, (float)(SCREEN_WIDTH - PADDLE_WIDTH));
}

// =====================================================================
// Étape 3 : la balle, les murs et la raquette
// =====================================================================
static bool rectsOverlap(int x1, int y1, int w1, int h1,
                         int x2, int y2, int w2, int h2) {
    return x1 < x2 + w2 && x2 < x1 + w1 &&
           y1 < y2 + h2 && y2 < y1 + h1;
}

static bool ballTouchesPaddle(const Ball& b, const Paddle& p) {
    return rectsOverlap((int)b.x, (int)b.y, BALL_SIZE, BALL_SIZE,
                        (int)p.x, (int)p.y, PADDLE_WIDTH, PADDLE_HEIGHT);
}

// Renvoie false quand la balle sort par le bas (balle perdue)
static bool moveBall(Game& g) {
    Ball& b = g.ball;
    b.x += b.vx;
    b.y += b.vy;

    // Murs gauche et droit : on replace la balle contre le mur et on force
    // le sens de la vitesse, comme ça elle ne peut pas rester collée
    if (b.x < 0) {
        b.x = 0;
        b.vx = fabsf(b.vx);
    } else if (b.x > SCREEN_WIDTH - BALL_SIZE) {
        b.x = SCREEN_WIDTH - BALL_SIZE;
        b.vx = -fabsf(b.vx);
    }

    // Mur du haut = bas du bandeau de score
    if (b.y < SCORE_BAR_HEIGHT) {
        b.y = SCORE_BAR_HEIGHT;
        b.vy = fabsf(b.vy);
    }

    // Raquette : seulement si la balle descend (sinon elle rebondit en boucle dedans)
    if (b.vy > 0 && ballTouchesPaddle(b, g.paddle)) {
        b.y = g.paddle.y - BALL_SIZE;   // posée juste au-dessus de la raquette
        b.vy = -fabsf(b.vy);
        g.score++;                      // étape 4 : un point par renvoi
    }

    return b.y < SCREEN_HEIGHT;
}

// =====================================================================
// Étape 4 : le service, les vies et le score
// =====================================================================
static bool ballWaiting(const Ball& b) {
    return b.vx == 0.0f && b.vy == 0.0f;
}

// Pose la balle au centre, immobile ; elle partira après SERVE_DELAY_MS
static void serveBall(Game& g, uint32_t nowMs) {
    g.ball.x = (SCREEN_WIDTH - BALL_SIZE) / 2.0f;
    g.ball.y = (SCORE_BAR_HEIGHT + SCREEN_HEIGHT) / 2.0f - BALL_SIZE;
    g.ball.vx = 0.0f;
    g.ball.vy = 0.0f;
    g.serveTimeMs = nowMs;   // on mémorise l'heure, pas de delay()
}

// Lance la balle vers le bas, vers la gauche ou la droite au hasard
static void launchBall(Game& g) {
    g.ball.vx = (random(2) == 0 ? -1.0f : 1.0f) * BALL_SPEED * 0.7f;
    g.ball.vy = BALL_SPEED;
}

static void startGame(Game& g, uint32_t nowMs) {
    g.score = 0;
    g.lives = START_LIVES;
    g.paddle.x = (SCREEN_WIDTH - PADDLE_WIDTH) / 2.0f;
    serveBall(g, nowMs);
}

// =====================================================================
// Étape 5 : la machine à états
// =====================================================================
static void gameUpdate(Game& g, float joystickX, bool startPressed, uint32_t nowMs) {
    switch (g.state) {
        case GameState::Title:
            if (startPressed) {
                startGame(g, nowMs);
                g.state = GameState::Playing;
                Serial.println("Title -> Playing");
            }
            break;

        case GameState::Playing:
            movePaddle(g, joystickX);   // la raquette bouge aussi pendant le service

            if (ballWaiting(g.ball)) {
                if (nowMs - g.serveTimeMs >= SERVE_DELAY_MS) {
                    launchBall(g);
                }
            } else if (!moveBall(g)) {  // balle perdue
                g.lives--;
                Serial.printf("Balle perdue, vies = %d\n", g.lives);
                if (g.lives <= 0) {
                    g.state = GameState::GameOver;
                    Serial.printf("Playing -> GameOver (score %d)\n", g.score);
                } else {
                    serveBall(g, nowMs);
                }
            }
            break;

        case GameState::GameOver:
            if (startPressed) {
                g.state = GameState::Title;
                Serial.println("GameOver -> Title");
            }
            break;
    }
}

// =====================================================================
// Étape 6 : afficher sans scintiller
// Écran complet dessiné une seule fois par changement de phase ;
// pendant le jeu, on ne redessine que ce qui a bougé.
// =====================================================================
Adafruit_ST7789 tft(&SPI, PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RESET);

// Ce qui est actuellement affiché à l'écran
int drawnPaddleX = 0, drawnBallX = 0, drawnBallY = 0;
int drawnScore = -1, drawnLives = -1;

static void drawCenteredText(const char* text, int y, int size) {
    int width = strlen(text) * 6 * size;   // police de base : 6 px par caractère
    tft.setTextSize(size);
    tft.setCursor((SCREEN_WIDTH - width) / 2, y);
    tft.print(text);
}

static void drawScoreBar(const Game& g) {
    char text[16];
    // Texte avec fond noir : il écrase l'ancien sans effacer la zone
    tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
    tft.setTextSize(2);

    snprintf(text, sizeof(text), "Score %-3d", g.score);
    tft.setCursor(4, 4);
    tft.print(text);

    snprintf(text, sizeof(text), "Vies %d", g.lives);
    tft.setCursor(SCREEN_WIDTH - 4 - 6 * 12, 4);   // 6 caractères de 12 px
    tft.print(text);

    drawnScore = g.score;
    drawnLives = g.lives;
}

static void drawTitleScreen() {
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextColor(ST77XX_WHITE);
    drawCenteredText("PONG", 90, 6);
    drawCenteredText("Appuie sur le stick", 190, 2);
    drawCenteredText("pour jouer", 215, 2);
}

static void drawGameOverScreen(const Game& g) {
    char text[20];
    tft.fillScreen(ST77XX_BLACK);
    tft.setTextColor(ST77XX_WHITE);
    drawCenteredText("GAME OVER", 100, 3);
    snprintf(text, sizeof(text), "Score : %d", g.score);
    drawCenteredText(text, 160, 2);
    drawCenteredText("Appuie pour revenir", 220, 2);
    drawCenteredText("au titre", 245, 2);
}

static void drawPlayingScreen(const Game& g) {
    tft.fillScreen(ST77XX_BLACK);
    drawScoreBar(g);
    tft.drawFastHLine(0, SCORE_BAR_HEIGHT - 1, SCREEN_WIDTH, ST77XX_WHITE);   // limite du haut

    drawnPaddleX = (int)g.paddle.x;
    drawnBallX   = (int)g.ball.x;
    drawnBallY   = (int)g.ball.y;
    tft.fillRect(drawnPaddleX, (int)g.paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT, ST77XX_WHITE);
    tft.fillRect(drawnBallX, drawnBallY, BALL_SIZE, BALL_SIZE, ST77XX_WHITE);
}

static void updatePlayingScreen(const Game& g) {
    int paddleX = (int)g.paddle.x;
    int paddleY = (int)g.paddle.y;
    int ballX   = (int)g.ball.x;
    int ballY   = (int)g.ball.y;

    bool paddleMoved = paddleX != drawnPaddleX;
    bool ballMoved   = ballX != drawnBallX || ballY != drawnBallY;

    // 1. On efface les anciennes positions
    if (ballMoved) {
        tft.fillRect(drawnBallX, drawnBallY, BALL_SIZE, BALL_SIZE, ST77XX_BLACK);
    }
    if (paddleMoved) {
        tft.fillRect(drawnPaddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, ST77XX_BLACK);
    }

    // Si l'ancienne balle chevauchait la raquette, son effacement a abîmé la raquette
    bool paddleDamaged = ballMoved && rectsOverlap(drawnBallX, drawnBallY, BALL_SIZE, BALL_SIZE,
                                                   paddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT);

    // 2. On dessine les nouvelles
    if (paddleMoved || paddleDamaged) {
        tft.fillRect(paddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, ST77XX_WHITE);
        drawnPaddleX = paddleX;
    }
    if (ballMoved && ballY < SCREEN_HEIGHT) {   // rien à dessiner si elle est sortie
        tft.fillRect(ballX, ballY, BALL_SIZE, BALL_SIZE, ST77XX_WHITE);
    }
    drawnBallX = ballX;
    drawnBallY = ballY;

    // 3. Le bandeau seulement si une valeur a changé
    if (g.score != drawnScore || g.lives != drawnLives) {
        drawScoreBar(g);
    }
}

static void rendererDraw(const Game& g) {
    static bool firstDraw = true;
    static GameState drawnState = GameState::Title;

    if (firstDraw || g.state != drawnState) {   // changement de phase : écran complet
        firstDraw = false;
        drawnState = g.state;
        switch (g.state) {
            case GameState::Title:    drawTitleScreen();      break;
            case GameState::Playing:  drawPlayingScreen(g);   break;
            case GameState::GameOver: drawGameOverScreen(g);  break;
        }
    } else if (g.state == GameState::Playing) {
        updatePlayingScreen(g);
    }
}

// =====================================================================
// setup() et loop()
// =====================================================================
void setup() {
    Serial.begin(115200);
    delay(1500);   // USB natif : laisser le temps au port d'apparaître

    pinMode(PIN_JOYSTICK_SELECT, INPUT_PULLUP);
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    analogReadResolution(12);
    calibrateJoystick();   // stick relâché pendant le démarrage

    SPI.begin(PIN_TFT_SCK, -1, PIN_TFT_MOSI, PIN_TFT_CS);   // pas de MISO
    tft.init(SCREEN_WIDTH, SCREEN_HEIGHT, SPI_MODE3);       // mode 3 car CS à GND
    tft.invertDisplay(false);
    tft.setRotation(2);                                     // portrait

    game.state = GameState::Title;
    game.paddle.y = SCREEN_HEIGHT - PADDLE_MARGIN - PADDLE_HEIGHT;   // hauteur fixe
    startGame(game, millis());

    Serial.println();
    Serial.println("=== Pong ===");
    Serial.printf("Centre du joystick : X=%d\n", joystickCenterX);
}

void loop() {
    static uint32_t lastFrameMs = 0;
    uint32_t nowMs = millis();
    if (nowMs - lastFrameMs < FRAME_TIME_MS) {
        return;   // pas encore l'heure de la prochaine image
    }
    lastFrameMs = nowMs;

    // 1. Lire les entrées (les deux boutons sont lus à chaque image pour l'anti-rebond)
    bool stickPressed = justPressed(selectButton);
    bool sw1Pressed   = justPressed(sw1Button);
    bool startPressed = stickPressed || sw1Pressed;
    float joystickX = JOYSTICK_X_DIRECTION *
                      normalizeJoystick(analogRead(PIN_JOYSTICK_X), joystickCenterX);

    // 2. Calculer le nouvel état du jeu
    gameUpdate(game, joystickX, startPressed, nowMs);

    // 3. Dessiner
    rendererDraw(game);
}
