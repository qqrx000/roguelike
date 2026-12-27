#pragma once
#include <string>
#include "world.h"

class Game
{
public:
    static bool saveGame(const World& world, const std::string& path = "save.txt");
    static bool loadGame(World& world, const std::string& path = "save.txt");
};
