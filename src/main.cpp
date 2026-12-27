#include <cstdlib>
#include <ctime>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/loop.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <string>

#include "../includes/game.h"
#include "../includes/input.h"
#include "../includes/renderer.h"
#include "../includes/world.h"

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    World world;
    const Renderer renderer(world);
    bool paused = false;
    std::string status;
    ftxui::ScreenInteractive screen = ftxui::ScreenInteractive::TerminalOutput();
    auto component = ftxui::Renderer([&] { return ftxui::vbox({renderer.renderElement(world), ftxui::text(status)}); });
    component |= ftxui::CatchEvent(
        [&](const ftxui::Event& e) -> bool
        {
            const Input::Action a = Input::getAction(e);
            switch (a)
            {
            case Input::Action::Exit:
                screen.Exit();
                return true;
            case Input::Action::Save:
                status = Game::saveGame(world) ? "Game saved" : "Save failed";
                return true;
            case Input::Action::Load:
                if (Game::loadGame(world))
                {
                    paused = false;
                    status = "Game loaded";
                }
                else
                    status = "Load failed";
                return true;
            case Input::Action::Restart:
                if (!world.getPlayer().isDead())
                    return false;
                world.restart();
                paused = false;
                status.clear();
                return true;
            case Input::Action::Pause:
                paused = !paused;
                return true;
            default:
                break;
            }

            if (paused)
                return false;

            switch (a)
            {
            case Input::Action::MoveUp:
                world.movePlayerUp();
                break;
            case Input::Action::MoveDown:
                world.movePlayerDown();
                break;
            case Input::Action::MoveLeft:
                world.movePlayerLeft();
                break;
            case Input::Action::MoveRight:
                world.movePlayerRight();
                break;
            case Input::Action::Attack:
                world.playerAttack();
                break;
            default:
                return false;
            }
            status.clear();
            return true;
        });
    ftxui::Loop loop(&screen, component);
    while (!loop.HasQuitted())
    {
        loop.RunOnce();
    }
    return 0;
}
