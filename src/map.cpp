#include "../includes/map.h"

#include <stdexcept>

Map::Map(const size_t width, const size_t height) : mapWidth_(width), mapHeight_(height)
{
    if (mapWidth_ == 0 || mapHeight_ == 0)
    {
        throw std::invalid_argument("Map size must be greater than zero");
    }
    map_.assign(height, std::vector(width, CellType::floor));
}

bool Map::isInBounds(const size_t x, const size_t y) const { return x < mapWidth_ && y < mapHeight_; }

[[nodiscard]] Map::CellType Map::getCell(const size_t x, const size_t y) const
{
    if (isInBounds(x, y))
    {
        return map_[y][x];
    }
    return CellType::wall;
}

bool Map::setCell(const size_t x, const size_t y, const CellType cellType)
{
    if (isInBounds(x, y))
    {
        map_[y][x] = cellType;
        return true;
    }
    return false;
}

bool Map::isWalkable(const size_t x, const size_t y) const
{
    if (isInBounds(x, y))
    {
        if (map_[y][x] != CellType::wall)
        {
            return true;
        }
        return false;
    }
    return false;
}

size_t Map::getWidth() const { return mapWidth_; }
size_t Map::getHeight() const { return mapHeight_; }
