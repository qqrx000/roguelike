#include "../includes/entities.h"

#include <iostream>


Entity::Entity(const int x, const int y) : position_x_(x), position_y_(y) {}

size_t Entity::getHealth() const { return health_; }
void Entity::setHealth(const size_t health)
{
    if (dead_)
    {
        return;
    }
    if (health == 0)
    {
        dead_ = true;
        health_ = health;
        return;
    }
    health_ = health;
}

size_t Entity::getResistance() const { return resistance_; }

void Entity::setArmor(const size_t armor)
{
    armor_ = armor;
    calcResistance();
}
size_t Entity::getArmor() const { return armor_; }

size_t Entity::getAttackRange() const { return attack_range_; }
void Entity::setAttackRange(const size_t attack_range) { attack_range_ = attack_range == 0 ? 1 : attack_range; }

int Entity::getX() const { return position_x_; }
int Entity::getY() const { return position_y_; }

void Entity::setX(const int x) { position_x_ = x; }
void Entity::setY(const int y) { position_y_ = y; }

void Entity::calcResistance()
{
    const auto resistance =
        static_cast<size_t>(0.052 * static_cast<double>(armor_) * 100 / (0.9 + 0.048 * static_cast<double>(armor_)));
    if (resistance > 100)
    {
        resistance_ = 100;
    }
    else
        resistance_ = resistance;
}

size_t Entity::getMaxHealth() const { return maxHealth_; }

void Entity::setMaxHealth(const size_t health) { maxHealth_ = health; }

void Entity::setAttack(const size_t attack) { attack_ = attack; }
size_t Entity::getAttack() const { return attack_; }

void Entity::takeDamage(const size_t damage)
{
    if (dead_)
    {
        return;
    }
    if (const auto damageTaken =
            static_cast<size_t>(static_cast<double>(damage) * (static_cast<double>(100 - resistance_) / 100));
        health_ <= damageTaken)
    {
        dead();
    }
    else
        health_ -= damageTaken;
}

void Entity::dead()
{
    health_ = 0;
    dead_ = true;
}
bool Entity::isDead() const { return dead_; }

Player::Player(const int x, const int y) : Entity(x, y)
{
    this->setHealth(100);
    this->setArmor(5);
    this->setAttack(5);
    this->setAttackRange(1);
}

Monster::Monster(const int x, const int y, const MonsterType type) : Entity(x, y), type_(type)
{
    switch (type)
    {
    case Goblin:
        this->setHealth(30);
        this->setArmor(5);
        this->setAttack(3);
        this->setAttackRange(1);
        break;
    case Skeleton:
        this->setHealth(20);
        this->setArmor(2);
        this->setAttack(2);
        this->setAttackRange(2);
        break;
    case Giant:
        this->setHealth(60);
        this->setArmor(4);
        this->setAttack(9);
        this->setAttackRange(3);
        break;
    case Zombie:
        this->setHealth(30);
        this->setArmor(1);
        this->setAttack(6);
        break;
    case Blaze:
        this->setHealth(50);
        this->setArmor(20);
        this->setAttack(3);
        this->setAttackRange(4);
        break;
    case MonsterTypeNone:
        this->dead();
        break;
    }
}

MonsterType Monster::getType() const { return type_; }


std::ostream& operator<<(std::ostream& os, const Entity& entity)
{
    return os << entity.position_x_ << ' ' << entity.position_y_ << ' ' << entity.health_ << ' ' << entity.maxHealth_
              << ' ' << entity.attack_ << ' ' << entity.armor_ << ' ' << entity.attack_range_ << ' ' << entity.dead_;
}

std::istream& operator>>(std::istream& is, Entity& entity)
{
    int x;
    int y;
    size_t health;
    size_t maxHealth;
    size_t attack;
    size_t armor;
    size_t attackRange;
    bool dead;

    if (!(is >> x >> y >> health >> maxHealth >> attack >> armor >> attackRange >> dead))
        return is;

    if (maxHealth == 0 || health > maxHealth || attackRange == 0 || dead != (health == 0))
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    entity.position_x_ = x;
    entity.position_y_ = y;
    entity.health_ = health;
    entity.maxHealth_ = maxHealth;
    entity.attack_ = attack;
    entity.armor_ = armor;
    entity.attack_range_ = attackRange;
    entity.dead_ = dead;

    entity.calcResistance();

    return is;
}

std::ostream& operator<<(std::ostream& os, const Monster& monster)
{
    return os << monster.type_ << ' ' << static_cast<const Entity&>(monster);
}

std::istream& operator>>(std::istream& is, Monster& monster)
{
    int type;
    if (!(is >> type))
        return is;
    if (type < Goblin || type > Blaze)
    {
        is.setstate(std::ios::failbit);
        return is;
    }
    Entity entity;
    if (!(is >> entity))
        return is;

    monster.type_ = static_cast<MonsterType>(type);
    static_cast<Entity&>(monster) = entity;
    return is;
}
