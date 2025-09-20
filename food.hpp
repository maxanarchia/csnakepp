#pragma once
#include <cstdint>
#include "utility.hpp"

enum class FoodType {
    NORMAL,
    POISON,
    ROTTEN
};

class Food {
public:
    Food(Cell pos);
    virtual ~Food() = default;

    virtual int score() const = 0;
    virtual int lifetime() const = 0;
    virtual int respawnDelay() const = 0;
    virtual bool unique() const = 0;
    virtual FoodType typeName() const = 0;

    bool isExpired() const;
    const Cell& position() const { return cell; }

protected:
    Cell cell;
    uint64_t spawn_time;

    uint64_t elapsed() const;
};

// FOOD_NORMAL
class NormalFood : public Food {
public:
    using Food::Food;
    int score() const override;
    int lifetime() const override;
    int respawnDelay() const override;
    bool unique() const override;
    FoodType typeName() const override;
};

// FOOD_POISON
class PoisonFood : public Food {
public:
    using Food::Food;
    int score() const override;
    int lifetime() const override;
    int respawnDelay() const override;
    bool unique() const override;
    FoodType typeName() const override;
};

// FOOD_ROTTEN
class RottenFood : public Food {
public:
    using Food::Food;
    int score() const override;
    int lifetime() const override;
    int respawnDelay() const override;
    bool unique() const override;
    FoodType typeName() const override;
};
