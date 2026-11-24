#include "world.h"

World::World() : size_x_(200), size_y_(60) {} //change when map is ready

World::World(const size_t width, const size_t height) : size_x_(width), size_y_(height)
{
    if (width <= 0 || height <= 0)
    {
        // throw error to log
        return;
    }

}
size_t World::getWidth() const { return size_x_; }

size_t World::getHeight() const { return size_y_; }

Player& World::getPlayer() { return player_; }

void World::movePlayerDown()
{
    Player& p = getPlayer();
    if (const size_t y = p.getPlayerY(); y < 58) //change when map is ready
    {
        p.setPlayerY(y+1);
    }
}

void World::movePlayerLeft()
{
    Player& p = getPlayer();
    if (const size_t x = p.getPlayerX(); x > 1)//change when map is ready
    {
        p.setPlayerX(x-1);
    }
}

void World::movePlayerRight()
{
    Player& p = getPlayer();
    if (const size_t x = p.getPlayerX(); x < 198)//change when map is ready
    {
        p.setPlayerX(x+1);
    }
}

void World::movePlayerUp()
{
    Player& p = getPlayer();
    if (const size_t y = p.getPlayerY(); y > 1)//change when map is ready
    {
        p.setPlayerY(y-1);
    }
}