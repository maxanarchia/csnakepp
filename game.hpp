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
    void render() const;         // (stub, o delega a Render)
    bool isOver() const { return quit; }

    // Getters per il rendering
    Snake& getSnake() { return snake; }
    const Snake& getSnake() const { return snake; }

    NormalFood* getNormal() { return normal.get(); }
    PoisonFood* getPoison() { return poison.get(); }
    const std::vector<std::unique_ptr<RottenFood>>& getRottens() const { return rottens; }

private:
    bool quit;
    bool unlock_poison;

    Snake snake;

    std::unique_ptr<NormalFood> normal;
    std::unique_ptr<PoisonFood> poison;
    std::vector<std::unique_ptr<RottenFood>> rottens;

    // gestione tempi
    uint64_t last_update;

    // helpers
    Cell randomEmptyCell() const;    // ora è metodo privato
    void spawnNormal();
    void spawnPoison();
    void spawnRotten(const Cell& from);
    void despawnExpired();
    void checkCollisions();
};
