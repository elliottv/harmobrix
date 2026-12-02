#pragma once

#include "../types.h"

void SpawnEnemy(GameState *state, Vector2 position, Color color);
bool UpdateEnemies(GameState *state, float dt);
void DrawEnemies(GameState *state);