// render.cpp — compatibile SDL3
#include "render.hpp"
#include <stdexcept>
#include <string>
#include <iostream>
#include <cerrno>
#include <cstring>

static std::string err_details() {
    int e = errno;
    std::string s = "(errno=" + std::to_string(e) + ": ";
    s += (e ? std::strerror(e) : std::string("no errno"));
    s += ")";
    return s;
}

Render::Render(int width, int height, int rows_, int cols_)
    : screenWidth(width), screenHeight(height), rows(rows_), cols(cols_) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::string msg = "SDL_Init failed: ";
        msg += SDL_GetError();
        if (msg.empty()) msg += "no SDL error string";
        msg += " " + err_details();
        std::cerr << msg << std::endl;
        throw std::runtime_error(msg);
    }

    window = SDL_CreateWindow("CSnake", width, height, SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::string sdlerr = SDL_GetError();
        std::string msg = "SDL_CreateWindow failed: ";
        msg += sdlerr.empty() ? "no SDL error string" : sdlerr;
        msg += " " + err_details();
        std::cerr << msg << std::endl;
        SDL_Quit();
        throw std::runtime_error(msg);
    }

    // SDL3: signature is SDL_CreateRenderer(SDL_Window*, const char* name)
    // pass nullptr for default renderer implementation
    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        std::string sdlerr = SDL_GetError();
        std::string msg = "SDL_CreateRenderer failed: ";
        msg += sdlerr.empty() ? "no SDL error string" : sdlerr;
        msg += " " + err_details();
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
        std::cerr << msg << std::endl;
        throw std::runtime_error(msg);
    }


    cellW = screenWidth / rows;
    cellH = screenHeight / cols;
}

Render::~Render() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

void Render::clear() {
    SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
    SDL_RenderClear(renderer);
}

void Render::present() {
    SDL_RenderPresent(renderer);
}

void Render::drawSnake(const Snake& snake) {
    SDL_SetRenderDrawColor(renderer, 50, 205, 50, 255);
    for (const auto& c : snake.bodyCells()) {
        SDL_FRect rect = {
            static_cast<float>(c.x * cellW),
            static_cast<float>(c.y * cellH),
            static_cast<float>(cellW),
            static_cast<float>(cellH)
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}

void Render::drawFood(const Food& food) {
    switch (food.typeName()) {
        case FoodType::NORMAL: SDL_SetRenderDrawColor(renderer, 255,70,70,255); break;
        case FoodType::POISONOUS: SDL_SetRenderDrawColor(renderer, 180,0,255,255); break;
        case FoodType::ROTTEN: SDL_SetRenderDrawColor(renderer, 139,110,70,255); break;
        // case FoodType::EXPLOSIVE: SDL_SetRenderDrawColor(renderer, 249,182,78,255); break;
    }
    SDL_FRect rect = {
        static_cast<float>(food.position().x * cellW),
        static_cast<float>(food.position().y * cellH),
        static_cast<float>(cellW),
        static_cast<float>(cellH)
    };
    SDL_RenderFillRect(renderer, &rect);
}
