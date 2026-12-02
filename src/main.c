#include "raylib.h"
#include "rlgl.h"
#include "audio/synth.h"
#include "game/background.h"
#include "types.h"
#include "scene_title.h"
#include "scene_level.h"
#include "scene_game_over.h"
#include "save.h"
#include "content/gamecontrollerdb.txt.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define RAYGUI_IMPLEMENTATION
#include "gui/raygui.h"
#include "gui/style_dark.h"

void PollInput(GameState *state, Rectangle destRect, float scale)
{
    bool hasTouch = GetTouchPointCount() > 0 || IsMouseButtonDown(0);
    Vector2 touchPosition = {0};
    float screenWidth = GetScreenWidth();

    if (GetTouchPointCount() > 0)
        touchPosition = GetTouchPosition(0); 
    else if (IsMouseButtonDown(0))
        touchPosition = (Vector2){GetMousePosition().x * scale + destRect.x, GetMousePosition().y * scale + destRect.y};

        
    state->input.actionPressed = IsKeyPressed(KEY_SPACE) || IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN) || (hasTouch && touchPosition.x > screenWidth / 4 && touchPosition.x < screenWidth / 4 * 3);
    state->input.startPressed = IsKeyPressed(KEY_ENTER) || IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT);
    state->input.leftDown = IsKeyDown(KEY_LEFT) || IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT) || hasTouch && touchPosition.y >= state->gameField.y && touchPosition.x <= screenWidth / 4;
    state->input.rightDown = IsKeyDown(KEY_RIGHT) || IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT) || hasTouch && touchPosition.y >= state->gameField.y && touchPosition.x >= screenWidth / 4 * 3;
}

void ReleaseInput(GameState *state)
{
    state->input.actionPressed = false;
    state->input.startPressed = false;
}

int main(void)
{
    srand(time(NULL));

    RenderTexture2D renderTarget;
    GameState gameState = {0};
    double lastUpdate = 0.0;
    double acc = 0.0;
    double step = 0.005f;

    gameState.gameField = (Rectangle){.x = FIELD_OFFSET, .y = FIELD_OFFSET_TOP, .width = GAME_WIDTH - FIELD_OFFSET * 2, .height = GAME_HEIGHT - FIELD_OFFSET_TOP - FIELD_OFFSET};

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
#ifdef PLATFORM_ANDROID
    InitWindow(GetScreenWidth(), GetScreenHeight(), "Harmobrix");
#else
    InitWindow(800, 600, "Harmobrix");
#endif
    SetTargetFPS(fmin(200, fmax(60, GetMonitorRefreshRate(GetCurrentMonitor()))));
    GuiLoadStyleDark();
    GuiSetStyle(DEFAULT, TEXT_SIZE, 40);

    SetAudioStreamBufferSizeDefault(256);
    InitSynth();
    SetMasterVolume(0.2f);

    SetGamepadMappings(gamecontrollerdb);
    LoadGameData(&gameState);
    InitBackground(&gameState);

    renderTarget = LoadRenderTexture(GAME_WIDTH, GAME_HEIGHT);
    SetTextureFilter(renderTarget.texture, TEXTURE_FILTER_BILINEAR);
    lastUpdate = GetTime();

    while (!WindowShouldClose())
    {
        float now = GetTime();
        float dt = now - lastUpdate;
        float scale = fminf((float)GetScreenWidth() / GAME_WIDTH, (float)GetScreenHeight() / GAME_HEIGHT);
        Rectangle destRect = {
            (GetScreenWidth() - (GAME_WIDTH * scale)) * 0.5f,
            (GetScreenHeight() - (GAME_HEIGHT * scale)) * 0.5f,
            GAME_WIDTH * scale, GAME_HEIGHT * scale};

        if (dt > 0.25f)
            dt = 0.25f;

        acc += dt;
        lastUpdate = now;

        SetMouseScale(1.0f / scale, 1.0f / scale);
        SetMouseOffset((int)-destRect.x, (int)-destRect.y);
        PollInput(&gameState, destRect, scale);

        while (acc >= step)
        {
            acc -= step;

            switch (gameState.scene)
            {
            case SCENE_TITLE:
                UpdateTitleScene(&gameState, step);
                break;
            case SCENE_LEVEL:
                UpdateLevelScene(&gameState, step);
                break;
            case SCENE_GAME_OVER:
                UpdateGameOverScene(&gameState, step);
                break;
            }

            ReleaseInput(&gameState);
        }

        BeginTextureMode(renderTarget);
        ClearBackground(BLACK);
        rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA,
                                  RL_ONE, RL_ONE_MINUS_SRC_ALPHA,
                                  RL_FUNC_ADD, RL_FUNC_ADD);
        BeginBlendMode(BLEND_CUSTOM_SEPARATE);

        switch (gameState.scene)
        {
        case SCENE_TITLE:
            DrawTitleScene(&gameState);
            break;
        case SCENE_LEVEL:
            DrawLevelScene(&gameState);
            break;
        case SCENE_GAME_OVER:
            DrawGameOverScene(&gameState);
            break;
        }

        EndBlendMode();
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        rlSetBlendFactors(RL_ONE, RL_ZERO, RL_FUNC_ADD);
        BeginBlendMode(BLEND_CUSTOM);
        DrawTexturePro(renderTarget.texture,
                       (Rectangle){0.0f, 0.0f, (float)GAME_WIDTH, (float)-GAME_HEIGHT},
                       destRect, (Vector2){0, 0}, 0.0f, WHITE);
        EndBlendMode();
        EndDrawing();
    }

    SaveGameData(&gameState);
    UnloadRenderTexture(renderTarget);
    CloseSynth();
    CloseWindow();

    return 0;
}