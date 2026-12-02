#include "../types.h"
#include "../palette.h"
#include "../content/levels.dat.h"
#include "brick.h"
#include "powerup.h"
#include "enemy.h"
#include "rlgl.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

void LoadLevel(GameState *state)
{
    int levelCount, levelToLoad;

    memcpy(&levelCount, levels, sizeof(int));
    levelToLoad = (state->level - 1) % levelCount;

    for (int x = 0; x < BRICK_COLS; x++)
        for (int y = 0; y < BRICK_ROWS; y++)
        {
            int i = sizeof(int) + 2 * BRICK_COLS * BRICK_ROWS * levelToLoad + (x * BRICK_ROWS + y) * 2;
            int8_t hp = (int8_t)levels[i];
            int8_t colorIndex = (int8_t)levels[i + 1];

            state->bricks[x][y].hp = (int)hp;
            state->bricks[x][y].color = colorIndex >= 0 ? PALETTE[colorIndex] : WHITE;
            state->bricks[x][y].rect = (Rectangle){x * BRICK_WIDTH + state->gameField.x + WALL_OFFSET_X, y * BRICK_HEIGHT + state->gameField.y + WALL_OFFSET_Y, BRICK_WIDTH, BRICK_HEIGHT};
        }
}

bool DamageBrick(GameState *state, Brick *brick, int amount)
{
    if (brick->hp <= 0)
        return false;

    if (amount > brick->hp)
        amount = brick->hp;

    brick->hp -= amount;
    state->score += amount * BRICK_SCORE;

    if (brick->hp == 0)
    {
        if (rand() % POWERUP_RATE == 0)
            SpawnPowerup(state, (Vector2){brick->rect.x + BRICK_WIDTH / 2, brick->rect.y + BRICK_HEIGHT / 2});

        if (rand() % ENEMY_RATE == 0)
            SpawnEnemy(state, (Vector2){brick->rect.x + brick->rect.width / 2, brick->rect.y + brick->rect.height / 2}, brick->color);
    }

    return brick->hp == 0;
}

bool UpdateBricks(GameState *state, float dt)
{
    bool allBroken = true;

    for (int x = 0; x < BRICK_COLS; x++)
        for (int y = 0; y < BRICK_ROWS; y++)
        {
            if (state->bricks[x][y].hp == 0)
                continue;

            if (state->bricks[x][y].hp > 0)
                allBroken = false;
        }

    return allBroken;
}

void DrawBricks(GameState *state)
{
    float angle = GetTime() * PI;
    float offset = 2.0f * PI / 3.0f;

    Texture2D shapes = GetShapesTexture();
    Rectangle sr = GetShapesTextureRectangle();
    float u0 = sr.x / shapes.width, v0 = sr.y / shapes.height;
    float u1 = (sr.x + sr.width) / shapes.width, v1 = (sr.y + sr.height) / shapes.height;

    rlSetTexture(shapes.id);

    // brick body gradient
    rlBegin(RL_QUADS);
    for (int x = 0; x < BRICK_COLS; x++)
        for (int y = 0; y < BRICK_ROWS; y++)
        {
            Brick *b = &state->bricks[x][y];

            if (b->hp == 0)
                continue;

            Rectangle r = b->rect;
            Color c1 = {255, 255, 255, 192};
            Color c2 = {b->color.r, b->color.g, b->color.b, (unsigned char)(128 + 16 * sinf(angle))};
            Color c3 = {b->color.r, b->color.g, b->color.b, (unsigned char)(128 + 16 * sinf(angle + offset))};
            Color c4 = {b->color.r, b->color.g, b->color.b, (unsigned char)(128 + 16 * sinf(angle + offset * 2.0f))};

            rlColor4ub(c1.r, c1.g, c1.b, c1.a);
            rlTexCoord2f(u0, v0);
            rlVertex2f(r.x, r.y);

            rlColor4ub(c2.r, c2.g, c2.b, c2.a);
            rlTexCoord2f(u0, v1);
            rlVertex2f(r.x, r.y + r.height);

            rlColor4ub(c3.r, c3.g, c3.b, c3.a);
            rlTexCoord2f(u1, v1);
            rlVertex2f(r.x + r.width, r.y + r.height);

            rlColor4ub(c4.r, c4.g, c4.b, c4.a);
            rlTexCoord2f(u1, v0);
            rlVertex2f(r.x + r.width, r.y);
        }
    rlEnd();

    // outline + hp
    rlSetLineWidth(1.0f);
    rlBegin(RL_LINES);

    for (int x = 0; x < BRICK_COLS; x++)
        for (int y = 0; y < BRICK_ROWS; y++)
        {
            Brick *b = &state->bricks[x][y];

            if (b->hp == 0)
                continue;

            Rectangle r = b->rect;

            // outline
            rlColor4ub(b->color.r, b->color.g, b->color.b, 128);
            rlVertex2f(r.x, r.y);
            rlVertex2f(r.x + r.width, r.y);
            rlVertex2f(r.x + r.width, r.y);
            rlVertex2f(r.x + r.width, r.y + r.height);
            rlVertex2f(r.x + r.width, r.y + r.height);
            rlVertex2f(r.x, r.y + r.height);
            rlVertex2f(r.x, r.y + r.height);
            rlVertex2f(r.x, r.y);

            // hp
            for (int i = 1; i < b->hp; i++)
            {
                float ly = r.y + r.height * (float)i / b->hp + 1;

                rlColor4ub(0, 0, 0, 64);
                rlVertex2f(r.x + 1, ly - 1);
                rlVertex2f(r.x + r.width - 1, ly - 1);

                rlColor4ub(0, 0, 0, 128);
                rlVertex2f(r.x + 1, ly);
                rlVertex2f(r.x + r.width - 1, ly);

                rlColor4ub(0, 0, 0, 64);
                rlVertex2f(r.x + 1, ly + 1);
                rlVertex2f(r.x + r.width - 1, ly + 1);
            }
        }

    rlEnd();

    rlSetTexture(0);
}