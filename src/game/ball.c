#include "../types.h"
#include "particle.h"
#include "../audio/music.h"
#include "ball.h"
#include "brick.h"
#include "powerup.h"
#include "background.h"
#include "enemy.h"
#include <stdlib.h>
#include <math.h>

static void CheckPlayer(GameState *state, Ball *ball)
{
    if (CheckCollisionCircleRec(ball->center, BALL_RADIUS, state->player.rect) && sinf(ball->angle * DEG2RAD) > 0.0f)
    {
        float hitOffset = fminf(1.0f, fmaxf(-1.0f, (ball->center.x - state->player.rect.x - state->player.rect.width / 2) / (state->player.rect.width / 2.0f)));

        ball->angle = -90.0f + (hitOffset * 75.0f);

        if (state->player.modifier == PLAYER_MOD_STICKY)
        {
            ball->center.y -= 1;
            ball->speed = 0;
        }

        state->player.rect.y = state->gameField.y + state->gameField.height - (float)state->player.rect.height * 1.5f;

        PlayRandomNote(WF_SQUARE, .5f, .015f, .5f, .5f, .5f);
        CreateParticles(state, ball->center, ball->color, 0.5f, 16);
        CreateParticles(state, ball->center, state->player.color, 0.5f, 16);
        SpawnRipple(state, ball->center, 0.5f);
    }
    else if (state->player.modifier == PLAYER_MOD_PROTECTION && ball->center.y >= state->gameField.y + state->gameField.height - 8)
    {
        ball->angle *= -1;

        PlayRandomNote(WF_SQUARE, .5f, .015f, .5f, .5f, .5f);
        CreateParticles(state, ball->center, ball->color, 0.5f, 16);
        SpawnRipple(state, ball->center, 0.5f);

        for (int j = 0; j < 32; j++)
            CreateParticles(state, (Vector2){state->gameField.x + (float)j / 16.0f * state->gameField.width, ball->center.y},
                            state->player.color, 1.0f, 4);

        state->player.modifier = PLAYER_MOD_NONE;
        state->player.color = SKYBLUE;
    }
}

static void CheckBricks(GameState *state, Ball *ball)
{
    bool hitBrick = false;
    Rectangle ballRect = {
        .x = ball->center.x - BALL_RADIUS,
        .y = ball->center.y - BALL_RADIUS,
        .width = BALL_RADIUS * 2.0f,
        .height = BALL_RADIUS * 2.0f};
    int startX = (ball->center.x - state->gameField.x - WALL_OFFSET_X) / BRICK_WIDTH - 1;
    int startY = (ball->center.y - state->gameField.y - WALL_OFFSET_Y) / BRICK_HEIGHT - 1;
    int endX = startX + 3;
    int endY = startY + 3;

    for (int x = startX >= 0 ? startX : 0; x < BRICK_COLS && x < endX && !hitBrick; x++)
        for (int y = startY >= 0 ? startY : 0; y < BRICK_ROWS && y < endY && !hitBrick; y++)
        {
            if (state->bricks[x][y].hp == 0)
                continue;

            if (state->bricks[x][y].hp < 0 && ball->modifier == BALL_MOD_GHOST)
                continue;

            Rectangle brickRect = state->bricks[x][y].rect;

            if (CheckCollisionCircleRec(ball->center, BALL_RADIUS, brickRect) && CheckCollisionRecs(ballRect, brickRect))
            {
                Rectangle collision = GetCollisionRec(ballRect, brickRect);
                bool broken = false;

                if (state->bricks[x][y].hp < 0 || ball->modifier != BALL_MOD_SUPER)
                {
                    if (collision.width > collision.height)
                    {
                        ball->angle *= -1;

                        if (ball->center.y < brickRect.y)
                            ball->center.y -= collision.height;
                        else
                            ball->center.y += collision.height;
                    }
                    else
                    {
                        ball->angle = 180.0f - ball->angle;

                        if (ball->center.x < brickRect.x)
                            ball->center.x -= collision.width;
                        else
                            ball->center.x += collision.width;
                    }
                }

                if (state->bricks[x][y].hp > 0 && ball->modifier == BALL_MOD_SUPER)
                    broken = DamageBrick(state, &state->bricks[x][y], state->bricks[x][y].hp);
                else if (state->bricks[x][y].hp > 0)
                    broken = DamageBrick(state, &state->bricks[x][y], ball->modifier == BALL_MOD_EXPLOSIVE ? state->bricks[x][y].hp : 1);

                if (broken)
                {
                    PlayRandomNote(ball->modifier == BALL_MOD_EXPLOSIVE ? WF_SQUARE : WF_SAWTOOTH, 1.0f, .15f, .5f, .5f, .5f);
                    CreateParticles(state, (Vector2){brickRect.x + BRICK_WIDTH / 2, brickRect.y + BRICK_HEIGHT / 2}, state->bricks[x][y].color, 1.0f, 64);
                    CreateParticles(state, ball->center, ball->color, 0.5f, ball->modifier == BALL_MOD_EXPLOSIVE ? 64 : 32);
                    SpawnRipple(state, ball->center, ball->modifier == BALL_MOD_EXPLOSIVE ? 1.0f : 0.25f);
                }
                else
                {
                    PlayRandomNote(WF_TRIANGLE, 1.0f, .15f, .5f, .5f, .5f);
                    CreateParticles(state, ball->center, ball->color, 0.5f, 32);
                    SpawnRipple(state, ball->center, 0.125f);

                    if (state->bricks[x][y].hp > 0)
                        CreateParticles(state, (Vector2){brickRect.x + BRICK_WIDTH / 2, brickRect.y + BRICK_HEIGHT / 2}, state->bricks[x][y].color, 1.0f, 32);
                }

                if (broken && ball->modifier == BALL_MOD_EXPLOSIVE)
                    for (int j = -1; j <= 1; j++)
                        for (int k = -1; k <= 1; k++)
                        {
                            if (j == 0 && k == 0 || x + j < 0 || y + k < 0 || x + j >= BRICK_COLS || y + k >= BRICK_ROWS)
                                continue;

                            Brick *adjBrick = &state->bricks[x + j][y + k];

                            if (adjBrick->hp <= 0)
                                continue;

                            DamageBrick(state, adjBrick, adjBrick->hp);
                            CreateParticles(state, (Vector2){adjBrick->rect.x + BRICK_WIDTH / 2, adjBrick->rect.y + BRICK_HEIGHT / 2}, adjBrick->color, 1.0f, 32);
                        }

                hitBrick = true;
                break;
            }
        }
}

static void CheckEnemies(GameState *state, Ball *ball)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!state->enemies[i].active)
            continue;

        Rectangle enemyRect = (Rectangle){state->enemies[i].center.x - state->enemies[i].radius, state->enemies[i].center.y - state->enemies[i].radius, state->enemies[i].radius * 2, state->enemies[i].radius * 2};

        if (CheckCollisionCircleRec(ball->center, BALL_RADIUS, enemyRect))
        {
            PlayRandomNote(WF_TRIANGLE, 1.0f, .15f, .5f, .5f, .5f);
            CreateParticles(state, state->enemies[i].center, state->enemies[i].color, 1.0f, 64);
            SpawnRipple(state, state->enemies[i].center, 0.5f);

            state->score += ENEMY_SCORE;
            state->enemies[i].active = false;
        }
    }
}

void InitBall(GameState *state, int index)
{
    state->balls[index].center.x = state->player.rect.x + state->player.rect.width / 2;
    state->balls[index].center.y = state->player.rect.y - 8;
    state->balls[index].angle = 285;
    state->balls[index].speed = 0;
    state->balls[index].phase = 0;
    state->balls[index].color = SKYBLUE;
    state->balls[index].active = true;
    state->balls[index].modifier = BALL_MOD_NONE;

    for (int i = 0; i < TRAIL_SIZE; i++)
        state->balls[index].trail[i] = state->balls[index].center;
}

bool UpdateBalls(GameState *state, float dt)
{
    bool anyActive = false;

    for (int i = 0; i < MAX_BALLS; i++)
    {
        Ball *ball = &state->balls[i];
        Rectangle gameField = state->gameField;

        if (!ball->active)
            continue;

        if (ball->speed == 0 && state->input.actionPressed)
        {
            PlayRandomNote(WF_TRIANGLE, 1.0f, .15f, .5f, .5f, .5f);
            ball->speed = BALL_BASE_SPEED;
        }

        ball->center.x += dt * ball->speed * cosf(ball->angle * DEG2RAD);
        ball->center.y += dt * ball->speed * sinf(ball->angle * DEG2RAD);

        if (ball->center.y >= gameField.y + gameField.height)
        {
            ball->active = false;
            PlayRandomNote(WF_SQUARE, 1.0f, .15f, .5f, .5f, .5f);
            CreateParticles(state, ball->center, ball->color, 2.0f, 64);
            SpawnRipple(state, ball->center, 1.0f);

            continue;
        }

        if (ball->center.x + BALL_RADIUS >= gameField.x + gameField.width)
        {
            ball->center.x = gameField.x + gameField.width - BALL_RADIUS;
            ball->angle = 180.0f - ball->angle;
            PlayRandomNote(WF_SINE, .5f, .015f, .5f, .5f, .5f);
            CreateParticles(state, ball->center, ball->color, 0.5f, 32);
            SpawnRipple(state, ball->center, 0.25f);
        }

        if (ball->center.x - BALL_RADIUS <= gameField.x)
        {
            ball->center.x = gameField.x + BALL_RADIUS;
            ball->angle = 180.0f - ball->angle;
            PlayRandomNote(WF_SINE, .5f, .015f, .5f, .5f, .5f);
            CreateParticles(state, ball->center, ball->color, 0.5f, 32);
            SpawnRipple(state, ball->center, 0.25f);
        }

        if (ball->center.y - BALL_RADIUS <= gameField.y)
        {
            ball->center.y = gameField.y + BALL_RADIUS;
            ball->angle *= -1;
            PlayRandomNote(WF_SINE, .5f, .015f, .5f, .5f, .5f);
            CreateParticles(state, ball->center, ball->color, 0.5f, 32);
            SpawnRipple(state, ball->center, 0.25f);
        }

        CheckPlayer(state, ball);
        CheckBricks(state, ball);
        CheckEnemies(state, ball);

        if (ball->speed > 0 && ball->speed < BALL_BASE_SPEED * 2)
            ball->speed += dt;

        ball->angle = fmodf(ball->angle, 360.0f);

        if (ball->angle < 0.0f)
            ball->angle += 360.0f;

        if (ball->active)
            anyActive = true;

        ball->phase += dt;

        if (ball->phase >= 0.025f)
        {
            ball->phase -= 0.025f;

            for (int j = TRAIL_SIZE - 1; j > 0; j--)
                ball->trail[j] = ball->trail[j - 1];

            ball->trail[0] = ball->center;
        }
    }

    return anyActive;
}

void DrawBalls(GameState *state)
{
    float angle = GetTime() * PI;

    for (int i = 0; i < MAX_BALLS; i++)
        if (state->balls[i].active)
        {
            for (int j = TRAIL_SIZE - 1; j >= 0; j--)
            {
                float k = (1.0f - ((float)j + 1.0f) / (float)TRAIL_SIZE);

                DrawCircleGradient(state->balls[i].trail[j], BALL_RADIUS,
                                   (Color){255, 255, 255, (unsigned char)(k * (128 + 64 * sinf(angle * 2)))},
                                   (Color){state->balls[i].color.r, state->balls[i].color.g, state->balls[i].color.b, (unsigned char)(k * (128 + 64 * cosf(angle * 2)))});
            }

            DrawCircleGradient(state->balls[i].center, BALL_RADIUS,
                               (Color){255, 255, 255, (unsigned char)(208 + 32 * sinf(angle))},
                               (Color){state->balls[i].color.r, state->balls[i].color.g, state->balls[i].color.b, (unsigned char)(208 + 32 * cosf(angle))});
            DrawCircleLinesV(state->balls[i].center, BALL_RADIUS,
                             (Color){state->balls[i].color.r, state->balls[i].color.g, state->balls[i].color.b, 192});
        }
}