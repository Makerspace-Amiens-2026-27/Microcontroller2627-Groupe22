// input.cpp : joystick et boutons de la console (repris du TD2 et du Pong)
#include "input.h"
#include "config.h"

// ---------- Boutons avec anti-rebond ----------
constexpr int PRESSED_LEVEL         = LOW;   // les boutons relient la broche à GND
constexpr unsigned long DEBOUNCE_MS = 30;

struct Button {
    int pin;
    int stableLevel;
    int lastRead;
    unsigned long lastChangeMs;
};

static Button selectButton = {PIN_JOYSTICK_SELECT, !PRESSED_LEVEL, !PRESSED_LEVEL, 0};
static Button sw1Button    = {PIN_SW1,             !PRESSED_LEVEL, !PRESSED_LEVEL, 0};

static bool justPressed(Button& b) {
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

// ---------- Joystick ----------
static int centerX = 2048;
static int centerY = 2048;

static float normalizeJoystick(int raw, int center) {
    int offset = raw - center;
    if (abs(offset) < JOYSTICK_DEADZONE) {
        return 0.0f;
    }
    int range = (offset > 0) ? (4095 - center) : center;
    return constrain((float)offset / range, -1.0f, 1.0f);
}

void inputInit() {
    pinMode(PIN_JOYSTICK_SELECT, INPUT_PULLUP);
    pinMode(PIN_SW1, INPUT_PULLUP);
    pinMode(PIN_SW2, INPUT_PULLUP);
    analogReadResolution(12);

    long sumX = 0, sumY = 0;
    for (int i = 0; i < 16; i++) {
        sumX += analogRead(PIN_JOYSTICK_X);
        sumY += analogRead(PIN_JOYSTICK_Y);
        delay(2);   // seulement au démarrage
    }
    centerX = sumX / 16;
    centerY = sumY / 16;
    Serial.printf("Centre du joystick : X=%d  Y=%d\n", centerX, centerY);
}

Direction inputReadDirection() {
    float x = JOYSTICK_X_DIRECTION * normalizeJoystick(analogRead(PIN_JOYSTICK_X), centerX);
    float y = JOYSTICK_Y_DIRECTION * normalizeJoystick(analogRead(PIN_JOYSTICK_Y), centerY);

    // On garde l'axe le plus incliné : une diagonale devient la direction dominante
    if (fabsf(x) >= fabsf(y)) {
        if (x >  JOYSTICK_TURN_THRESHOLD) return Direction::Right;
        if (x < -JOYSTICK_TURN_THRESHOLD) return Direction::Left;
    } else {
        if (y >  JOYSTICK_TURN_THRESHOLD) return Direction::Down;   // y vers le bas de l'écran
        if (y < -JOYSTICK_TURN_THRESHOLD) return Direction::Up;
    }
    return Direction::None;
}

bool inputStartPressed() {
    bool stick = justPressed(selectButton);   // les deux sont lus à chaque appel
    bool sw1   = justPressed(sw1Button);      // pour que l'anti-rebond reste à jour
    return stick || sw1;
}
