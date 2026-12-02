#pragma once

#include "../types.h"
#include "ball.h"
#include <math.h>

void SpawnPowerup(GameState *state, Vector2 position);
void UpdatePowerups(GameState *state, float dt);
void DrawPowerups(GameState *state);