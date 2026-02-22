#include "particle.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>

#define WIDTH 1200
#define HEIGHT 600

// struct Particle {
//     int x;
//     int
// };

void DrawCircle(SDL_Renderer *renderer, int centerX, int centerY, int radius) {
    for (int w = -radius; w <= radius; w++) {
        for (int h = -radius; h <= radius; h++) {
            if (w * w + h * h <= radius * radius) {
                SDL_RenderDrawPoint(renderer, centerX + w, centerY + h);
            }
        }
    }
}

void DrawRect(SDL_Renderer *r, int x, int y, int w, int h) {
    for (int i = x; i <= x + w; i++) {
        for (int j = y; j <= y + h; j++) {
            SDL_RenderDrawPoint(r, i, j);
        }
    }
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Particles", SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT,
                                          SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    int running = 1;
    SDL_Event e;

    int width = 1;
    SDL_Rect rect = {100, 100, width, width};

    ParticleSystem ps;
    ParticleSystem_Init(&ps, 1001, WIDTH, HEIGHT, 1.0f);

    float dt = 0.016f;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            }
            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_q) {
                    running = 0;
                }
            }
        }

        for (int i = 0; i < ps.count; i++) {
            // ParticleSystem_AddForce(&ps, i, 0, 50.0f);
        }
		ParticleSystem_Update(&ps, dt);

        // clear screen to black
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        // SDL_RenderDrawRect(renderer, &rect);
		ParticleSystem_Render(&ps, renderer);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
