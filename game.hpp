#pragma once
#include <memory>
#include <vector>
#include "snake.hpp"
#include "food.hpp"
#include "utility.hpp"

class Game {
public:
    Game();

    void init();                 // resetta lo stato iniziale
    void update();               // aggiorna logica snake + cibi
    bool isOver() const { return quit; }

    // Getters per il rendering
    Snake& getSnake() { return snake; }
    std::vector<std::unique_ptr<Food>>& getFoods() { return foods; }
    const Snake& getSnake() const { return snake; }

    // ExplosiveFood* getExplosive() { return explosive.get(); }

private:
    bool quit;

    Snake snake;

    std::vector<std::unique_ptr<Food>> foods;
    // std::unique_ptr<ExplosiveFood> explosive;

    int maxSnakeLength;

    // gestione tempi
    uint64_t last_update;

    // helpers
    Cell randomEmptyCell() const;    // ora è metodo privato
    void updateFoods();
    void activateLevelFeatures();
    bool checkMapCollision();
    void checkLevelProgress();
    bool checkSnakeSelfCollision();
    void eat(std::unique_ptr<Food>& food);
    void spawnNormal();
    void spawnPoisonous();
    void spawnRotten(const Cell& cell);
    // void spawnExplosive();
};
