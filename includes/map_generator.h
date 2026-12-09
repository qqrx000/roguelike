#pragma once
#include "../includes/map.h"

struct GeneratedLevel
{
    Map m;
    int startPlayerX;
    int startPlayerY;
    GeneratedLevel(const size_t width, const size_t height) : m(width,height), startPlayerX(0), startPlayerY(0){}
};

class MapGenerator
{
public:
    MapGenerator() = default;
    ~MapGenerator() = default;
    static GeneratedLevel generateMap(size_t width, size_t height);
};