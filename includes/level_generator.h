#pragma once
#include "../includes/map_generator.h"

class LevelGenerator
{
public:
    static bool isOccupied(int x, int y, int px, int py, const GeneratedLevel& lvl);
    static GeneratedLevel generateLvl(size_t width, size_t height, int player_x, int player_y, size_t level);
};