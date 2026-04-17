#include "starfield.h"
#include <SDL2/SDL.h>
#include <cstdlib>


StarField::StarField(int w, int h, int count)
    : width(w), height(h) {
    generate(count);
}

void StarField::generate(int count) {

    stars.clear();
    for (int i = 0; i < count; i++) {
        Star s;
        s.x = rand() % width;
        s.y = rand() % height;
        s.brightness = (rand() % 100) / 100.0; // 0.0 - 1.0
        stars.push_back(s);
    }
}

void StarField::update(double dx, double dy) {

    for (auto& s : stars) {
        s.x -= dx * s.brightness;
        s.y -= dy * s.brightness;

        // wrap around
        if (s.x < 0) s.x += width;
        if (s.x >= width) s.x -= width;
        if (s.y < 0) s.y += height;
        if (s.y >= height) s.y -= height;
    }
}

void StarField::applyWarp(double factor) {

    for (auto& s : stars) {
        s.x += (s.x - width / 2) * factor;
        s.y += (s.y - height / 2) * factor;
    }
}

void StarField::render(void* rend) {
    
    SDL_Renderer* renderer = static_cast<SDL_Renderer*>(rend);

    for (auto& s : stars) {
        Uint8 c = (Uint8)(255 * s.brightness);
        SDL_SetRenderDrawColor(renderer, c, c, c, 255);
        SDL_RenderDrawPoint(renderer, (int)s.x, (int)s.y);
    }
}
