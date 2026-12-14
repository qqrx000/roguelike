#include "../includes/map_generator.h"

GeneratedLevel MapGenerator::generateMap(const size_t width, const size_t height, const int player_x, const int player_y)
{
    GeneratedLevel level(width, height, player_x, player_y);
    bool isPlayerStanding = false;
    for (size_t x = 0; x < width; ++x)
    {
        for (size_t y = 0; y < height; ++y)
        {
            level.m.setCell(x, y, Map::CellType::floor);
            if (y == 0 || y == height - 1 || x == 0 || x == width - 1)
            {
                level.m.setCell(x, y, Map::CellType::wall);
            }
            if (!isPlayerStanding && level.m.getCell(x, y) == Map::CellType::floor)
            {
                level.startPlayerX = static_cast<int>(x);
                level.startPlayerY = static_cast<int>(y);
                isPlayerStanding = true;
            }
        }
    }
    return level;
}
