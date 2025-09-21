#pragma once
#include <cstdint>
#include "utility.hpp"

enum class FoodType {
    NORMAL,
    POISONOUS,
    ROTTEN,
    EXPLOSIVE
};

enum class FoodState {
    ACTIVE,
    EATEN,
    EXPIRED,
    INACTIVE
};

class Food {
public:
    Food();
    Food(Cell pos);
    virtual ~Food() = default;

    virtual int score() const = 0;
    virtual FoodType typeName() const = 0;

    void activate();
    void eat();   
    void expire();
    bool canRespawn() const;
    void updateCell(Cell cell);
    bool isActive() const;
    bool isEaten() const;
    bool isExpired() const;
    const Cell& position() const { return cell; }

protected:
    Cell cell;
    uint64_t spawn_time;
    uint64_t despawn_time;
    virtual uint64_t lifetime() const = 0;
    virtual uint64_t delayAfterEat() const = 0;
    virtual uint64_t delayAfterExpire() const = 0;
    uint64_t elapsed(uint64_t target_time) const;
    FoodState state;
};

// FOOD_NORMAL
class NormalFood : public Food {
public:
    using Food::Food;
    int score() const override;
    uint64_t lifetime() const override;
    uint64_t delayAfterEat() const override;
    uint64_t delayAfterExpire() const override;
    FoodType typeName() const override;
};

// FOOD_POISON
class PoisonousFood : public Food {
public:
    using Food::Food;
    int score() const override;
    uint64_t lifetime() const override;
    uint64_t delayAfterEat() const override;
    uint64_t delayAfterExpire() const override;
    FoodType typeName() const override;
};

// FOOD_ROTTEN
class RottenFood : public Food {
public:
    using Food::Food;
    int score() const override;
    uint64_t lifetime() const override;
    uint64_t delayAfterEat() const override;
    uint64_t delayAfterExpire() const override;
    FoodType typeName() const override;
};

// FOOD_EXPLOSIVE
// class ExplosiveFood : public Food {
// public:
//     using Food::Food;
//     int score() const override;
//     uint64_t lifetime() const override;
//     uint64_t delayAfterEat() const override;
//     uint64_t delayAfterExpire() const override;
//     FoodType typeName() const override;
// };
