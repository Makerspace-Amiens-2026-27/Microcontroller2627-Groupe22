// input.h : joystick et boutons de la console
#pragma once

#include "game.h"

void inputInit();                  // broches + calibration du joystick (ne pas y toucher)
Direction inputReadDirection();    // direction demandée, ou None si le stick est au centre
bool inputStartPressed();          // appui sur le stick ou SW1 (une seule fois par appui)
