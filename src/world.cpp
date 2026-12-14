#include "../includes/world.h"

#include <cstdlib>
#include <utility>
#include "../includes/level_generator.h"
#include "../includes/map_generator.h"
#include "../includes/systems.h"

World::World() : World(LevelGenerator::generateLvl(180, 60, 1, 1, 1)) {}

World::World(const size_t width, const size_t height) : World(LevelGenerator::generateLvl(width, height, 1, 1, 1)) {}

World::World(GeneratedLevel level) :
    map_(std::move(level.m)), player_(level.startPlayerX, level.startPlayerY), monsters_(std::move(level.monsters))
{
}

Player& World::getPlayer() { return player_; }

void World::nextLevel()
{
    level_++;
    const int x = player_.getX();
    const int y = player_.getY();
    GeneratedLevel lvl = LevelGenerator::generateLvl(map_.getWidth(), map_.getHeight(), x, y, level_);
    map_ = lvl.m;
    monsters_ = std::move(lvl.monsters);
    isPortalExist_ = false;
    player_.setHealth(player_.getMaxHealth());
}

bool World::moveEntity(Entity& entity, const int newX, const int newY)
{
    bool isEntityPlayer = false;
    if (&player_ == &entity)
    {
        isEntityPlayer = true;
    }
    if (map_.isWalkable(newX, newY) && !isOccupied(newX, newY))
    {
        entity.setX(newX);
        entity.setY(newY);
        if (map_.getCell(newX, newY) == Map::CellType::portal && isEntityPlayer)
        {
            nextLevel();
            return true;
        }
        if (map_.getCell(newX, newY) == Map::CellType::spike)
        {
            entity.takeDamage(5 + static_cast<size_t>(0.1 * static_cast<double>(level_)));
        }
        if (map_.getCell(newX, newY) == Map::CellType::lava)
        {
            entity.takeDamage(10 + static_cast<size_t>(0.1 * static_cast<double>(level_)));
        }
        // if (map_.getCell(newX, newY) == Map::CellType::water)
        // {
        //     //timer 20 sec, after that take damage
        // }
        return true;
    }
    return false;
}

void World::movePlayerDown() { moveEntity(player_, player_.getX(), player_.getY() + 1); }

void World::movePlayerLeft() { moveEntity(player_, player_.getX() - 1, player_.getY()); }

void World::movePlayerRight() { moveEntity(player_, player_.getX() + 1, player_.getY()); }

void World::movePlayerUp() { moveEntity(player_, player_.getX(), player_.getY() - 1); }

bool World::isOccupied(const int x, const int y) const
{
    if (player_.getX() == x && player_.getY() == y)
    {
        return true;
    }
    for (auto& monster : monsters_)
    {
        if (monster.getX() == x && monster.getY() == y)
        {
            return true;
        }
    }
    return false;
}

std::vector<Entity*> World::getMonstersEntities()
{
    std::vector<Entity*> entities;
    for (auto& monster : monsters_)
    {
        entities.push_back(&monster);
    }
    return entities;
}

std::vector<Monster>& World::getMonsters() { return monsters_; }

const std::vector<Monster>& World::getMonsters() const { return monsters_; }

void World::addMonster(int x, int y, MonsterType type)
{
    if (!map_.isWalkable(x, y) || isOccupied(x, y))
        return;
    monsters_.emplace_back(x, y, type);
}

void World::monstersAttack()
{
    for (const auto& monster : monsters_)
    {
        if (monster.isDead())
            continue;
        CombatSystem::attack(monster, player_);
    }
}

[[nodiscard]] size_t World::getWidth() const { return map_.getWidth(); }

[[nodiscard]] size_t World::getHeight() const { return map_.getHeight(); }

const Map& World::getMap() const { return map_; }

size_t World::getScore() const { return score_; }
size_t World::getKillCount() const { return kill_count_; }

void World::addKillCount() { kill_count_++; }
void World::addScore(const MonsterType type)
{
    switch (type)
    {
    case Goblin:
        score_ += 400;
        break;
    case Skeleton:
        score_ += 300;
        break;
    case Giant:
        score_ += 500;
    case Blaze:
        score_ += 700;
    case Zombie:
        score_ += 450;
    case MonsterTypeNone:
        score_ += 0;
        break;
    }
}

void World::createPortal()
{
    if (isPortalExist_)
    {
        return;
    }
    for (auto& monster : monsters_)
    {
        if (!monster.isDead())
            return;
    }

    for (size_t i = 0; i < 1000; ++i)
    {
        const int x = static_cast<int>(rand() % (map_.getWidth() - 1));
        const int y = static_cast<int>(rand() % (map_.getHeight() - 1));
        if (map_.getCell(x, y) == Map::CellType::floor && !isOccupied(x, y))
        {
            map_.setCell(x, y, Map::CellType::portal);
            isPortalExist_ = true;
            break;
        }
    }
}

size_t World::getLevel() const { return level_; }
