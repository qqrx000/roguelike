#include "game.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/loop.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include "input.h"
#include "renderer.h"
#include "world.h"

int main()
{
    World world;
    const Renderer renderer(world);
    bool paused = false;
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
                return true;
            }
            if (a == Input::Action::MoveDown)
            {
                world.movePlayerDown();
                return true;
            }
            if (a == Input::Action::MoveLeft)
            {
                world.movePlayerLeft();
                return true;
            }
            if (a == Input::Action::MoveRight)
            {
                world.movePlayerRight();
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
