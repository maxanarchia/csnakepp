#pragma once
#include <vector>
#include <cstdint>
#include "utility.hpp"

enum class Direction { UP, DOWN, LEFT, RIGHT };

class Snake {
public:
    Snake();

    // inizializza/teleporta il serpente
    void spawn(const Cell& start, uint64_t now);

    // alias per compatibilità col vecchio codice
    void reset(const Cell& start) { spawn(start, 0); }

    void setDirection(Direction dir);      // cambia direzione (no reverse immediato)
    void update(uint64_t now);             // muove il serpente in base al timer

    void grow(int amount = 1);             // aumenta di N celle
    void shrink(int amount = 1);           // diminuisce di N celle

    // starvation: chiamare periodicamente (Game) con now()
    void checkStarvation(uint64_t now, uint64_t starvation_interval_ms = 5000);

    void resetEatTimer(uint64_t now) { lastEatTime = now; }

    bool checkCollision() const;           // true se colpisce se stesso
    bool isDead() const { return body.empty(); }

    const std::vector<Cell>& bodyCells() const { return body; }
    Cell head() const { return body.front(); }
    int length() const { return static_cast<int>(body.size()); }

private:
    std::vector<Cell> body;       // posizioni delle celle
    Cell oldTail;
    Direction direction;          // direzione corrente

    uint64_t lastMoveTime;        // ultimo tick movimento
    uint64_t lastEatTime;         // ultimo tick in cui ha mangiato normal food
    uint32_t updateInterval;      // ms tra i movimenti
};
