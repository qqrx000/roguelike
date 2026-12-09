#include "../includes/world.h"

#include <cstdlib>
#include <ctime>
#include <utility>
#include "../includes/map_generator.h"
#include "../includes/systems.h"

World::World() : World(MapGenerator::generateMap(180, 60)) {}

World::World(const size_t width, const size_t height) : World(MapGenerator::generateMap(width, height)) {}

World::World(GeneratedLevel level) : map_(std::move(level.m)), player_(level.startPlayerX, level.startPlayerY)
{
    size_t goblins = 3;
    size_t skeletons = 2;
    for (size_t i = 0; i < 100; ++i)
    {
        const auto x = std::rand() % 179 + 1;
        const auto y = std::rand() % 59 + 1;
        if (!isOccupied(x, y) && goblins > 0 && map_.isWalkable(x, y))
        {
            addMonster(x, y, Goblin);
            goblins--;
            continue;
        }
        if (!isOccupied(x, y) && skeletons > 0 && map_.isWalkable(x, y))
        {
            addMonster(x, y, Skeleton);
            skeletons--;
            continue;
        }
        if (skeletons == 0 && goblins == 0)
        {
            break;
        }
    }
}

Player& World::getPlayer() { return player_; }

void World::movePlayerDown()
{
    if (Player& p = getPlayer(); map_.isWalkable(p.getX(), p.getY() + 1) && !isOccupied(p.getX(), p.getY() + 1))
    {
        p.setY(p.getY() + 1);
    }
}

void World::movePlayerLeft()
{
    if (Player& p = getPlayer(); map_.isWalkable(p.getX() - 1, p.getY()) && !isOccupied(p.getX() - 1, p.getY()))
    {
        p.setX(p.getX() - 1);
    }
}

void World::movePlayerRight()
{
    if (Player& p = getPlayer(); map_.isWalkable(p.getX() + 1, p.getY()) && !isOccupied(p.getX() + 1, p.getY()))
    {
        p.setX(p.getX() + 1);
    }
}

void World::movePlayerUp()
{
    if (Player& p = getPlayer(); map_.isWalkable(p.getX(), p.getY() - 1) && !isOccupied(p.getX(), p.getY() - 1))
    {
        p.setY(p.getY() - 1);
    }
}

bool World::isOccupied(const int x, const int y) const
{
    if (player_.getX() == x && player_.getY() == y)
    {
        return true;
    }
    for (auto monster : monsters_)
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
        const auto x = rand() % map_.getWidth()-1;
        const auto y = rand() % map_.getHeight()-1;
        if (map_.getCell(x, y) == Map::CellType::floor && !isOccupied(x, y))
        {
            map_.setCell(x, y, Map::CellType::portal);
            isPortalExist_ = true;
            break;
        }
    }
}
