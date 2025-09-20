#pragma once
#include <cstdint>
#include <chrono>

inline uint64_t now() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(
        steady_clock::now().time_since_epoch()
    ).count();
}

// Grid dimensions (usa valori coerenti col tuo progetto)
constexpr int GRID_ROWS = 20;
constexpr int GRID_COLS = 20;

struct Cell {
    int x = 0;
    int y = 0;

    bool operator==(const Cell& other) const {
        return x == other.x && y == other.y;
    }
};

inline Cell centralCell() {
    return Cell{ GRID_ROWS / 2, GRID_COLS / 2 };
}
