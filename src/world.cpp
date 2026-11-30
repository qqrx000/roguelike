#include "world.h"

#include <ftxui/component/event.hpp>

World::World() : map_(100, 50) {}

World::World(const size_t width, const size_t height) : map_(width, height) {}

Player& World::getPlayer() { return player_; }

void World::movePlayerDown()
{
    if (Player& p = getPlayer(); map_.isWalkable(p.getPlayerX(), p.getPlayerY()+1))
    {
        p.setPlayerY(p.getPlayerY() + 1);
    }
}

void World::movePlayerLeft()
{
    if (Player& p = getPlayer(); map_.isWalkable(p.getPlayerX()-1, p.getPlayerY()))
    {
        p.setPlayerY(p.getPlayerX() - 1);
    }
}

void World::movePlayerRight()
{
    if (Player& p = getPlayer(); map_.isWalkable(p.getPlayerX()+1, p.getPlayerY()))
    {
        p.setPlayerY(p.getPlayerX() + 1);
    }
}

void World::movePlayerUp()
{
    if (Player& p = getPlayer(); map_.isWalkable(p.getPlayerX(), p.getPlayerY()-1))
    {
        p.setPlayerY(p.getPlayerY() - 1);
    }
}
