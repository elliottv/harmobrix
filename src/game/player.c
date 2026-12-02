#include "../gui/raygui.h"
#include "../audio/synth.h"
#include "../audio/music.h"
#include "../types.h"
#include "player.h"
#include "powerup.h"
#include "brick.h"
#include "particle.h"
#include "background.h"
#include "enemy.h"
#include <math.h>

static void UpdateProjectiles(GameState *state, float dt)
{
    for (int i = 0; i < 2; i++)
    {
        if (state->player.laserProjectiles[i].y <= state->gameField.y)
            continue;

        state->player.laserProjectiles[i].y -= dt * state->gameField.height;
        
        if (state->player.laserProjectiles[i].y <= state->gameField.y)
        {
            PlayRandomNote(WF_TRIANGLE, 1.0f, .15f, .5f, .5f, .5f);
            CreateParticles(state, (Vector2){state->player.laserProjectiles[i].x, state->player.laserProjectiles[i].y}, state->player.color, 1.0f, 32);
            SpawnRipple(state, (Vector2){state->player.laserProjectiles[i].x, state->player.laserProjectiles[i].y}, 0.125f);

            continue;
        }

        int y = (state->player.laserProjectiles[i].y - state->gameField.y - WALL_OFFSET_Y) / BRICK_HEIGHT;
        int x = (state->player.laserProjectiles[i].x - state->gameField.x - WALL_OFFSET_X) / BRICK_WIDTH;

        if (x >= 0 && x < BRICK_COLS && y >= 0 && y < BRICK_ROWS && state->bricks[x][y].hp != 0)
        {
            if (DamageBrick(state, &state->bricks[x][y], 1))
            {
                PlayRandomNote(WF_SAWTOOTH, 1.0f, .15f, .5f, .5f, .5f);
                CreateParticles(state, (Vector2){state->bricks[x][y].rect.x + BRICK_WIDTH / 2, state->bricks[x][y].rect.y + BRICK_HEIGHT / 2}, state->bricks[x][y].color, 1.0f, 64);
                CreateParticles(state, (Vector2){state->player.laserProjectiles[i].x, state->player.laserProjectiles[i].y}, state->player.color, 1.0f, 32);
                SpawnRipple(state, (Vector2){state->player.laserProjectiles[i].x, state->player.laserProjectiles[i].y}, 0.25f);
            }
            else
            {
                PlayRandomNote(WF_TRIANGLE, 1.0f, .15f, .5f, .5f, .5f);
                CreateParticles(state, (Vector2){state->player.laserProjectiles[i].x, state->player.laserProjectiles[i].y}, state->player.color, 1.0f, 32);
                SpawnRipple(state, (Vector2){state->player.laserProjectiles[i].x, state->player.laserProjectiles[i].y}, 0.125f);

                if (state->bricks[x][y].hp >= 0)
                    CreateParticles(state, (Vector2){state->bricks[x][y].rect.x + BRICK_WIDTH / 2, state->bricks[x][y].rect.y + BRICK_HEIGHT / 2}, state->bricks[x][y].color, 1.0f, 32);
            }

            state->player.laserProjectiles[i].y = -1;
        }

        for (int j = 0; j < MAX_ENEMIES; j++)
        {
            if (!state->enemies[j].active)
                continue;

            Rectangle enemyRect = (Rectangle){state->enemies[j].center.x - state->enemies[j].radius, state->enemies[j].center.y - state->enemies[j].radius, state->enemies[j].radius * 2, state->enemies[j].radius * 2};

            if (CheckCollisionPointRec(state->player.laserProjectiles[i], enemyRect))
            {
                PlayRandomNote(WF_TRIANGLE, 1.0f, .15f, .5f, .5f, .5f);
                CreateParticles(state, (Vector2){state->player.laserProjectiles[i].x, state->player.laserProjectiles[i].y}, state->player.color, 1.0f, 32);
                CreateParticles(state, state->enemies[j].center, state->enemies[j].color, 1.0f, 64);
                SpawnRipple(state, state->enemies[j].center, 0.5f);

                state->score += BRICK_SCORE;
                state->enemies[j].active = false;
                state->player.laserProjectiles[i].y = -1;
            }
        }
    }
}

void ResetPlayer(GameState *state)
{
    state->player = (Player){.rect = {state->gameField.x + state->gameField.width / 2 - PLAYER_BASE_WIDTH / 2,
                                      state->gameField.y + state->gameField.height - PLAYER_HEIGHT * 2,
                                      PLAYER_BASE_WIDTH, PLAYER_HEIGHT},
                             .color = SKYBLUE,
                             .speed = PLAYER_BASE_SPEED,
                             .phase = 0,
                             .laserCooldown = 0,
                             .laserProjectiles = {0},
                             .modifier = PLAYER_MOD_NONE};

    for (int i = 0; i < TRAIL_SIZE; i++)
        state->player.trail[i] = state->player.rect;
}

void UpdatePlayer(GameState *state, float dt)
{
    float targetY = state->gameField.y + state->gameField.height - PLAYER_HEIGHT * 2;
    float prevX = state->player.rect.x;

    if (state->player.modifier == PLAYER_MOD_LASER && state->player.laserCooldown <= 0 && state->input.actionPressed)
    {
        PlayRandomNote(WF_SAWTOOTH, 1.0f, .15f, .5f, .5f, .5f);
        state->player.laserCooldown = 1.0f;
        state->player.laserProjectiles[0] = (Vector2){state->player.rect.x + 8, state->player.rect.y};
        state->player.laserProjectiles[1] = (Vector2){state->player.rect.x + state->player.rect.width - 8, state->player.rect.y};
    }

    if (state->input.leftDown)
        state->player.rect.x -= state->player.speed * dt;

    if (state->input.rightDown)
        state->player.rect.x += state->player.speed * dt;

    state->player.rect.x = fmaxf(state->player.rect.x, state->gameField.x);
    state->player.rect.x = fminf(state->player.rect.x, state->gameField.x + state->gameField.width - state->player.rect.width);

    for (int i = 0; i < MAX_BALLS; i++)
        if (state->balls[i].active && state->balls[i].speed == 0)
            state->balls[i].center.x += state->player.rect.x - prevX;

    if (state->player.rect.y < targetY)
        state->player.rect.y = targetY;
    if (state->player.rect.y > targetY)
        state->player.rect.y -= dt * PLAYER_HEIGHT * 2;

    if (state->player.laserCooldown > 0)
        state->player.laserCooldown -= dt;

    UpdateProjectiles(state, dt);

    state->player.phase += dt;

    if (state->player.phase >= 0.025f)
    {
        state->player.phase -= 0.025f;

        for (int i = TRAIL_SIZE - 1; i > 0; i--)
            state->player.trail[i] = state->player.trail[i - 1];

        state->player.trail[0] = state->player.rect;
    }
}

void DrawPlayer(GameState *state)
{
    float angle = GetTime() * PI;
    float offset = 2.0f * PI / 3.0f;

    for (int i = TRAIL_SIZE - 1; i >= 0; i--)
    {
        float k = (1.0f - ((float)i + 1.0f) / (float)TRAIL_SIZE);

        DrawRectangleGradientEx(state->player.trail[i],
                                (Color){255, 255, 255, (unsigned char)(128 * k)},
                                (Color){state->player.color.r, state->player.color.g, state->player.color.b, (unsigned char)(k * (64 + 64 * sinf(angle * 2)))},
                                (Color){state->player.color.r, state->player.color.g, state->player.color.b, (unsigned char)(k * (64 + 64 * sinf(angle * 2 + offset)))},
                                (Color){state->player.color.r, state->player.color.g, state->player.color.b, (unsigned char)(k * (64 + 64 * sinf(angle * 2 + offset * 2.0f)))});
    }

    if (state->player.modifier == PLAYER_MOD_PROTECTION)
        DrawLineEx((Vector2){state->gameField.x, state->gameField.y + state->gameField.height - PLAYER_HEIGHT},
                   (Vector2){state->gameField.x + state->gameField.width, state->gameField.y + state->gameField.height - PLAYER_HEIGHT},
                   2, (Color){state->player.color.r, state->player.color.g, state->player.color.b, (unsigned char)((sinf(GetTime() * PI * 4) + 1) / 2 * 64 + 128)});

    for (int i = 0; i < 2; i++)
        if (state->player.laserProjectiles[i].y > state->gameField.y)
            DrawRectangleGradientV(state->player.laserProjectiles[i].x, state->player.laserProjectiles[i].y,
                                   6, fminf(128, state->gameField.y + state->gameField.height - state->player.laserProjectiles[i].y),
                                   (Color){state->player.color.r, state->player.color.g, state->player.color.b, 192}, BLANK);

    DrawRectangleGradientEx(state->player.rect,
                            (Color){255, 255, 255, 128},
                            (Color){state->player.color.r, state->player.color.g, state->player.color.b, (unsigned char)(96 + 96 * sinf(angle))},
                            (Color){state->player.color.r, state->player.color.g, state->player.color.b, (unsigned char)(96 + 96 * sinf(angle + offset))},
                            (Color){state->player.color.r, state->player.color.g, state->player.color.b, (unsigned char)(96 + 96 * sinf(angle + offset * 2.0f))});
    DrawRectangleLinesEx(state->player.rect, 1, (Color){state->player.color.r, state->player.color.g, state->player.color.b, 128});
}