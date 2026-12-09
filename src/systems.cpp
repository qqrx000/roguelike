#include "../includes/systems.h"

bool CombatSystem::attack(const Entity& attacker, Entity& defender)
{
    if (defender.isDead() || attacker.isDead())
    {
        return false;
    }
    const auto distance = (defender.getX() - attacker.getX()) * (defender.getX() - attacker.getX()) +
        (defender.getY() - attacker.getY()) * (defender.getY() - attacker.getY());
    if (distance <= attacker.getAttackRange() * attacker.getAttackRange())
    {
        const size_t attack = attacker.getAttack();
        defender.takeDamage(attack);
        return true;
    }
    return false;
}

size_t CombatSystem::circleAttack(const Entity& attacker, const std::vector<Entity*>& defenders)
{
    size_t countAttacked = 0;
    for (const auto defender : defenders)
    {
        if (!defender)
            continue;
        if (attack(attacker, *defender))
            countAttacked++;
    }
    return countAttacked;
}
