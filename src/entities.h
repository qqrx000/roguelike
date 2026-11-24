#pragma once
#include <stddef.h>

class Player
{
public:
    Player();
    ~Player() = default;

    size_t getHealth() const;
    size_t getArmor() const;
    void dead();
    [[nodiscard]] size_t getPlayerX() const;
    [[nodiscard]] size_t getPlayerY() const;
    void setPlayerX(size_t x);
    void setPlayerY(size_t y);

private:
    size_t health_ = 100;
    size_t armor_ = 0;
    size_t attack_ = 5;
    size_t player_position_x_ = 100;
    size_t player_position_y_ = 30;
};
