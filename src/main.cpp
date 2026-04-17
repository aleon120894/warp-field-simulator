#include <SDL2/SDL.h>
#include <cmath>
#include "warp_field.h"
#include "starfield.h"

const int WIDTH = 800;
const int HEIGHT = 600;

int main() {

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow("Warp Field",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT, 0);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // ⭐ Star field
    StarField stars(WIDTH, HEIGHT, 1000);

    // 🚀 Ship
    double shipX = WIDTH / 2.0;
    double shipY = HEIGHT / 2.0;

    double velocityX = 0.0;
    double velocityY = 0.0;
    double speed = 2.0;

    // 🌌 Warp params
    double R = 50.0;
    double sigma = 0.05;
    double v_s = 1.0;

    bool running = true;
    SDL_Event event;

    bool warpActive = false;

    double baseWarp = 1.0;
    double boostWarp = 4.0;

    double baseRadius = 50.0;
    double boostRadius = 80.0;

    while (running) {

        // 1. INPUT
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;
        }

        const Uint8* keystate = SDL_GetKeyboardState(NULL);

        velocityX = 0;
        velocityY = 0;

        if (keystate[SDL_SCANCODE_W]) velocityY = -speed;
        if (keystate[SDL_SCANCODE_S]) velocityY =  speed;
        if (keystate[SDL_SCANCODE_A]) velocityX = -speed;
        if (keystate[SDL_SCANCODE_D]) velocityX =  speed;

        if (keystate[SDL_SCANCODE_SPACE]) {
            warpActive = true;
        } else {
            warpActive = false;
        }

        // 2. UPDATE
        shipX += velocityX;
        shipY += velocityY;

        // screen bounds
        if (shipX < 0) shipX = 0;
        if (shipX > WIDTH) shipX = WIDTH;
        if (shipY < 0) shipY = 0;
        if (shipY > HEIGHT) shipY = HEIGHT;

        // ⭐ stars move (parallax)
        stars.update(velocityX, velocityY);

        if (warpActive) {
            v_s = boostWarp;
            R = boostRadius;
        } else {
                v_s = baseWarp;
                R = baseRadius;
            }

        // 3. RENDER
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // ⭐ Background (stars)
        stars.render(renderer);

        // 🌌 warp field
        for (int x = 0; x < WIDTH; x += 2) {
            for (int y = 0; y < HEIGHT; y += 2) {

                double dx = x - shipX;
                double dy = y - shipY;
                double r = sqrt(dx*dx + dy*dy);

                double val = warpVelocity(r, v_s, R, sigma);

                Uint8 red = (Uint8)(255 * val);
                Uint8 blue = (Uint8)(255 * (1.0 - val));

                SDL_SetRenderDrawColor(renderer, red, 0, blue, 255);
                SDL_RenderDrawPoint(renderer, x, y);
            }
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
