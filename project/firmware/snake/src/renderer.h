// renderer.h : tout ce qui est dessiné sur l'écran
#pragma once

#include "game.h"

void rendererInit();
// À appeler à chaque image : écran complet quand la phase change,
// sinon seulement ce qui a changé (C6)
void rendererDraw(bool snakeMoved);
