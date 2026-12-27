#pragma once
#include <vector>
#include <cstddef>
#include <iosfwd>

class Map
{
    public:
        Map(size_t width, size_t height);
        ~Map() = default;
        [[nodiscard]] bool isInBounds(size_t x, size_t y) const;

        enum class CellType
        {
            floor,
            wall,
            spike,
            water,
            lava,
            portal
        };
    [[nodiscard]] CellType getCell(size_t x, size_t y) const;
    bool setCell(size_t x, size_t y, CellType cellType);
    [[nodiscard]] bool isWalkable(size_t x, size_t y) const;
    [[nodiscard]] size_t getWidth() const;
    [[nodiscard]] size_t getHeight() const;
private:
    size_t mapWidth_;
    size_t mapHeight_;
    std::vector<std::vector<CellType>> map_;

    friend std::ostream& operator<<(std::ostream& os, const Map& map);
    friend std::istream& operator>>(std::istream& is, Map& map);
};