#include "../includes/game.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/loop.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include "../includes/input.h"
#include "../includes/renderer.h"
#include "../includes/systems.h"
#include "../includes/world.h"

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    World world;
    const Renderer renderer(world);
    bool paused = false;
    bool failure = false;
    auto checkPlayerDeath = [&](World& world)
    {
        if (world.getPlayer().isDead())
            failure = true;
    };
    ftxui::ScreenInteractive screen = ftxui::ScreenInteractive::TerminalOutput();
    auto component = ftxui::Renderer([&] { return renderer.renderElement(world); });
    component |= ftxui::CatchEvent(
        [&](const ftxui::Event& e) -> bool
        {
            const Input::Action a = Input::getAction(e);
            if (a == Input::Action::Exit)
            {
                screen.Exit();
                return true;
            }
            if (failure)
                return false;
            if (a == Input::Action::Pause)
            {
                paused = !paused;
                return true;
            }
            if (paused)
                return false;
            if (a == Input::Action::MoveUp)
            {
                world.movePlayerUp();
                world.monstersAttack();
                checkPlayerDeath(world);
                return true;
            }
            if (a == Input::Action::MoveDown)
            {
                world.movePlayerDown();
                world.monstersAttack();
                checkPlayerDeath(world);
                return true;
            }
            if (a == Input::Action::MoveLeft)
            {
                world.movePlayerLeft();
                world.monstersAttack();
                checkPlayerDeath(world);
                return true;
            }
            if (a == Input::Action::MoveRight)
            {
                world.movePlayerRight();
                world.monstersAttack();
                checkPlayerDeath(world);
                return true;
            }
            if (a == Input::Action::Attack)
            {
                CombatSystem::circleAttack(world.getPlayer(), world.getMonstersEntities());
                for (auto& monster : world.getMonsters())
                {
                    if (!monster.isDead())
                        continue;
                    world.addKillCount();
                    world.addScore(monster.getType());
                }
                std::erase_if(world.getMonsters(), [](auto& monster) { return monster.isDead(); });
                world.createPortal();
                world.monstersAttack();
                checkPlayerDeath(world);
                return true;
            }

            return false;
        });
    ftxui::Loop loop(&screen, component);
    while (!loop.HasQuitted())
    {
        loop.RunOnce();
    }
    return 0;
}
