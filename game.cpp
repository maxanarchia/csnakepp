#include "game.hpp"
#include <algorithm>
#include <random>
#include <iostream>

// costruttore
Game::Game()
    : quit(false), unlock_poison(false), last_update(now()) {}

// init/reset
void Game::init() {
    quit = false;
    unlock_poison = false;
    rottens.clear();
    normal.reset();
    poison.reset();

    snake.spawn(centralCell(), now());
    spawnNormal();
}

// update principale
void Game::update() {
    uint64_t t = now();
    
    // Debug: stampa lo stato del gioco
    // std::cout << "Snake length: " << snake.length() << std::endl;
    // std::cout << "Snake position: (" << snake.head().x << ", " << snake.head().y << ")" << std::endl;

    // muovi snake
    snake.update(t);

    // Controlla se il serpente è uscito dai confini della griglia
    Cell head = snake.head();
    if (head.x < 0 || head.x >= GRID_ROWS || head.y < 0 || head.y >= GRID_COLS) {
        quit = true;
        std::cout << "Game Over: Snake hit the wall!" << std::endl;
        return;
    }

    // starvation
    snake.checkStarvation(t);

    // gestisci cibi scaduti / respawn
    despawnExpired();

    // collisioni snake <-> food
    checkCollisions();

    // controlla morte (collisione con sé o lunghezza 0)
    if (snake.isDead() || snake.checkCollision()) {
        quit = true;
    }

    last_update = t;
}

// semplice render testuale (opzionale)
void Game::render() const {
    std::cout << "Snake length=" << snake.length() << "\n";
    if (normal) std::cout << "Normal at (" << normal->position().x << "," << normal->position().y << ")\n";
    if (poison) std::cout << "Poison at (" << poison->position().x << "," << poison->position().y << ")\n";
    for (const auto& r : rottens) {
        std::cout << "Rotten at (" << r->position().x << "," << r->position().y << ")\n";
    }
}

// spawn helpers
void Game::spawnNormal() {
    normal = std::make_unique<NormalFood>(randomEmptyCell());
}

void Game::spawnPoison() {
    poison = std::make_unique<PoisonFood>(randomEmptyCell());
}

void Game::spawnRotten(const Cell& from) {
    rottens.push_back(std::make_unique<RottenFood>(from));
}

// rimuove/trasforma cibi scaduti
void Game::despawnExpired() {
    uint64_t t = now();

    // Normal -> diventa rotten (se scaduto) e respawn normal immediato
    if (normal && normal->isExpired()) {
        spawnRotten(normal->position());
        normal.reset();
        spawnNormal();
    }

    // Poison: se scaduto, lo rimuoviamo (il meccanismo di respawn può essere gestito altrove)
    if (poison && poison->isExpired()) {
        poison.reset();
    }

    // Rottens scaduti: rimuovi
    rottens.erase(
        std::remove_if(
            rottens.begin(), rottens.end(),
            [](const std::unique_ptr<RottenFood>& f) {
                return f->isExpired();
            }
        ),
        rottens.end()
    );

}

// collisioni e applicazione effetti
void Game::checkCollisions() {
    Cell head = snake.head();
    uint64_t t = now();

    // Normal
    if (normal && head == normal->position()) {
        std::cout << "Snake ate normal food! Length before: " << snake.length() << std::endl;
        int s = normal->score();
        if (s > 0) snake.grow(s); else snake.shrink(-s);
        snake.resetEatTimer(t);
        std::cout << "Length after: " << snake.length() << std::endl;

        // unlock poison se arriva a 6
        if (!unlock_poison && snake.length() >= 6) {
            unlock_poison = true;
            spawnPoison();
        }

        // rimuovi normal e spawn nuovo normal
        normal.reset();
        spawnNormal();
        return;
    }

    // Poison
    if (poison && head == poison->position()) {
        int s = poison->score();
        if (s > 0) snake.grow(s); else snake.shrink(-s);
        poison.reset();
        return;
    }

    // Rotten (potrebbero essercene più)
    for (auto it = rottens.begin(); it != rottens.end();) {
        if (head == (*it)->position()) {
            int s = (*it)->score();
            if (s > 0) snake.grow(s); else snake.shrink(-s);
            it = rottens.erase(it);
            return;
        } else ++it;
    }
}

// sceglie una cella libera in modo sicuro (evita loop infiniti)
Cell Game::randomEmptyCell() const {
    std::vector<Cell> freeCells;
    freeCells.reserve(GRID_ROWS * GRID_COLS);

    for (int x = 0; x < GRID_ROWS; ++x) {
        for (int y = 0; y < GRID_COLS; ++y) {
            Cell c{ x, y };

            // check snake
            bool occupied = false;
            for (const auto& s : snake.bodyCells()) {
                if (s == c) { occupied = true; break; }
            }
            if (occupied) continue;

            // normal
            if (normal && normal->position() == c) continue;
            // poison
            if (poison && poison->position() == c) continue;
            // rottens
            bool found_rotten = false;
            for (const auto& r : rottens) {
                if (r->position() == c) { found_rotten = true; break; }
            }
            if (found_rotten) continue;

            freeCells.push_back(c);
        }
    }

    if (freeCells.empty()) return centralCell();

    static thread_local std::mt19937 gen((std::random_device())());
    std::uniform_int_distribution<size_t> dist(0, freeCells.size() - 1);
    return freeCells[dist(gen)];
}
