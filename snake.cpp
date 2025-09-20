#include "snake.hpp"
#include <stdexcept>

Snake::Snake()
    : direction(Direction::RIGHT),
      lastMoveTime(0),
      lastEatTime(0),
      updateInterval(100)
{}

// spawn iniziale o teletrasporto
void Snake::spawn(const Cell& start, uint64_t now) {
    body.clear();
    body.push_back(start);
    direction = Direction::RIGHT;
    lastMoveTime = now;
    lastEatTime = now;
    oldTail = start;
}

void Snake::setDirection(Direction dir) {
    // impedisce di invertire la direzione immediatamente
    if ((direction == Direction::UP && dir == Direction::DOWN) ||
        (direction == Direction::DOWN && dir == Direction::UP) ||
        (direction == Direction::LEFT && dir == Direction::RIGHT) ||
        (direction == Direction::RIGHT && dir == Direction::LEFT)) {
        return;
    }
    direction = dir;
}

void Snake::update(uint64_t now) {
    if (now - lastMoveTime < updateInterval) return;
    lastMoveTime = now;

    if (body.empty()) return;

    // Salva la posizione della coda prima di muovere
    oldTail = body.back();

    // Muovi il corpo (eccetto la testa)
    for (int i = static_cast<int>(body.size()) - 1; i > 0; --i) {
        body[i] = body[i - 1];
    }

    // Muovi la testa
    switch (direction) {
        case Direction::UP:    body[0].y -= 1; break;
        case Direction::DOWN:  body[0].y += 1; break;
        case Direction::LEFT:  body[0].x -= 1; break;
        case Direction::RIGHT: body[0].x += 1; break;
    }

    // Controlla se il serpente è uscito dallo schermo e fai il wrap-around
    // if (body[0].x < 0) body[0].x = GRID_ROWS - 1;
    // if (body[0].x >= GRID_ROWS) body[0].x = 0;
    // if (body[0].y < 0) body[0].y = GRID_COLS - 1;
    // if (body[0].y >= GRID_COLS) body[0].y = 0;
}

void Snake::grow(int amount) {
    if (amount <= 0) return;
    if (body.empty()) return;
    
    // Aggiungi segmenti in una posizione leggermente diversa
    // per evitare collisioni immediate
    Cell newSegment = oldTail;
    
    for (int i = 0; i < amount; i++) {
        body.push_back(newSegment);
    }
}

void Snake::shrink(int amount) {
    if (amount <= 0) return;
    for (int i = 0; i < amount && body.size() > 0; i++) {
        body.pop_back();
    }
}

void Snake::checkStarvation(uint64_t now, uint64_t starvation_interval_ms) {
    if (now - lastEatTime >= starvation_interval_ms) {
        // Per coerenza col comportamento precedente: perde 1 unità
        if (!body.empty()) {
            shrink(1);
        }
        lastEatTime = now; // reset timer
    }
}

bool Snake::checkCollision() const {
    if (body.empty()) return false;
    Cell headCell = body.front();
    
    // Controlla collisione solo con i segmenti successivi al primo
    for (size_t i = 1; i < body.size(); ++i) {
        if (body[i] == headCell) return true;
    }
    return false;
}
