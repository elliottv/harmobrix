#pragma once

#include "../types.h"

void InitBall(GameState *state, int index);
bool UpdateBalls(GameState *state, float dt);
void DrawBalls(GameState *state);