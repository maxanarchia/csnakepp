#include "food.hpp"
#include "utility.hpp"

// ---- Base ----
Food::Food()
    : cell({0}), spawn_time(0), despawn_time(0), state(FoodState::INACTIVE) {}

bool Food::canRespawn() const {
    if (despawn_time == 0) return false;
    return (elapsed(despawn_time) >= delayAfterEat() && state == FoodState::EATEN) ||
           (elapsed(despawn_time) >= delayAfterExpire() && state == FoodState::EXPIRED);
}

uint64_t Food::elapsed(uint64_t target_time) const {
    return now() - target_time;
}

void Food::activate() {
    spawn_time = now();
    state = FoodState::ACTIVE;
}

void Food::expire() {
    despawn_time = now();
    state = FoodState::EXPIRED;
}

void Food::eat() {
    despawn_time = now();
    state = FoodState::EATEN;
}

bool Food::isActive() const {
    return state == FoodState::ACTIVE;
}

bool Food::isExpired() const {
    return state != FoodState::EXPIRED && elapsed(spawn_time) >= lifetime();
}

bool Food::isEaten() const {
    return state == FoodState::EATEN;
}

void Food::updateCell(Cell newCell) {
    cell = newCell;
}

// ---- NormalFood ----
int NormalFood::score() const { return +1; }
uint64_t NormalFood::lifetime() const { return 3000; }
uint64_t NormalFood::delayAfterEat() const { return 0; }
uint64_t NormalFood::delayAfterExpire() const { return 1000; }
FoodType NormalFood::typeName() const { return FoodType::NORMAL; }

// ---- PoisonousFood ----
int PoisonousFood::score() const { return -5; }
uint64_t PoisonousFood::lifetime() const { return 5000; }
uint64_t PoisonousFood::delayAfterEat() const { return 7000; }
uint64_t PoisonousFood::delayAfterExpire() const { return 7000; }
FoodType PoisonousFood::typeName() const { return FoodType::POISONOUS; }

// ---- RottenFood ----
int RottenFood::score() const { return -2; }
uint64_t RottenFood::lifetime() const { return 30000; }
uint64_t RottenFood::delayAfterEat() const { return 0; }
uint64_t RottenFood::delayAfterExpire() const { return 0; }
FoodType RottenFood::typeName() const { return FoodType::ROTTEN; }

// ---- ExplosiveFood ----
// int ExplosiveFood::score() const { return -1000; }
// uint64_t ExplosiveFood::lifetime() const { return 5000; }
// uint64_t ExplosiveFood::delayAfterEat() const { return 10000; }
// uint64_t ExplosiveFood::delayAfterExpire() const { return 10000; }
// FoodType ExplosiveFood::typeName() const { return FoodType::EXPLOSIVE; }
