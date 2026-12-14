#pragma once
#include "../includes/map.h"
#include "entities.h"

struct GeneratedLevel
{
    Map m;
    std::vector<Monster> monsters;
    int startPlayerX;
    int startPlayerY;
    GeneratedLevel(const size_t width, const size_t height, const int player_x, const int player_y) :
        m(width, height), startPlayerX(player_x), startPlayerY(player_y)
    {
    }
};

class MapGenerator
{
public:
    MapGenerator() = default;
    ~MapGenerator() = default;
    static GeneratedLevel generateMap(size_t width, size_t height, int player_x, int player_y);
};
