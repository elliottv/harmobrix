#include "../types.h"
#include "ball.h"
#include "particle.h"
#include "powerup.h"
#include "../audio/synth.h"
#include "../audio/music.h"
#include "background.h"
#include <math.h>
#include <stdlib.h>

static const Color powerupColors[POWERUP_TYPE_COUNT] = {
    GREEN, PURPLE, PINK, DARKPURPLE, LIME, GOLD, YELLOW,
    BLUE, RED, ORANGE, PURPLE, GRAY};

static const char *powerupLetters[POWERUP_TYPE_COUNT] = {
    "Wide", "Mult", "Life", "Slow", "Fast", "Pnts", "Stck",
    "Prot", "Lazr", "Expl", "Supr", "Ghst"};

static void ApplyPowerup(GameState *state, Powerup *powerup)
{
    switch (powerup->type)
    {
    default:
    case POWERUP_WIDER:
        if (state->player.rect.width < PLAYER_BASE_WIDTH * 3)
        {
            state->player.rect.x -= PLAYER_BASE_WIDTH / 2;
            state->player.rect.width += PLAYER_BASE_WIDTH;
        }
        break;
    case POWERUP_MULTIBALL:
    {
        int spawnedCount = 0;

        for (int j = 0; j < MAX_BALLS && spawnedCount < 4; j++)
        {
            if (state->balls[j].active)
                continue;

            InitBall(state, j);
            state->balls[j].angle = 200 + rand() % 150;
            state->balls[j].speed = POWERUP_BASE_SPEED;
            spawnedCount++;
        }
    }
    break;
    case POWERUP_LIFE:
        state->lives++;
        break;
    case POWERUP_SLOW:
        for (int i = 0; i < MAX_BALLS; i++)
            state->balls[i].speed = BALL_SLOW_SPEED;
        break;
    case POWERUP_SPEED:
        if (state->player.speed < PLAYER_BASE_SPEED * 3)
            state->player.speed += PLAYER_BASE_SPEED;
        break;
    case POWERUP_POINTS:
        state->score += POWERUP_SCORE * 4;
        break;
    case POWERUP_STICKY:
        state->player.modifier = PLAYER_MOD_STICKY;
        state->player.color = YELLOW;
        break;
    case POWERUP_PROTECTION:
        state->player.modifier = PLAYER_MOD_PROTECTION;
        state->player.color = BLUE;
        break;
    case POWERUP_LASER:
        state->player.modifier = PLAYER_MOD_LASER;
        state->player.color = RED;
        break;
    case POWERUP_EXPLOSIVE:
        for (int i = 0; i < MAX_BALLS; i++)
        {
            state->balls[i].modifier = BALL_MOD_EXPLOSIVE;
            state->balls[i].color = ORANGE;
        }
        break;
    case POWERUP_SUPER:
        for (int i = 0; i < MAX_BALLS; i++)
        {
            state->balls[i].modifier = BALL_MOD_SUPER;
            state->balls[i].color = PURPLE;
        }
        break;
    case POWERUP_GHOST:
        for (int i = 0; i < MAX_BALLS; i++)
        {
            state->balls[i].modifier = BALL_MOD_GHOST;
            state->balls[i].color = LIGHTGRAY;
        }
        break;
    }
}

void SpawnPowerup(GameState *state, Vector2 position)
{
    for (int i = 0; i < MAX_POWERUPS; i++)
    {
        if (state->powerups[i].active)
            continue;

        state->powerups[i].active = true;
        state->powerups[i].type = (PowerupType)(rand() % POWERUP_TYPE_COUNT);
        state->powerups[i].rect = (Rectangle){position.x - POWERUP_WIDTH / 2, position.y - POWERUP_HEIGHT / 2, POWERUP_WIDTH, POWERUP_HEIGHT};
        state->powerups[i].color = powerupColors[state->powerups[i].type];

        break;
    }
}

void UpdatePowerups(GameState *state, float dt)
{
    for (int i = 0; i < MAX_POWERUPS; i++)
    {
        Powerup *powerup = &state->powerups[i];

        if (!state->powerups[i].active)
            continue;

        powerup->rect.y += dt * 128;

        if (CheckCollisionRecs(powerup->rect, state->player.rect))
        {
            Vector2 center = {powerup->rect.x + powerup->rect.width / 2, powerup->rect.y + powerup->rect.height / 2};

            ApplyPowerup(state, powerup);

            powerup->active = false;
            state->score += POWERUP_SCORE;

            PlayRandomNote(WF_SAWTOOTH, 1.0f, .15f, .5f, .5f, .5f);
            CreateParticles(state, center, powerup->color, 2.0f, 64);
            SpawnRipple(state, center, 0.25f);
        }

        if (powerup->rect.y > state->gameField.y + state->gameField.height)
            powerup->active = false;
    }
}

void DrawPowerups(GameState *state)
{
    float angle = GetTime() * PI;
    float offset = 2.0f * PI / 3.0f;

    for (int i = 0; i < MAX_POWERUPS; i++)
    {
        if (!state->powerups[i].active)
            continue;

        DrawRectangleGradientEx(state->powerups[i].rect,
                                (Color){255, 255, 255, 192},
                                (Color){state->powerups[i].color.r, state->powerups[i].color.g, state->powerups[i].color.b, (unsigned char)(128 + 16 * sinf(angle))},
                                (Color){state->powerups[i].color.r, state->powerups[i].color.g, state->powerups[i].color.b, (unsigned char)(128 + 16 * sinf(angle + offset))},
                                (Color){state->powerups[i].color.r, state->powerups[i].color.g, state->powerups[i].color.b, (unsigned char)(128 + 16 * sinf(angle + offset * 2.0f))});
        DrawRectangleLines(state->powerups[i].rect.x, state->powerups[i].rect.y, state->powerups[i].rect.width, state->powerups[i].rect.height,
                           (Color){state->powerups[i].color.r, state->powerups[i].color.g, state->powerups[i].color.b, 128});
        DrawText(powerupLetters[state->powerups[i].type],
                 state->powerups[i].rect.x + state->powerups[i].rect.width / 2 - MeasureText(powerupLetters[state->powerups[i].type], 20) / 2,
                 state->powerups[i].rect.y + 2, 20, (Color){255, 255, 255, 192});
    }
}