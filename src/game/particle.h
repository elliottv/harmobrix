#pragma once

#include "../types.h"

void CreateParticles(GameState *state, Vector2 position, Color color, float duration, int count);
void UpdateParticles(GameState *state, float dt);
void DrawParticles(GameState *state);