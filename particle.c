#include "particle.h"
#include <SDL2/SDL_render.h>
#include <time.h>

void ParticleSystem_Init(ParticleSystem *ps, int count, int screenW,
                         int screenH, float width) {
    ps->count = count;
    ps->screenW = screenW;
    ps->screenH = screenH;
    ps->width = width;
    ps->maxVel = 40.0f;
    ps->frictionRate = 1.0f;

    ps->x = malloc(sizeof(float) * count);
    ps->y = malloc(sizeof(float) * count);
    ps->vx = malloc(sizeof(float) * count);
    ps->vy = malloc(sizeof(float) * count);
    ps->ax = malloc(sizeof(float) * count);
    ps->ay = malloc(sizeof(float) * count);

    if (!ps->x || !ps->y || !ps->vx || !ps->vy || !ps->ax || !ps->ay) {
        fprintf(stderr, "E: Allocating particle memory\n");
        exit(1);
    }

    // (float)rand() / (float)RAND_MAX -> rand float bw 0.0 - 1.0
    srand((unsigned int)time(NULL));
    for (int i = 0; i < count; i++) {
        ps->x[i] = rand() % screenW;
        ps->y[i] = rand() % screenH;
        ps->vx[i] = ((float)rand() / (float)RAND_MAX - 0.5) * 50;
        ps->vy[i] = ((float)rand() / (float)RAND_MAX - 0.5) * 50;
        ps->ax[i] = 0.0f;
        ps->ay[i] = 0.0f;
    }
}

void ParticleSystem_Destroy(ParticleSystem *ps) {
    free(ps->x);
    free(ps->y);
    free(ps->vx);
    free(ps->vy);
    free(ps->ax);
    free(ps->ay);

    ps->x = ps->y = ps->vx = ps->vy = ps->ax = ps->ay = NULL;
    ps->count = 0;
}

void ParticleSystem_AddForce(ParticleSystem *ps, int i, float fx, float fy) {
    if (i < 0 || i >= ps->count)
        return;
    ps->ax[i] += fx;
    ps->ay[i] += fy;
}

void ParticleSystem_Update(ParticleSystem *ps, float dt) {
    float half = ps->width / 2.0f;

    for (int i = 0; i < ps->count; i++) {
        ps->vx[i] += ps->ax[i] * dt;
        ps->vy[i] += ps->ay[i] * dt;

        // clamp velocity
        if (ps->vx[i] > ps->maxVel)
            ps->vx[i] = ps->maxVel;
        if (ps->vx[i] < -ps->maxVel)
            ps->vx[i] = -ps->maxVel;
        if (ps->vy[i] > ps->maxVel)
            ps->vy[i] = ps->maxVel;
        if (ps->vy[i] < -ps->maxVel)
            ps->vy[i] = -ps->maxVel;

        // damping
        ps->vx[i] *= ps->frictionRate;
        ps->vy[i] *= ps->frictionRate;

        // update position
        ps->x[i] += ps->vx[i] * dt;
        ps->y[i] += ps->vy[i] * dt;

        // bounce on screen edges
        if (ps->x[i] > ps->screenW - half) {
            ps->x[i] = ps->screenW - half;
            ps->vx[i] *= -1;
        } else if (ps->x[i] < half) {
            ps->x[i] = half;
            ps->vx[i] *= -1;
        }

        if (ps->y[i] > ps->screenH - half) {
            ps->y[i] = ps->screenH - half;
            ps->vy[i] *= -1;
        } else if (ps->y[i] < half) {
            ps->y[i] = half;
            ps->vy[i] *= -1;
        }

        ps->ax[i] = 0.0f;
        ps->ay[i] = 0.0f;
    }
}

void ParticleSystem_Render(ParticleSystem *ps, SDL_Renderer *renderer) {
    SDL_Rect rect;
    rect.w = (int)ps->width;
    rect.h = (int)ps->width;

    for (int i = 0; i < ps->count; i++) {
        rect.x = (int)(ps->x[i] - ps->width / 2.0f);
        rect.y = (int)(ps->y[i] - ps->width / 2.0f);

        // SDL_RenderFillRect(renderer, &rect);
        SDL_RenderDrawPoint(renderer, (int)(ps->x[i]), (int)ps->y[i]);
    }
}
