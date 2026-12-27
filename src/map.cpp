#include "../includes/map.h"

#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>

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

std::ostream& operator<<(std::ostream& os, const Map& map)
{
    os << "Map_size: " << map.mapWidth_ << 'x' << map.mapHeight_ << '\n';
    os << "Map:\n";
    for (const auto& row : map.map_)
    {
        for (const auto cell : row)
        {
            os << static_cast<int>(cell) << ' ';
        }
        os << '\n';
    }
    return os;
}

std::istream& operator>>(std::istream& is, Map& map)
{
    std::size_t width;
    std::size_t height;
    char separator;

    if (std::string label; !(is >> label) || label != "Map_size:" || !(is >> width >> separator >> height) || separator != 'x' ||
        width == 0 || height == 0 || width > 1000 || height > 1000 || !(is >> label) || label != "Map:")
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    Map loaded(width, height);
    for (std::size_t y = 0; y < height; ++y)
    {
        for (std::size_t x = 0; x < width; ++x)
        {
            int cell;
            if (!(is >> cell) || cell < 0 || cell > static_cast<int>(Map::CellType::portal))
            {
                is.setstate(std::ios::failbit);
                return is;
            }
            loaded.setCell(x, y, static_cast<Map::CellType>(cell));
        }
    }
    map = std::move(loaded);
    return is;
}
