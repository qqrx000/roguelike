#pragma once
#include <stddef.h>

#include "entities.h"
#include "map.h"

class World
{
public:
    World();
    ~World() = default;
    explicit World(size_t width, size_t height);

    void movePlayerUp();
    void movePlayerDown();
    void movePlayerLeft();
    void movePlayerRight();

    [[nodiscard]] Player& getPlayer() ;
private:
    Map map_;
    Player player_;
};
