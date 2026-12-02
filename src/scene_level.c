#include "types.h"
#include "gui/raygui.h"
#include "audio/music.h"
#include "game/ball.h"
#include "game/brick.h"
#include "game/player.h"
#include "game/powerup.h"
#include "game/particle.h"
#include "game/background.h"
#include "game/enemy.h"
#include "save.h"
#include "scene_level.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

static void UpdateClear(GameState *state, float dt)
{
    state->clearMessageTime += dt;

    if (state->clearMessageTime >= 3.0f)
    {
        state->score += LEVEL_SCORE * state->level;
        state->level++;
        state->background.totalTime = 0.0f;
        state->clearMessageTime = 0.0f;

        SaveGameData(state);
        LoadLevel(state);
        memset(state->powerups, 0, sizeof(state->powerups));
        memset(state->background.ripples, 0, sizeof(state->background.ripples));
        memset(state->enemies, 0, sizeof(state->enemies));
        ResetPlayer(state);

        for (int i = 0; i < MAX_BALLS; i++)
            state->balls[i].active = false;

        InitBall(state, 0);
        SetTrack(rand() % TRACK_COUNT);
    }
}

static void UpdateLose(GameState *state, float dt)
{
    if (state->losePauseTime == 0)
    {
        Vector2 playerCenter = (Vector2){state->player.rect.x + state->player.rect.width / 2, state->player.rect.y + state->player.rect.height / 2};

        CreateParticles(state, playerCenter, state->player.color, 2.0f, 64);
        SpawnRipple(state, playerCenter, 1.0f);

        state->lives--;
        memset(state->powerups, 0, sizeof(state->powerups));
        memset(state->balls, 0, sizeof(state->balls));
        memset(state->enemies, 0, sizeof(state->enemies));

        ResetPlayer(state);
        InitBall(state, 0);
        SaveGameData(state);
    }

    state->losePauseTime += dt;

    if (state->losePauseTime >= 2.0f)
    {
        state->losePauseTime = 0;

        if (state->lives <= 0)
        {
            state->lastScore = state->score;
            state->level = 1;
            state->lives = BASE_LIVES;
            state->score = 0;
            state->scene = SCENE_GAME_OVER;

            SaveGameData(state);
        }

        SetTrack(rand() % TRACK_COUNT);
    }
}

void UpdateLevelScene(GameState *state, float dt)
{
    if (state->score > state->hiscore)
        state->hiscore = state->score;

    UpdateBackground(state, dt);
    UpdateParticles(state, dt);

    if (UpdateBricks(state, dt))
    {
        UpdateClear(state, dt);
        return;
    }

    if (state->input.startPressed)
        state->paused = !state->paused;

    if (state->paused)
        return;

    if (state->losePauseTime > 0 || !UpdateBalls(state, dt) || UpdateEnemies(state, dt))
    {
        UpdateLose(state, dt);
        return;
    }

    PlayTrack();
    UpdatePlayer(state, dt);
    UpdatePowerups(state, dt);
}

void DrawLevelScene(GameState *state)
{
    bool cleared = state->clearMessageTime > 0.0f;
    bool lostLife = state->losePauseTime > 0.0f;

    if (GuiButton((Rectangle){GAME_WIDTH - 144, 12, 128, 40}, "Pause"))
        state->paused = !state->paused;

    BeginShaderMode(state->background.shader);
    DrawRectangle(state->gameField.x, state->gameField.y, state->gameField.width, state->gameField.height, WHITE);
    EndShaderMode();

    DrawBricks(state);

    if (!lostLife && !cleared)
    {
        DrawBalls(state);
        DrawEnemies(state);
        DrawPlayer(state);
        DrawPowerups(state);
    }

    DrawParticles(state);

    DrawRectangleLinesEx(state->gameField, 2, WHITE);
    DrawText(TextFormat("Level: %i", state->level), 16, 16, 32, WHITE);
    DrawText(TextFormat("Score: %i", state->score), 512, 16, 32, WHITE);
    DrawText(TextFormat("Lives: %i", state->lives), 1024, 16, 32, WHITE);

    if (cleared)
        DrawText(TextFormat("LEVEL %i CLEAR!", state->level), GAME_WIDTH / 2 - 240, GAME_HEIGHT / 3 * 2, 64, WHITE);

    if (state->paused)
        DrawText("PAUSE", GAME_WIDTH / 2 - 120, GAME_HEIGHT / 3 * 2, 64, WHITE);
}