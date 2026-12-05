// Blink : la LED orange de la XIAO clignote (active à LOW)
// Sert à vérifier qu'une carte se programme bien (TD1, puis test de la carte soudée)
#include <Arduino.h>

void setup() { pinMode(LED_BUILTIN, OUTPUT); }

void loop() {
    digitalWrite(LED_BUILTIN, LOW);  delay(500);
    digitalWrite(LED_BUILTIN, HIGH); delay(500);
}
