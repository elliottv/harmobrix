#include "../types.h"
#include "../audio/music.h"
#include "particle.h"
#include "background.h"
#include "enemy.h"
#include <stdlib.h>
#include <math.h>

void SpawnEnemy(GameState *state, Vector2 position, Color color)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (state->enemies[i].active)
            continue;

        state->enemies[i].active = true;
        state->enemies[i].center = position;
        state->enemies[i].direction = (Vector2){0};
        state->enemies[i].projectileActive = false;
        state->enemies[i].radius = BRICK_HEIGHT / 2;
        state->enemies[i].phase = 0.0f;
        state->enemies[i].color = color;

        break;
    }
}

static bool UpdateProjectile(GameState *state, Enemy *enemy, float dt)
{
    enemy->projectilePosition.x += enemy->projectileDirection.x * dt * PROJECTILE_BASE_SPEED;
    enemy->projectilePosition.y += enemy->projectileDirection.y * dt * PROJECTILE_BASE_SPEED;

    if (enemy->projectilePosition.y > state->gameField.y + state->gameField.height)
    {
        enemy->projectileActive = false;
        return false;
    }

    if (CheckCollisionPointRec(enemy->projectilePosition, state->player.rect))
    {
        Vector2 playerCenter = (Vector2){state->player.rect.x + state->player.rect.width / 2, state->player.rect.y + state->player.rect.height / 2};

        if (state->player.rect.width <= PLAYER_BASE_WIDTH)
        {
            PlayRandomNote(WF_SQUARE, 1.0f, .15f, .5f, .5f, .5f);
            return true;
        }

        PlayRandomNote(WF_SQUARE, 0.5f, .15f, .5f, .5f, .5f);
        SpawnRipple(state, playerCenter, 0.5f);
        CreateParticles(state, playerCenter, state->player.color, 2.0f, 64);

        enemy->projectileActive = false;
        state->player.rect.width -= PLAYER_BASE_WIDTH;
        state->player.rect.x += PLAYER_BASE_WIDTH / 2;
    }

    return false;
}

bool UpdateEnemies(GameState *state, float dt)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!state->enemies[i].active)
            continue;

        state->enemies[i].center.x += state->enemies[i].direction.x * BRICK_WIDTH * dt;
        state->enemies[i].center.y += state->enemies[i].direction.y * BRICK_HEIGHT * dt;
        state->enemies[i].phase += dt;

        if (state->enemies[i].center.x < state->gameField.x + state->enemies[i].radius + WALL_OFFSET_X)
            state->enemies[i].center.x = state->gameField.x + state->enemies[i].radius + WALL_OFFSET_X;

        if (state->enemies[i].center.x > state->gameField.x + state->gameField.width - state->enemies[i].radius - WALL_OFFSET_X)
            state->enemies[i].center.x = state->gameField.x + state->gameField.width - state->enemies[i].radius - WALL_OFFSET_X;

        if (state->enemies[i].center.y < state->gameField.y + state->enemies[i].radius + WALL_OFFSET_Y)
            state->enemies[i].center.y = state->gameField.y + state->enemies[i].radius + WALL_OFFSET_Y;

        if (state->enemies[i].center.y > state->gameField.y + state->gameField.height / 3 * 2 - state->enemies[i].radius - WALL_OFFSET_Y)
            state->enemies[i].center.y = state->gameField.y + state->gameField.height / 3 * 2 - state->enemies[i].radius - WALL_OFFSET_Y;

        if (state->enemies[i].phase >= 1.0f)
        {
            bool moving = state->enemies[i].direction.x != 0 || state->enemies[i].direction.y != 0;

            state->enemies[i].phase -= 1.0f;

            if (rand() % ENEMY_MOVE_RATE)
            {
                if (moving)
                    state->enemies[i].direction = (Vector2){0};
                else
                    state->enemies[i].direction = (Vector2){rand() % 3 - 1, rand() % 3 - 1};
            }
            else if (!moving && !state->enemies[i].projectileActive)
            {
                float dx = (state->player.rect.x + state->player.rect.width / 2) - state->enemies[i].center.x;
                float dy = (state->player.rect.y + state->player.rect.height / 2) - state->enemies[i].center.y;
                float dist = hypotf(dx, dy);

                state->enemies[i].projectileActive = true;
                state->enemies[i].projectilePosition = (Vector2){state->enemies[i].center.x, state->enemies[i].center.y + state->enemies[i].radius};
                state->enemies[i].projectileDirection = (Vector2){.x = dx / dist, .y = dy / dist};

                PlayRandomNote(WF_SINE, 1.0f, .15f, .5f, .5f, .5f);
            }
        }

        if (state->enemies[i].projectileActive && UpdateProjectile(state, &state->enemies[i], dt))
            return true;
    }

    return false;
}

void DrawEnemies(GameState *state)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!state->enemies[i].active)
            continue;

        float angle = GetTime() * PI;
        float offset = (2.0f * PI) / 3.0f;
        Vector2 v1 = (Vector2){
            .x = state->enemies[i].center.x + state->enemies[i].radius * cosf(angle),
            .y = state->enemies[i].center.y + state->enemies[i].radius * sinf(angle),
        };
        Vector2 v2 = (Vector2){
            .x = state->enemies[i].center.x + state->enemies[i].radius * cosf(angle + offset * 2.0f),
            .y = state->enemies[i].center.y + state->enemies[i].radius * sinf(angle + offset * 2.0f),
        };
        Vector2 v3 = (Vector2){
            .x = state->enemies[i].center.x + state->enemies[i].radius * cosf(angle + offset),
            .y = state->enemies[i].center.y + state->enemies[i].radius * sinf(angle + offset),
        };

        DrawTriangleGradient(v1, v2, v3,
                             (Color){255, 255, 255, 192},
                             (Color){
                                 state->enemies[i].color.r, state->enemies[i].color.g, state->enemies[i].color.b,
                                 (unsigned char)(192 + 16 * sinf(angle))},
                             (Color){
                                 state->enemies[i].color.r, state->enemies[i].color.g, state->enemies[i].color.b,
                                 (unsigned char)(192 + 16 * cosf(angle))});
        DrawTriangleLines(v1, v2, v3, (Color){state->enemies[i].color.r, state->enemies[i].color.g, state->enemies[i].color.b, 192});

        if (state->enemies[i].projectileActive)
        {
            for (int j = TRAIL_SIZE - 1; j >= 0; j--)
            {
                float k = (1.0f - ((float)j + 1.0f) / (float)TRAIL_SIZE);

                DrawCircle(state->enemies[i].projectilePosition.x - state->enemies[i].projectileDirection.x * j * 4,
                           state->enemies[i].projectilePosition.y - state->enemies[i].projectileDirection.y * j * 4,
                           PROJECTILE_RADIUS, (Color){state->enemies[i].color.r, state->enemies[i].color.g, state->enemies[i].color.b, (unsigned char)((192 + 32 * sinf(angle)) * k)});
            }

            DrawCircleGradient((Vector2){state->enemies[i].projectilePosition.x - state->enemies[i].projectileDirection.x,
                                         state->enemies[i].projectilePosition.y - state->enemies[i].projectileDirection.y},
                               PROJECTILE_RADIUS,
                               (Color){255, 255, 255, (unsigned char)(240 + 16 * sinf(angle))},
                               (Color){state->enemies[i].color.r, state->enemies[i].color.g, state->enemies[i].color.b, (unsigned char)(208 + 32 * cosf(angle))});
        }
    }
}