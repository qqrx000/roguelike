#include "entities.h"

Player::Player() {}

size_t Player::getHealth() const {
  return health_;
}

size_t Player::getArmor() const {
  return armor_;
}

int Player::getPlayerX() const { return player_position_x_; }
int Player::getPlayerY() const { return player_position_y_; }

void Player::setPlayerX(const size_t x)
{
    player_position_x_ = x;
}
void Player::setPlayerY(const size_t y)
{
    player_position_y_ = y;
}