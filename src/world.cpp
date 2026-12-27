#include "../includes/world.h"

#include <cstdlib>
#include <istream>
#include <ostream>
#include <string>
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

const Player& World::getPlayer() const { return player_; }

void World::nextLevel()
{
    level_++;
    const int x = player_.getX();
    const int y = player_.getY();
    GeneratedLevel lvl = LevelGenerator::generateLvl(map_.getWidth(), map_.getHeight(), x, y, level_);
    map_ = std::move(lvl.m);
    monsters_ = std::move(lvl.monsters);
    isPortalExist_ = false;
    player_.setHealth(player_.getMaxHealth());
}

void World::restart() { *this = World(map_.getWidth(), map_.getHeight()); }

void World::movePlayer(const int dx, const int dy)
{
    if (player_.isDead())
        return;

    const int newX = player_.getX() + dx;
    const int newY = player_.getY() + dy;

    if (map_.isWalkable(newX, newY) && !isOccupied(newX, newY))
    {
        player_.setX(newX);
        player_.setY(newY);

        switch (map_.getCell(newX, newY))
        {
        case Map::CellType::portal:
            nextLevel();
            return; // the monsters of a new level do not attack right away
        case Map::CellType::spike:
            player_.takeDamage(5 + static_cast<size_t>(0.1 * static_cast<double>(level_)));
            break;
        case Map::CellType::lava:
            player_.takeDamage(10 + static_cast<size_t>(0.1 * static_cast<double>(level_)));
            break;
        default:
            break;
        }
    }
    monstersAttack();
}

void World::movePlayerUp() { movePlayer(0, -1); }

void World::movePlayerDown() { movePlayer(0, 1); }

void World::movePlayerLeft() { movePlayer(-1, 0); }

void World::movePlayerRight() { movePlayer(1, 0); }

void World::playerAttack()
{
    if (player_.isDead())
        return;

    std::vector<Entity*> targets;
    targets.reserve(monsters_.size());
    for (auto& monster : monsters_)
    {
        targets.push_back(&monster);
    }
    CombatSystem::circleAttack(player_, targets);

    removeDeadMonsters();
    createPortal();
    monstersAttack();
}

void World::removeDeadMonsters()
{
    for (const auto& monster : monsters_)
    {
        if (!monster.isDead())
            continue;
        kill_count_++;
        addScore(monster.getType());
    }
    std::erase_if(monsters_, [](const Monster& monster) { return monster.isDead(); });
}

bool World::isOccupied(const int x, const int y) const
{
    if (player_.getX() == x && player_.getY() == y)
    {
        return true;
    }
    for (auto& monster : monsters_)
    {
        if (monster.getX() == x && monster.getY() == y && !monster.isDead())
        {
            return true;
        }
    }
    return false;
}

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
        break;
    case Blaze:
        score_ += 700;
        break;
    case Zombie:
        score_ += 450;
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


std::ostream& operator<<(std::ostream& os, const World& world)
{
    os << "Current_level: " << world.level_ << '\n';
    os << "Score: " << world.score_ << '\n';
    os << "Kill_count: " << world.kill_count_ << '\n';
    os << world.map_;
    os << "Player: " << world.player_ << '\n';
    os << "Monsters: " << world.monsters_.size() << '\n';
    for (const auto& monster : world.monsters_)
    {
        os << monster << '\n';
    }
    os << "Portal_exists: " << world.isPortalExist_ << '\n';
    return os;
}

std::istream& operator>>(std::istream& is, World& world)
{
    const auto expect = [&is](const char* name) -> bool
    {
        if (std::string label; is >> label && label != name)
            is.setstate(std::ios::failbit);
        return static_cast<bool>(is);
    };
    World loaded = world;
    size_t monsterCount;
    if (!expect("Current_level:") || !(is >> loaded.level_) || !expect("Score:") || !(is >> loaded.score_) ||
        !expect("Kill_count:") || !(is >> loaded.kill_count_) || !(is >> loaded.map_) || !expect("Player:") ||
        !(is >> static_cast<Entity&>(loaded.player_)) || !expect("Monsters:") || !(is >> monsterCount))
        return is;
    const auto onFloor = [&loaded](const Entity& entity) -> bool
    { return loaded.map_.isWalkable(entity.getX(), entity.getY()); };
    if (monsterCount > 100000 || !onFloor(loaded.player_))
    {
        is.setstate(std::ios::failbit);
        return is;
    }
    loaded.monsters_.clear();
    for (size_t i = 0; i < monsterCount; ++i)
    {
        Monster monster(0, 0, Goblin);
        if (!(is >> monster))
            return is;
        if (!onFloor(monster))
        {
            is.setstate(std::ios::failbit);
            return is;
        }
        loaded.monsters_.push_back(monster);
    }
    if (!expect("Portal_exists:") || !(is >> loaded.isPortalExist_))
        return is;

    world = std::move(loaded);
    return is;
}
