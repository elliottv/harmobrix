#pragma once

#include "../types.h"

void LoadLevel(GameState *state);
bool UpdateBricks(GameState *state, float dt);
void DrawBricks(GameState *state);
bool DamageBrick(GameState *state, Brick *brick, int amount);