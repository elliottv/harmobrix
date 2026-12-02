#pragma once

#include "raylib.h"
#include <stdbool.h>

#define BRICK_COLS 16
#define BRICK_ROWS 16
#define MAX_BALLS 16
#define TRAIL_SIZE 8
#define MAX_POWERUPS 16
#define MAX_PARTICLES 2048
#define MAX_RIPPLES 16
#define MAX_ENEMIES 4
#define POWERUP_RATE 4
#define ENEMY_RATE 4
#define ENEMY_MOVE_RATE 2
#define LEVEL_SCORE 1000
#define ENEMY_SCORE 100
#define POWERUP_SCORE 100
#define BRICK_SCORE 10
#define BASE_LIVES 5

#define GAME_WIDTH 1600
#define GAME_HEIGHT 1200
#define FIELD_OFFSET 16
#define FIELD_OFFSET_TOP 64
#define BRICK_WIDTH 96
#define BRICK_HEIGHT 32
#define WALL_OFFSET_X 16
#define WALL_OFFSET_Y 0
#define BALL_RADIUS 8
#define BALL_BASE_SPEED 512
#define BALL_SLOW_SPEED 384
#define PLAYER_BASE_SPEED 512
#define POWERUP_BASE_SPEED 512
#define PROJECTILE_BASE_SPEED 256
#define PARTICLE_BASE_SPEED 128
#define PLAYER_BASE_WIDTH 128
#define PLAYER_HEIGHT 16
#define POWERUP_WIDTH 64
#define POWERUP_HEIGHT 24
#define PROJECTILE_RADIUS 4

typedef enum
{
    SCENE_TITLE,
    SCENE_LEVEL,
    SCENE_GAME_OVER
} SceneType;

typedef enum
{
    POWERUP_WIDER,
    POWERUP_MULTIBALL,
    POWERUP_LIFE,
    POWERUP_SLOW,
    POWERUP_SPEED,
    POWERUP_POINTS,
    POWERUP_STICKY,
    POWERUP_PROTECTION,
    POWERUP_LASER,
    POWERUP_EXPLOSIVE,
    POWERUP_SUPER,
    POWERUP_GHOST,
    POWERUP_TYPE_COUNT
} PowerupType;

typedef enum
{
    PLAYER_MOD_NONE,
    PLAYER_MOD_STICKY,
    PLAYER_MOD_PROTECTION,
    PLAYER_MOD_LASER,
    PLAYER_MOD_COUNT
} PlayerModifier;

typedef enum
{
    BALL_MOD_NONE,
    BALL_MOD_EXPLOSIVE,
    BALL_MOD_SUPER,
    BALL_MOD_GHOST,
    BALL_MOD_COUNT
} BallModifier;

typedef struct
{
    Rectangle rect;
    float speed;
    float phase;
    Color color;
    Rectangle trail[TRAIL_SIZE];
    PlayerModifier modifier;
    Vector2 laserProjectiles[2];
    float laserCooldown;
} Player;

typedef struct
{
    Vector2 center;
    float speed;
    float angle;
    float phase;
    Color color;
    bool active;
    Vector2 trail[TRAIL_SIZE];
    BallModifier modifier;
} Ball;

typedef struct
{
    Vector2 position;
    float angle;
    float speed;
    float duration;
    float phase;
    Color color;
} Particle;

typedef struct
{
    int hp;
    Color color;
    Rectangle rect;
} Brick;

typedef struct
{
    Rectangle rect;
    PowerupType type;
    Color color;
    bool active;
} Powerup;

typedef struct
{
    Vector2 center;
    Vector2 direction;
    float radius;
    float phase;
    Color color;
    bool active;
    bool projectileActive;
    Vector2 projectilePosition;
    Vector2 projectileDirection;
} Enemy;

typedef struct
{
    Shader shader;
    float totalTime;
    Vector4 ripples[MAX_RIPPLES];
    int rippleIndex;
    int timeLocation;
    int ripplesLocation;
    int ballsLocation;
    int playerLocation;
} Background;

typedef struct
{
    int lives;
    int level;
    int score;
    int hiscore;
} SaveData;

typedef struct
{
    bool leftDown;
    bool rightDown;
    bool actionPressed;
    bool startPressed;
} InputState;

typedef struct
{
    SceneType scene;
    int lives;
    int level;
    int score;
    int hiscore;
    int lastScore;
    float clearMessageTime;
    float losePauseTime;
    bool paused;
    Brick bricks[BRICK_COLS][BRICK_ROWS];
    Ball balls[MAX_BALLS];
    Player player;
    Powerup powerups[MAX_POWERUPS];
    Particle particles[MAX_PARTICLES];
    Enemy enemies[MAX_ENEMIES];
    Background background;
    Rectangle gameField;
    InputState input;
} GameState;
