#include "../includes/game.h"

#include <fstream>

bool Game::saveGame(const World& world, const std::string& path)
{
    std::ofstream file(path);
    file << world;
    file.flush();
    return static_cast<bool>(file);
}

bool Game::loadGame(World& world, const std::string& path)
{
    std::ifstream file(path);
    return file && file >> world;
}
