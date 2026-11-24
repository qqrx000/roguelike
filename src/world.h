#pragma once
#include <stddef.h>

#include "entities.h"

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
    [[nodiscard]] size_t getWidth() const;
    [[nodiscard]] size_t getHeight() const;
private:
    Player player_;
    size_t size_x_;
    size_t size_y_;
};
