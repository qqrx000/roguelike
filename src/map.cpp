#include "map.h"

Map::Map(const size_t width, const size_t height) : mapWidth_(width), mapHeight_(height)
{
    map_.assign(height, std::vector(width, CellType::floor));
}

bool Map::isInBounds(const size_t x, const size_t y) const
{
    return x < mapWidth_ && y < mapHeight_;
}

[[nodiscard]] Map::CellType Map::getCell(const size_t x, const size_t y) const
{
    if (isInBounds(x,y))
    {
        return map_[y][x];
    }
    return CellType::wall;
}
