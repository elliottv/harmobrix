#include "raylib.h"
#include "types.h"
#include "palette.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define RAYGUI_IMPLEMENTATION
#include "gui/raygui.h"
#include "gui/style_dark.h"

#define MAX_LEVELS 100

typedef struct
{
    int8_t hp;
    int8_t colorIndex;
} BrickData;

typedef struct
{
    int levelCount;
    BrickData bricks[MAX_LEVELS][BRICK_COLS][BRICK_ROWS];
} LevelsData;

static const Rectangle gameField = (Rectangle){.x = 8, .y = 32, .width = GAME_WIDTH - 16, .height = GAME_HEIGHT - 40};
static const char *paletteText = "YELLOW;GOLD;ORANGE;PINK;RED;MAROON;GREEN;LIME;DARKGREEN;SKYBLUE;BLUE;DARKBLUE;PURPLE;VIOLET;DARKPURPLE;BEIGE;BROWN;DARKBROWN";

void SaveLevels(LevelsData *data)
{
    SaveFileData("files/levels.dat", data, sizeof(int) + sizeof(BrickData) * data->levelCount * BRICK_COLS * BRICK_ROWS);
}

static void LoadLevels(LevelsData *out)
{
    int count = 0;
    int dataSize = 0;
    int levelSize = BRICK_COLS * BRICK_ROWS * (int)sizeof(BrickData);
    unsigned char *fileData = LoadFileData("files/levels.dat", &dataSize);

    memset(out, 0, sizeof(*out));

    if (fileData == NULL || dataSize < (int)sizeof(int))
    {
        UnloadFileData(fileData);
        out->levelCount = 1;
        return;
    }

    memcpy(&count, fileData, sizeof(int));

    if (count > MAX_LEVELS)
        count = MAX_LEVELS;

    if (count > (dataSize - sizeof(int)) / levelSize)
        count = (dataSize - sizeof(int)) / levelSize;

    if (count < 1)
        count = 1;

    out->levelCount = count;
    memcpy(&out->bricks[0][0][0], fileData + sizeof(int), (size_t)count * levelSize);

    UnloadFileData(fileData);
}

int main(void)
{
    LevelsData levels;
    int currentLevel = 1;
    int currentColor = 0;

    srand(time(NULL));
    LoadLevels(&levels);
    InitWindow(GAME_WIDTH, GAME_HEIGHT, "Level editor");
    GuiLoadStyleDark();
    GuiSetStyle(COMBOBOX, COMBO_BUTTON_WIDTH, 64);

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();
        int clickX = (int)(mouse.x - gameField.x - WALL_OFFSET_X) / BRICK_WIDTH;
        int clickY = (int)(mouse.y - gameField.y - WALL_OFFSET_Y) / BRICK_HEIGHT;
        bool clickOk = mouse.y > gameField.y && clickX >= 0 && clickX < BRICK_COLS && clickY >= 0 && clickY < BRICK_ROWS;

        BeginDrawing();
        ClearBackground(BLACK);

        if (GuiValueBox((Rectangle){80, 8, 64, 16}, "Level count", &levels.levelCount, 1, MAX_LEVELS, true))
            SaveLevels(&levels);

        GuiSpinner((Rectangle){256, 8, 128, 16}, "Current level", &currentLevel, 1, levels.levelCount, true);
        GuiComboBox((Rectangle){600, 8, 192, 16}, paletteText, &currentColor);

        if (currentLevel > levels.levelCount)
            currentLevel = levels.levelCount;
        if (currentLevel <= 0)
            currentLevel = 1;

        for (int x = 0; x < BRICK_COLS; x++)
            for (int y = 0; y < BRICK_ROWS; y++)
            {
                if (levels.bricks[currentLevel - 1][x][y].hp == 0)
                    continue;

                Color color = levels.bricks[currentLevel - 1][x][y].colorIndex >= 0 ? PALETTE[levels.bricks[currentLevel - 1][x][y].colorIndex] : WHITE;
                Rectangle rect = {x * BRICK_WIDTH + gameField.x + WALL_OFFSET_X, y * BRICK_HEIGHT + gameField.y + WALL_OFFSET_Y, BRICK_WIDTH, BRICK_HEIGHT};

                DrawRectangle(rect.x, rect.y, rect.width, rect.height, color);

                for (int i = 1; i < levels.bricks[currentLevel - 1][x][y].hp; i++)
                {
                    float lineY = rect.y + rect.height * (float)i / levels.bricks[currentLevel - 1][x][y].hp + 1;

                    DrawLine(rect.x + 1, lineY - 1, rect.x + rect.width - 1, lineY - 1, (Color){0, 0, 0, 64});
                    DrawLine(rect.x + 1, lineY, rect.x + rect.width - 1, lineY, (Color){0, 0, 0, 128});
                    DrawLine(rect.x + 1, lineY + 1, rect.x + rect.width - 1, lineY + 1, (Color){0, 0, 0, 64});
                }
            }

        if (clickOk && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            levels.bricks[currentLevel - 1][clickX][clickY].hp++;
            levels.bricks[currentLevel - 1][clickX][clickY].colorIndex = currentColor;

            if (levels.bricks[currentLevel - 1][clickX][clickY].hp > 4)
                levels.bricks[currentLevel - 1][clickX][clickY].hp = 4;

            SaveLevels(&levels);
        }

        if (clickOk && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
        {
            levels.bricks[currentLevel - 1][clickX][clickY].hp--;

            if (levels.bricks[currentLevel - 1][clickX][clickY].hp < 0)
                levels.bricks[currentLevel - 1][clickX][clickY].colorIndex = -1;

            if (levels.bricks[currentLevel - 1][clickX][clickY].hp < -1)
                levels.bricks[currentLevel - 1][clickX][clickY].hp = -1;

            SaveLevels(&levels);
        }

        DrawRectangleLinesEx(gameField, 1, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}