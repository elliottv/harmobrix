#include "../types.h"
#include "particle.h"
#include <stdlib.h>
#include <math.h>
#include "rlgl.h"

void CreateParticles(GameState *state, Vector2 position, Color color, float duration, int count)
{
    int k = 0;

    for (int i = 0; i < MAX_PARTICLES && k < count; i++)
    {
        if (state->particles[i].phase < state->particles[i].duration)
            continue;

        state->particles[i].phase = 0;
        state->particles[i].position = position;
        state->particles[i].angle = rand() % 360;
        state->particles[i].speed = PARTICLE_BASE_SPEED + rand() % (PARTICLE_BASE_SPEED / 2);
        state->particles[i].duration = duration;
        state->particles[i].color = color;
        k++;
    }
}

void UpdateParticles(GameState *state, float dt)
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        if (state->particles[i].phase >= state->particles[i].duration)
            continue;

        state->particles[i].phase += dt;
        state->particles[i].position.x += dt * state->particles[i].speed * cosf(state->particles[i].angle * DEG2RAD);
        state->particles[i].position.y += dt * state->particles[i].speed * sinf(state->particles[i].angle * DEG2RAD);
    }
}

void DrawParticles(GameState *state)
{
    Texture2D shapes = GetShapesTexture();
    Rectangle sr = GetShapesTextureRectangle();
    float u0 = sr.x / shapes.width, v0 = sr.y / shapes.height;
    float u1 = (sr.x + sr.width) / shapes.width, v1 = (sr.y + sr.height) / shapes.height;

    rlSetTexture(shapes.id);
    rlBegin(RL_QUADS);
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        const Particle *p = &state->particles[i];
        
        if (p->phase >= p->duration)
            continue;

        float k = 1.0f - p->phase / p->duration;
        rlColor4ub((unsigned char)(p->color.r * k), (unsigned char)(p->color.g * k),
                   (unsigned char)(p->color.b * k), (unsigned char)(p->color.a * k));

        rlTexCoord2f(u0, v0);
        rlVertex2f(p->position.x, p->position.y);
        rlTexCoord2f(u0, v1);
        rlVertex2f(p->position.x, p->position.y + 2);
        rlTexCoord2f(u1, v1);
        rlVertex2f(p->position.x + 2, p->position.y + 2);
        rlTexCoord2f(u1, v0);
        rlVertex2f(p->position.x + 2, p->position.y);
    }
    rlEnd();
    rlSetTexture(0);
}