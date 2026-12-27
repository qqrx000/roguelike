#pragma once
#include <cstddef>
#include <iosfwd>
#include <vector>
#include "../includes/map.h"
#include "../includes/map_generator.h"
#include "entities.h"

class World
{
public:
    World();
    ~World() = default;
    explicit World(size_t width, size_t height);

    // Each of these is one game turn: the player acts, then the monsters answer.
    // They do nothing once the player is dead.
    void movePlayerUp();
    void movePlayerDown();
    void movePlayerLeft();
    void movePlayerRight();
    void playerAttack();

    void restart();
    void addMonster(int x, int y, MonsterType type);

    [[nodiscard]] bool isOccupied(int x, int y) const;
    [[nodiscard]] const std::vector<Monster>& getMonsters() const;
    [[nodiscard]] const Player& getPlayer() const;
    [[nodiscard]] size_t getWidth() const;
    [[nodiscard]] size_t getHeight() const;
    [[nodiscard]] const Map& getMap() const;
    [[nodiscard]] size_t getScore() const;
    [[nodiscard]] size_t getKillCount() const;
    [[nodiscard]] size_t getLevel() const;

    friend std::ostream& operator<<(std::ostream& os, const World& world);
    // On failure sets failbit and leaves the world unchanged.
    friend std::istream& operator>>(std::istream& is, World& world);

private:
    explicit World(GeneratedLevel level);

    void movePlayer(int dx, int dy);
    void monstersAttack();
    void removeDeadMonsters();
    void addScore(MonsterType type);
    void createPortal();
    void nextLevel();

    Map map_;
    Player player_;
    std::vector<Monster> monsters_;
    size_t score_ = 0;
    size_t kill_count_ = 0;
    size_t level_ = 1;
    bool isPortalExist_ = false;
};
