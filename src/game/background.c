#include "raylib.h"
#include "background.h"
#include "../types.h"
#include "../content/background.fs.h"

void SpawnRipple(GameState *state, Vector2 center, float strength)
{
    state->background.ripples[state->background.rippleIndex] = (Vector4){center.x - state->gameField.x, center.y - state->gameField.y, state->background.totalTime, strength};
    state->background.rippleIndex = (state->background.rippleIndex + 1) % MAX_RIPPLES;
}

void InitBackground(GameState *state)
{
    state->background.shader = LoadShaderFromMemory(0, background_shader);
    state->background.timeLocation = GetShaderLocation(state->background.shader, "uTime");
    state->background.ripplesLocation = GetShaderLocation(state->background.shader, "uRipples[0]");
    state->background.playerLocation = GetShaderLocation(state->background.shader, "uPlayer");
    state->background.ballsLocation = GetShaderLocation(state->background.shader, "uBalls[0]");
    state->background.totalTime = 0.0f;

    int resolutionLocation = GetShaderLocation(state->background.shader, "uResolution");
    Vector2 resolution = {state->gameField.width, state->gameField.height};

    SetShaderValue(state->background.shader, resolutionLocation, &resolution, SHADER_UNIFORM_VEC2);
}

void UpdateBackground(GameState *state, float dt)
{
    Vector3 balls[MAX_BALLS];

    for (int i = 0; i < MAX_BALLS; i++)
        balls[i] = (Vector3){state->balls[i].center.x - state->gameField.x, state->balls[i].center.y - state->gameField.y, state->balls[i].active ? 0.33f : 0.0f};

    Vector3 player = (Vector3){state->player.rect.x + state->player.rect.width / 2 - state->gameField.x, state->player.rect.y + state->player.rect.height / 2 - state->gameField.y, 0.5f};

    state->background.totalTime += dt;

    SetShaderValue(state->background.shader, state->background.timeLocation, &state->background.totalTime, SHADER_UNIFORM_FLOAT);
    SetShaderValueV(state->background.shader, state->background.ripplesLocation, state->background.ripples, SHADER_UNIFORM_VEC4, MAX_RIPPLES);
    SetShaderValue(state->background.shader, state->background.playerLocation, &player, SHADER_UNIFORM_VEC3);
    SetShaderValueV(state->background.shader, state->background.ballsLocation, balls, SHADER_UNIFORM_VEC3, MAX_BALLS);
}