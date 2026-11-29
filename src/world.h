#pragma once
#include <stddef.h>

#include "entities.h"
#include "map.h"

class World
{
public:
    Map map;
    World();
    ~World() = default;
    explicit World(size_t width, size_t height);

    void movePlayerUp();
    void movePlayerDown();
    void movePlayerLeft();
    void movePlayerRight();

    [[nodiscard]] Player& getPlayer() ;
    [[nodiscard]] size_t getWidth() const;
    [[nodiscard]] size_t getHeight() const;
private:
    Player player_;
};
