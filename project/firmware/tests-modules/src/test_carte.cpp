// Test de la carte soudée : étapes 8.1 à 8.3 du tuto « Souder et tester la carte »
//   8.1 Blink    : la LED orange de la XIAO clignote (le téléversement marche)
//   8.2 Boutons  : SW1 (D5) et SW2 (D6), HIGH au repos / LOW appuyé, 1 appui = 1 message
//   8.3 Joystick : valeurs brutes (0..4095), bouton du stick, puis valeurs entre -1 et +1
// Moniteur série à 115200. Au démarrage : NE PAS toucher au joystick (calibration du centre).
// Écran pas nécessaire pour ce test.
#include "config.h"

// Les deux boutons de la carte (sur la breadboard, on n'avait que SW1)
constexpr int PIN_SW1 = PIN_BUTTON;   // D5
constexpr int PIN_SW2 = D6;

// Réglages
constexpr int PRESSED_LEVEL         = LOW;   // les boutons relient la broche à GND
constexpr unsigned long DEBOUNCE_MS = 30;
constexpr int JOYSTICK_DEADZONE     = 300;
constexpr uint32_t BLINK_MS         = 500;   // clignotement de la LED de la XIAO
constexpr uint32_t PRINT_MS         = 200;   // affichage 5 fois par seconde

// Boutons avec anti-rebond (étapes 1 et 2 du TD2)
struct Button {
    const char* name;
    int pin;
    int stableLevel;              // dernier niveau confirmé
    int lastRead;                 // dernière lecture brute
    unsigned long lastChangeMs;   // date du dernier mouvement du signal
    int count;                    // nombre d'appuis
};

Button sw1   = {"SW1 (D5)",   PIN_SW1,             !PRESSED_LEVEL, !PRESSED_LEVEL, 0, 0};
Button sw2   = {"SW2 (D6)",   PIN_SW2,             !PRESSED_LEVEL, !PRESSED_LEVEL, 0, 0};
Button stick = {"STICK (D2)", PIN_JOYSTICK_SELECT, !PRESSED_LEVEL, !PRESSED_LEVEL, 0, 0};

// Renvoie true une seule fois par appui, au moment où il est confirmé
bool justPressed(Button& b) {
    int level = digitalRead(b.pin);
    if (level != b.lastRead) {         // le signal bouge : rebond ou vrai changement
        b.lastRead = level;
        b.lastChangeMs = millis();
    }
    if (millis() - b.lastChangeMs > DEBOUNCE_MS && level != b.stableLevel) {
        b.stableLevel = level;         // stable depuis 30 ms : changement confirmé
        if (level == PRESSED_LEVEL) {
            b.count++;
            return true;
        }
    }
    return false;
}

// Joystick (étapes 3 et 4 du TD2), calibré sur les deux axes
int joystickCenterX = 2048, joystickCenterY = 2048;

void calibrateJoystick() {
    long sumX = 0, sumY = 0;
    for (int i = 0; i < 16; i++) {
        sumX += analogRead(PIN_JOYSTICK_X);
        sumY += analogRead(PIN_JOYSTICK_Y);
        delay(2);
    }
    joystickCenterX = sumX / 16;
    joystickCenterY = sumY / 16;
}

// Convertit une lecture brute (0..4095) en valeur entre -1.0 et +1.0
float normalizeJoystick(int raw, int center) {
    int offset = raw - center;
    if (abs(offset) < JOYSTICK_DEADZONE) {
        return 0.0f;
    }
    int range = (offset > 0) ? (4095 - center) : center;
    return constrain((float)offset / range, -1.0f, 1.0f);
}

void setup() {
    Serial.begin(115200);
    delay(1500);   // USB natif : laisser le temps au port d'apparaître

    pinMode(LED_BUILTIN, OUTPUT);
    pinMode(PIN_SW1, INPUT_PULLUP);              // tirage interne, pas de résistance externe
    pinMode(PIN_SW2, INPUT_PULLUP);
    pinMode(PIN_JOYSTICK_SELECT, INPUT_PULLUP);
    analogReadResolution(12);                    // lectures entre 0 et 4095

    calibrateJoystick();                         // stick relâché pendant le démarrage

    Serial.println();
    Serial.println("=== Test carte : etapes 8.1 a 8.3 ===");
    Serial.printf("Centre du joystick : X=%d  Y=%d\n", joystickCenterX, joystickCenterY);
    Serial.println("Appuie sur SW1, SW2, le stick, et bouge le joystick.");
}

void loop() {
    uint32_t nowMs = millis();

    // 8.1 : LED orange de la XIAO (active à LOW)
    static uint32_t lastBlinkMs = 0;
    static bool ledOn = false;
    if (nowMs - lastBlinkMs >= BLINK_MS) {
        lastBlinkMs = nowMs;
        ledOn = !ledOn;
        digitalWrite(LED_BUILTIN, ledOn ? LOW : HIGH);
    }

    // 8.2 et bouton du stick : un message par appui
    Button* buttons[] = {&sw1, &sw2, &stick};
    for (Button* b : buttons) {
        if (justPressed(*b)) {
            Serial.printf(">>> %s : appui n°%d\n", b->name, b->count);
        }
    }

    // 8.2 + 8.3 : état général, 5 fois par seconde
    static uint32_t lastPrintMs = 0;
    if (nowMs - lastPrintMs >= PRINT_MS) {
        lastPrintMs = nowMs;
        int rawX = analogRead(PIN_JOYSTICK_X);
        int rawY = analogRead(PIN_JOYSTICK_Y);
        Serial.printf("SW1=%s SW2=%s | brut X=%4d Y=%4d SEL=%d | norm X=%+.2f Y=%+.2f\n",
                      digitalRead(PIN_SW1) == HIGH ? "HIGH" : "LOW ",
                      digitalRead(PIN_SW2) == HIGH ? "HIGH" : "LOW ",
                      rawX, rawY, digitalRead(PIN_JOYSTICK_SELECT) == LOW,
                      normalizeJoystick(rawX, joystickCenterX),
                      normalizeJoystick(rawY, joystickCenterY));
    }
}
