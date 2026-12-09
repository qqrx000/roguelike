#pragma once
#include <vector>
#include "../includes//entities.h"

class CombatSystem
{
public:
    static bool attack(const Entity& attacker, Entity& defender);
    static size_t circleAttack(const Entity& attacker, const std::vector<Entity*>& defenders);
};
