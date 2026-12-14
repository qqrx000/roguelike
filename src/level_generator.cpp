#include "../includes/level_generator.h"
#include <random>
#include "../includes/world.h"

bool LevelGenerator::isOccupied(const int x, const int y, const int px, const int py, const GeneratedLevel& lvl)
{
    if (x == px && y == py)
    {
        return true;
    }
    for (const auto& monster : lvl.monsters)
    {
        if (monster.getX() == x && monster.getY() == y)
        {
            return true;
        }
    }
    return false;
}

GeneratedLevel LevelGenerator::generateLvl(const size_t width, const size_t height, const int player_x,
                                           const int player_y, const size_t level)
{
    GeneratedLevel lvl = MapGenerator::generateMap(width, height, player_x, player_y);
    size_t goblin_count, skeleton_count, giant_count, blaze_count, zombie_count;
    std::mt19937 rng(std::random_device{}());

    if (width <= 2 || height <= 2)
        return lvl;

    std::uniform_int_distribution x_dist(1, static_cast<int>(width) - 2);
    std::uniform_int_distribution y_dist(1, static_cast<int>(height) - 2);
    if (level <= 3)
    {
        goblin_count = level * 1;
        skeleton_count = level * 3;
        giant_count = 0;
        blaze_count = 0;
        zombie_count = 0;
    }
    else if (level <= 6)
    {
        goblin_count = level * 3;
        skeleton_count = level * 1;
        giant_count = level * 1;
        blaze_count = 0;
        zombie_count = 0;
    }
    else if (level <= 9)
    {
        goblin_count = 0;
        skeleton_count = 0;
        giant_count = level * 3;
        blaze_count = level * 1;
        zombie_count = level * 2;
    }
    else
    {
        goblin_count = level * 1;
        skeleton_count = level * 2;
        giant_count = level * 4;
        blaze_count = level * 2;
        zombie_count = level * 3;
    }
    size_t attempts = 0;
    constexpr size_t max_attempts = 1000;

    while (attempts < max_attempts &&
           (goblin_count > 0 || skeleton_count > 0 || giant_count > 0 || blaze_count > 0 || zombie_count > 0))
    {
        ++attempts;

        const int x = x_dist(rng);
        const int y = y_dist(rng);

        if (isOccupied(x, y, player_x, player_y, lvl) || !lvl.m.isWalkable(x, y))
            continue;

        if (goblin_count > 0)
        {
            lvl.monsters.emplace_back(x, y, Goblin);
            --goblin_count;
        }
        else if (skeleton_count > 0)
        {
            lvl.monsters.emplace_back(x, y, Skeleton);
            --skeleton_count;
        }
        else if (giant_count > 0)
        {
            lvl.monsters.emplace_back(x, y, Giant);
            --giant_count;
        }
        else if (blaze_count > 0)
        {
            lvl.monsters.emplace_back(x, y, Blaze);
            --blaze_count;
        }
        else if (zombie_count > 0)
        {
            lvl.monsters.emplace_back(x, y, Zombie);
            --zombie_count;
        }
    }
    return lvl;
}
