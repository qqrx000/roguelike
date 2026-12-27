#pragma once
#include <iosfwd>
#include <stddef.h>

class Entity
{
public:
    Entity() = default;
    Entity(int x, int y);

    void takeDamage(size_t damage);
    void setAttack(size_t attack);
    [[nodiscard]] size_t getAttack() const;
    void setHealth(size_t health);
    [[nodiscard]] size_t getMaxHealth() const;
    void setMaxHealth(size_t health);
    void calcResistance();
    [[nodiscard]] size_t getResistance() const;
    [[nodiscard]] int getX() const;
    [[nodiscard]] int getY() const;
    [[nodiscard]] size_t getHealth() const;
    void setArmor(size_t armor);
    [[nodiscard]] size_t getArmor() const;
    [[nodiscard]] size_t getAttackRange() const;
    void setAttackRange(size_t attack_range);
    void setX(int x);
    void setY(int y);
    void dead();
    [[nodiscard]] bool isDead() const;

private:
    bool dead_ = false;
    size_t maxHealth_ = 100;
    size_t health_ = 100;
    size_t attack_range_ = 1;
    size_t armor_ = 0;
    size_t resistance_ = 0;
    size_t attack_ = 5;
    int position_x_;
    int position_y_;
    friend std::ostream& operator<<(std::ostream& os, const Entity& entity);
    friend std::istream& operator>>(std::istream& is, Entity& entity);
};

class Player : public Entity
{
public:
    Player(int x, int y);
    ~Player() = default;
};

enum MonsterType
{
    Goblin,
    Skeleton,
    MonsterTypeNone,
    Zombie,
    Giant,
    Blaze
};

class Monster : public Entity
{
public:
    Monster(int x, int y, MonsterType type);
    ~Monster() = default;
    [[nodiscard]] MonsterType getType() const;
private:
    MonsterType type_;
    friend std::ostream& operator<<(std::ostream& os, const Monster& monster);
    friend std::istream& operator>>(std::istream& is, Monster& monster);
};

class Boss : public Entity
{
public:
    Boss(int x, int y);
    ~Boss() = default;
};

