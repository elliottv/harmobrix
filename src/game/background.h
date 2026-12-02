#pragma once

#include "../types.h"

void SpawnRipple(GameState *state, Vector2 center, float strength);
void InitBackground(GameState *state);
void UpdateBackground(GameState *state, float dt);