#pragma once
#include <stddef.h>
#include <vector>
#include "../includes//map.h"
#include "../includes//map_generator.h"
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
    [[nodiscard]] bool isOccupied(int x, int y) const;

    std::vector<Entity*> getMonstersEntities();
    std::vector<Monster>& getMonsters();
    [[nodiscard]] const std::vector<Monster>& getMonsters() const;
    void addMonster(int x, int y, MonsterType type);
    void monstersAttack();

    [[nodiscard]] Player& getPlayer();
    [[nodiscard]] size_t getWidth() const;
    [[nodiscard]] size_t getHeight() const;
    [[nodiscard]] const Map& getMap() const;

    [[nodiscard]] size_t getScore() const;
    [[nodiscard]] size_t getKillCount() const;

    void addScore(MonsterType type);
    void addKillCount();

    void createPortal();
private:
    explicit World(GeneratedLevel level);
    std::vector<Monster> monsters_;
    size_t score_ = 0;
    size_t kill_count_ = 0;
    size_t level_ = 0;
    Map map_;
    Player player_;
    bool isPortalExist_ = false;
};
