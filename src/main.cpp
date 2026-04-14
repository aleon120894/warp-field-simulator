#include <SDL2/SDL.h>
#include <cmath>
#include "warp_field.h"

const int WIDTH = 800;
const int HEIGHT = 600;


int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow("Warp Field",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT, 0);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    double shipX = WIDTH / 2.0;
    double shipY = HEIGHT / 2.0;

    double R = 50.0;
    double sigma = 0.05;
    double v_s = 1.0;

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        SDL_RenderClear(renderer);

        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {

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

        shipX += 0.2;
    }

    SDL_Quit();
    return 0;
}
