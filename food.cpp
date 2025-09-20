#include "food.hpp"
#include "utility.hpp"

// ---- Base ----
Food::Food(Cell pos)
    : cell(pos), spawn_time(now()) {}

bool Food::isExpired() const {
    return elapsed() >= static_cast<uint64_t>(lifetime());
}

uint64_t Food::elapsed() const {
    return now() - spawn_time;
}

// ---- NormalFood ----
int NormalFood::score() const { return +1; }
int NormalFood::lifetime() const { return 3000; }
int NormalFood::respawnDelay() const { return 1000; }
bool NormalFood::unique() const { return true; }
FoodType NormalFood::typeName() const { return FoodType::NORMAL; }

// ---- PoisonFood ----
int PoisonFood::score() const { return -5; }
int PoisonFood::lifetime() const { return 5000; }
int PoisonFood::respawnDelay() const { return 7000; }
bool PoisonFood::unique() const { return true; }
FoodType PoisonFood::typeName() const { return FoodType::POISON; }

// ---- RottenFood ----
int RottenFood::score() const { return -2; }
int RottenFood::lifetime() const { return 30000; }
int RottenFood::respawnDelay() const { return 0; }
bool RottenFood::unique() const { return false; }
FoodType RottenFood::typeName() const { return FoodType::ROTTEN; }
