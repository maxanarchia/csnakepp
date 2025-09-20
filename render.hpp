#pragma once
#include <SDL3/SDL.h>
#include "snake.hpp"
#include "food.hpp"

class Render {
public:
    Render(int width, int height, int rows, int cols);
    ~Render();

    void clear();
    void present();

    void drawSnake(const Snake& snake);
    void drawFood(const Food& food);

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    int screenWidth;
    int screenHeight;
    int rows;
    int cols;
    int cellW;
    int cellH;
};
