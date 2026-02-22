#ifndef PARTICLE_H
#define PARTICLE_H

#include <SDL2/SDL.h>
#include <stdlib.h> // for malloc/free
#include <stdio.h>
#include <time.h>

typedef struct {
    int count;        // number of particles

    float* x;         // positions
    float* y;

    float* vx;        // velocities
    float* vy;

    float* ax;        // accelerations
    float* ay;

    float width;      // square width
    float maxVel;     // max velocity
    float frictionRate;

    int screenW;      // screen dimensions
    int screenH;
} ParticleSystem;

// Initialize the particle system
void ParticleSystem_Init(ParticleSystem* ps, int count, int screenW, int screenH, float width);

// Free particle system memory
void ParticleSystem_Destroy(ParticleSystem* ps);

// Add a force to a single particle
void ParticleSystem_AddForce(ParticleSystem* ps, int i, float fx, float fy);

// Update all particles
void ParticleSystem_Update(ParticleSystem* ps, float dt);

// Render all particles as squares
void ParticleSystem_Render(ParticleSystem* ps, SDL_Renderer* renderer);

#endif
