#include <gtest/gtest.h>

#include <cstdio>
#include <sstream>
#include <string>

#include "../includes/game.h"
#include "../includes/systems.h"
#include "../includes/world.h"

namespace
{
    std::string makeSave(const std::string& monsters, const size_t count, const int cellAt21 = 0,
                         const int playerHealth = 100)
    {
        std::ostringstream os;
        os << "Current_level: 1\nScore: 0\nKill_count: 0\nMap_size: 6x5\nMap:\n"
           << "1 1 1 1 1 1\n"
           << "1 0 " << cellAt21 << " 0 0 1\n"
           << "1 0 0 0 0 1\n"
           << "1 0 0 0 0 1\n"
           << "1 1 1 1 1 1\n"
           << "Player: 1 1 " << playerHealth << " 100 5 5 1 0\n"
           << "Monsters: " << count << '\n'
           << monsters << "Portal_exists: " << (cellAt21 == 5) << '\n';
        return os.str();
    }

    World makeWorld(const std::string& save)
    {
        World world(6, 5);
        std::istringstream is(save);
        is >> world;
        EXPECT_FALSE(is.fail()) << "bad test data";
        return world;
    }

    std::string dump(const World& world)
    {
        std::ostringstream os;
        os << world;
        return os.str();
    }

    size_t countPortals(const World& world)
    {
        size_t count = 0;
        for (size_t y = 0; y < world.getHeight(); ++y)
            for (size_t x = 0; x < world.getWidth(); ++x)
                count += world.getMap().getCell(x, y) == Map::CellType::portal;
        return count;
    }
}


TEST(Combat, HitsOnlyTargetsInRange)
{
    const Player player(1, 1);
    Monster near(2, 1, Goblin);
    Monster far(3, 1, Goblin);

    EXPECT_TRUE(CombatSystem::attack(player, near));
    EXPECT_FALSE(CombatSystem::attack(player, far));
    EXPECT_EQ(near.getHealth(), 27u); // 5 damage reduced by 22% resistance
    EXPECT_EQ(far.getHealth(), 30u);
}

TEST(Combat, LethalDamageKills)
{
    Monster goblin(1, 1, Goblin);
    goblin.takeDamage(1000);
    EXPECT_TRUE(goblin.isDead());
    EXPECT_EQ(goblin.getHealth(), 0u);
}

TEST(Combat, MonsterAnswersAfterPlayerTurn)
{
    World world = makeWorld(makeSave("0 2 1 30 100 3 0 1 0\n", 1));
    world.playerAttack();
    EXPECT_LT(world.getPlayer().getHealth(), 100u);
    EXPECT_EQ(world.getMonsters().at(0).getHealth(), 25u);
}

TEST(Combat, DeadPlayerCannotAct)
{
    World world = makeWorld(makeSave("0 2 1 30 100 3 0 1 0\n", 1, 0, 1));
    world.playerAttack();
    ASSERT_TRUE(world.getPlayer().isDead());

    const std::string before = dump(world);
    world.playerAttack();
    world.movePlayerDown();
    EXPECT_EQ(dump(world), before);
}


TEST(Movement, MovesInAllDirections)
{
    World world = makeWorld(makeSave("", 0));
    world.movePlayerRight();
    world.movePlayerDown();
    EXPECT_EQ(world.getPlayer().getX(), 2);
    EXPECT_EQ(world.getPlayer().getY(), 2);
    world.movePlayerLeft();
    world.movePlayerUp();
    EXPECT_EQ(world.getPlayer().getX(), 1);
    EXPECT_EQ(world.getPlayer().getY(), 1);
}

TEST(Movement, WallsAndMonstersBlock)
{
    World world = makeWorld(makeSave("0 2 1 30 100 0 0 1 0\n", 1));
    world.movePlayerUp();
    world.movePlayerRight();
    EXPECT_EQ(world.getPlayer().getX(), 1);
    EXPECT_EQ(world.getPlayer().getY(), 1);
}

TEST(Movement, SpikesAndLavaHurt)
{
    World spikes = makeWorld(makeSave("", 0, static_cast<int>(Map::CellType::spike)));
    spikes.movePlayerRight();
    World lava = makeWorld(makeSave("", 0, static_cast<int>(Map::CellType::lava)));
    lava.movePlayerRight();

    EXPECT_LT(spikes.getPlayer().getHealth(), 100u);
    EXPECT_LT(lava.getPlayer().getHealth(), spikes.getPlayer().getHealth());
}

// ---------- score ----------

TEST(Score, KillGivesPointsAndRemovesMonster)
{
    World world = makeWorld(makeSave("0 2 1 1 100 3 0 1 0\n1 4 3 20 100 2 2 2 0\n", 2));
    world.playerAttack();

    EXPECT_EQ(world.getScore(), 400u);
    EXPECT_EQ(world.getKillCount(), 1u);
    ASSERT_EQ(world.getMonsters().size(), 1u);
    EXPECT_EQ(world.getMonsters()[0].getType(), Skeleton);
    EXPECT_EQ(countPortals(world), 0u);
}

TEST(Score, SeveralKillsAreSummedOnce)
{
    World world = makeWorld(makeSave("0 2 1 1 100 3 0 1 0\n1 1 2 1 100 2 0 2 0\n", 2));
    world.playerAttack();
    world.playerAttack(); // nothing left to count

    EXPECT_EQ(world.getScore(), 700u);
    EXPECT_EQ(world.getKillCount(), 2u);
}

// ---------- levels ----------

TEST(Level, NewGameStartsAtLevelOne) { EXPECT_EQ(World().getLevel(), 1u); }

TEST(Level, PortalAppearsWhenLevelIsCleared)
{
    World world = makeWorld(makeSave("0 2 1 1 100 3 0 1 0\n", 1));
    world.playerAttack();
    world.playerAttack(); // a second portal must not appear
    EXPECT_EQ(countPortals(world), 1u);
}

TEST(Level, PortalLeadsToNextLevelAndHeals)
{
    World world = makeWorld(makeSave("", 0, static_cast<int>(Map::CellType::portal), 40));
    world.movePlayerRight();

    EXPECT_EQ(world.getLevel(), 2u);
    EXPECT_EQ(world.getPlayer().getHealth(), world.getPlayer().getMaxHealth());
    EXPECT_FALSE(world.getMonsters().empty());
    EXPECT_EQ(countPortals(world), 0u);
}

TEST(Level, RestartResetsProgress)
{
    World world = makeWorld(makeSave("0 2 1 1 100 3 0 1 0\n", 1));
    world.playerAttack();
    world.restart();

    EXPECT_EQ(world.getLevel(), 1u);
    EXPECT_EQ(world.getScore(), 0u);
    EXPECT_EQ(world.getKillCount(), 0u);
    EXPECT_EQ(world.getPlayer().getHealth(), 100u);
}

// ---------- save and load ----------

TEST(SaveLoad, RoundTripRestoresWholeState)
{
    World saved = makeWorld(makeSave("0 2 1 1 100 3 0 1 0\n4 4 3 60 100 9 4 3 0\n", 2));
    saved.playerAttack();
    std::stringstream stream;
    stream << saved;

    World current; // different size and state
    stream >> current;

    ASSERT_FALSE(stream.fail());
    EXPECT_EQ(dump(current), dump(saved));
}

TEST(SaveLoad, BrokenDataKeepsCurrentWorld)
{
    const std::string good = makeSave("0 2 1 30 100 3 0 1 0\n", 1);
    World world(8, 8);
    const std::string before = dump(world);

    for (const std::string& bad : {good.substr(0, good.size() / 2), std::string("garbage"),
                                   makeSave("9 2 1 30 100 3 0 1 0\n", 1), makeSave("0 50 1 30 100 3 0 1 0\n", 1)})
    {
        std::istringstream is(bad);
        is >> world;
        EXPECT_TRUE(is.fail());
        EXPECT_EQ(dump(world), before);
    }
}

TEST(SaveLoad, ThroughFileRevivesDeadPlayer)
{
    const std::string path = "test_save.txt";
    World world = makeWorld(makeSave("0 2 1 30 100 3 0 1 0\n", 1, 0, 1));
    ASSERT_TRUE(Game::saveGame(world, path));
    world.playerAttack();
    ASSERT_TRUE(world.getPlayer().isDead());

    ASSERT_TRUE(Game::loadGame(world, path));
    EXPECT_FALSE(world.getPlayer().isDead());
    EXPECT_EQ(world.getPlayer().getHealth(), 1u);
    std::remove(path.c_str());
}

TEST(SaveLoad, MissingFileFails)
{
    World world(8, 8);
    EXPECT_FALSE(Game::loadGame(world, "no_such_file.txt"));
}
