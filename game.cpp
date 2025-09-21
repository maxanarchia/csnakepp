#include "game.hpp"
#include <algorithm>
#include <random>
#include <iostream>

// costruttore
Game::Game()
    : quit(false), last_update(now()) {}

// init/reset
void Game::init() {
    quit = false;
    foods.clear();
    maxSnakeLength = 1;
    snake.spawn(centralCell(), now());
    activateLevelFeatures();
}

// update principale
void Game::update() {
    uint64_t t = now();
    
    // Debug: stampa lo stato del gioco
    // std::cout << "Snake length: " << snake.length() << std::endl;
    // std::cout << "Snake position: (" << snake.head().x << ", " << snake.head().y << ")" << std::endl;

    // Move snake
    snake.update(t);

    // Check snake starvation
    if (maxSnakeLength >= 3) {
        snake.checkStarvation(t);
    }

    // Check map collision
    if (checkMapCollision()) {
        quit = true;
        std::cout << "Game Over: Snake hit the wall!" << std::endl;
        return;
    }

    // Check snake self-collision
    if (checkSnakeSelfCollision()) {
        std::cout << "Game Over: Snake hit itself!";
        quit = true;
        return;
    }

    // Update foods and check eat
    updateFoods();

    // Update maxSnakeLength
    if (snake.length() > maxSnakeLength) {
        maxSnakeLength = snake.length();
        activateLevelFeatures();
    }

    // Check snake death by starvation
    if (snake.isDead()) {
        std::cout << "Game Over: Snake dead by starvation!";
        quit = true;
    }

    last_update = t;
}

bool Game::checkMapCollision() {
    Cell head = snake.head();
    if (head.x < 0 || head.x >= GRID_ROWS || head.y < 0 || head.y >= GRID_COLS) {
        return true;
    }
    return false;
}

// attiva le caratteristiche del livello corrente
void Game::activateLevelFeatures() {
    switch (maxSnakeLength) {
        case 1:
            spawnNormal();
            break;
        case 6:
            // Sblocca il cibo velenoso
            spawnPoisonous();
            break;
        case 10:
            spawnNormal();
            break;
        case 15:
            // Aumenta la frequenza del cibo velenoso
            spawnPoisonous();
            spawnPoisonous();
            spawnNormal();
            break;
        case 50:
            spawnPoisonous();
            spawnPoisonous();
            spawnPoisonous();
            spawnNormal();
            break;
    }
}

// spawn helpers
void Game::spawnNormal() {
    auto normal = std::make_unique<NormalFood>();
    normal->updateCell(randomEmptyCell());
    normal->activate();
    foods.push_back(std::move(normal));
}

void Game::spawnPoisonous() {
    auto poisonous = std::make_unique<PoisonousFood>();
    poisonous->activate();
    poisonous->updateCell(randomEmptyCell());
    foods.push_back(std::move(poisonous));
}

void Game::spawnRotten(const Cell& from) {
    auto rotten = std::make_unique<RottenFood>();
    rotten->activate();
    rotten->updateCell(from);
    foods.push_back(std::move(rotten));
}


// void Game::spawnExplosive() {
    // auto explosive = std::make_unique<ExplosiveFood>();
    // explosive->activate();
    // explosive->updateCell(from);
    // foods.push_back(std::move(explosive));
// }

void Game::updateFoods() {
    Cell head = snake.head();

    std::vector<Cell> rottenToSpawn;
    std::vector<std::vector<std::unique_ptr<Food>>::iterator> toErase;

    for (auto it = foods.begin(); it != foods.end(); ++it) {
        auto& food = *it;

        if (food->isActive() && head == food->position()) {
            eat(food);
        }
        if (food->isExpired()) {
            food->expire();
            if (food->typeName() == FoodType::NORMAL) {
                rottenToSpawn.push_back(food->position());
            } else if (food->typeName() == FoodType::ROTTEN) {
                toErase.push_back(it);
            }
        }
        if (food->canRespawn()) {
            food->updateCell(randomEmptyCell());
            food->activate();
        }
    }

    // spawn RottenFood dopo il loop
    for (auto& pos : rottenToSpawn) {
        spawnRotten(pos);
    }

    // rimuovi RottenFood dopo il loop
    for (auto it = toErase.rbegin(); it != toErase.rend(); ++it) {
        foods.erase(*it);
    }
}


void Game::eat(std::unique_ptr<Food>& food) {
    if (food->score() >= 0) {
        snake.grow(food->score());
        snake.eat();
    } else {
        snake.shrink(-food->score());
    }
    food->eat();
}

bool Game::checkSnakeSelfCollision() {
    if (snake.bodyCells().empty()) return false;
    Cell headCell = snake.bodyCells().front();
    
    // Controlla collisione solo con i segmenti successivi al primo
    for (size_t i = 1; i < snake.bodyCells().size(); ++i) {
        if (snake.bodyCells()[i] == headCell) {
            return true;
        }
    }
    return false;
}

Cell Game::randomEmptyCell() const {
    static thread_local std::mt19937 gen((std::random_device())());
    std::uniform_int_distribution<int> distX(0, GRID_ROWS - 1);
    std::uniform_int_distribution<int> distY(0, GRID_COLS - 1);

    while (true) {
        Cell c{ distX(gen), distY(gen) };

        // check snake
        bool occupied = false;
        for (const auto& s : snake.bodyCells()) {
            if (s == c) { occupied = true; break; }
        }
        if (occupied) continue;

        // check foods
        bool occupiedByFood = false;
        for (const auto& f : foods) {
            if (f->isActive() && f->position() == c) {
                occupiedByFood = true;
                break;
            }
        }
        if (occupiedByFood) continue;

        // se arrivi qui la cella è libera
        return c;
    }
}

