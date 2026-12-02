#include "gui/raygui.h"
#include "types.h"
#include "game/ball.h"
#include "scene_game_over.h"

void UpdateGameOverScene(GameState *state, float dt)
{
    if (state->input.startPressed)
        state->scene = SCENE_TITLE;
}

void DrawGameOverScene(GameState *state)
{
    const char *score = TextFormat("Score: %i", state->lastScore);

    if (GuiButton((Rectangle){GAME_WIDTH / 2 - 96, GAME_HEIGHT / 3 * 2, 192, 96}, "Continue"))
        state->scene = SCENE_TITLE;

    DrawText("Game over!", GAME_WIDTH / 2 - MeasureText("Game over!", 48) / 2, GAME_HEIGHT / 3, 48, WHITE);
    DrawText(score, GAME_WIDTH / 2 - MeasureText(score, 48) / 2, GAME_HEIGHT / 2, 48, WHITE);
}