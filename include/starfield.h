#pragma once
#include <vector>


struct Star {
    double x, y;
    double brightness;
};

class StarField {
public:
    StarField(int width, int height, int count);

    void update(double dx, double dy);       // рух (камера/корабель)
    void applyWarp(double factor);           // warp-ефект
    void render(void* renderer);             // SDL_Renderer*

private:
    int width, height;
    std::vector<Star> stars;

    void generate(int count);
};
