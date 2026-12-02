#include "gui/raygui.h"
#include "types.h"
#include "game/ball.h"
#include "game/enemy.h"
#include "game/player.h"
#include "game/brick.h"
#include "audio/music.h"
#include "scene_title.h"
#include <stdlib.h>
#include <string.h>

void Start(GameState *state)
{
    state->scene = SCENE_LEVEL;
    state->clearMessageTime = 0.0f;
    state->losePauseTime = 0.0f;
    state->background.totalTime = 0.0f;

    memset(state->particles, 0, sizeof(state->particles));
    memset(state->powerups, 0, sizeof(state->powerups));
    memset(state->background.ripples, 0, sizeof(state->background.ripples));
    memset(state->enemies, 0, sizeof(state->enemies));

    LoadLevel(state);
    ResetPlayer(state);
    InitBall(state, 0);
    SetTrack(rand() % TRACK_COUNT);
}

void UpdateTitleScene(GameState *state, float dt)
{
    if (state->input.startPressed)
        Start(state);
}

void DrawTitleScene(GameState *state)
{
    float volume = GetMasterVolume() / 0.5f * 100.0f;

    if (GuiButton((Rectangle){GAME_WIDTH / 2 - 96, GAME_HEIGHT / 3 * 2, 192, 96}, "Play"))
        Start(state);

    if(GuiLabelButton((Rectangle){GAME_WIDTH - 512, GAME_HEIGHT - 96, 512, 32}, "github.com/elliottv/harmobrix"))
        OpenURL("https://github.com/elliottv/harmobrix");

    GuiSlider((Rectangle){GAME_WIDTH - 256, 64, 192, 32}, "Volume", TextFormat("%i%%", (int)volume), &volume, 0.0f, 100.0f);
    SetMasterVolume(volume / 100.0f * 0.5f);

    DrawText("Harmobrix", GAME_WIDTH / 2 - MeasureText("Harmobrix", 96) / 2, GAME_HEIGHT / 3, 96, WHITE);
    DrawText(TextFormat("High score: %i", state->hiscore), 64, 64, 48, WHITE);
    DrawText("v1.0.0", 64, GAME_HEIGHT - 96, 32, WHITE);
}