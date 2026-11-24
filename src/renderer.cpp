#include <string> // for string, operator+, to_string, basic_string
#include <vector> // for vector

#include "ftxui/component/animation.hpp" // for BackOut, Duration
#include "ftxui/component/app.hpp" // for Component, App
#include "ftxui/component/component.hpp" // for Menu, Renderer, Vertical
#include "ftxui/component/component_base.hpp" // for ComponentBase
#include "ftxui/component/component_options.hpp" // for MenuOption, UnderlineOption
#include "ftxui/component/mouse.hpp" // for ftxui
#include "ftxui/dom/elements.hpp" // for text, Element, operator|, borderEmpty, inverted
#include "ftxui/screen/color.hpp" // for Color, Color::Blue, Color::Red
#include "renderer.h"
#include "world.h"

// using namespace ftxui;
//
// Component DummyComponent(int id)
// {
//     return Renderer(
//         [id](bool focused)
//         {
//             auto t = text("component " + std::to_string(id));
//             if (focused)
//             {
//                 t = t | inverted;
//             }
//             return t;
//         });
// }
//
// Component Text(const std::string& t)
// {
//     return Renderer([t] { return text(t) | borderEmpty; });
// }
//
// int appMenu()
// {
//     using namespace std::literals;
//     std::vector<std::string> tab_values{
//         "Play", "Records", "Com soon", "Com soon", "Exit",
//     };
//     int tab_selected = 0;
//
//     auto container = Container::Vertical({});
//
//     int frame_count = 0;
//     container->Add(Renderer([&] { return text("Frame count: " + std::to_string(frame_count++)); }));
//
//
//     {
//         auto option = MenuOption::HorizontalAnimated();
//         option.underline.color_active = Color::Red;
//         option.underline.SetAnimationFunction(animation::easing::BackOut);
//         option.underline.SetAnimationDuration(350ms);
//         container->Add(Menu(&tab_values, &tab_selected, option));
//     }
//
//
//
//     container->SetActiveChild(container->ChildAt(1));
//
//     auto screen = App::TerminalOutput();
//     screen.Loop(container);
//     return 0;
// }
#include "entities.h"

Renderer::Renderer(const World& world) : width_(world.getWidth()), height_(world.getHeight()) {}


int Renderer::getWidth() const { return static_cast<int>(width_); }
int Renderer::getHeight() const { return static_cast<int>(height_); }

void Renderer::renderToScreen(World& world, ftxui::Screen& screen) const
{
    //map
    const int x = getWidth();
    const int y = getHeight();
    printMap(x, y, screen);

    //player
    const auto player = world.getPlayer();
    const int player_position_x = static_cast<int>(player.getPlayerX());
    const int player_position_y = static_cast<int>(player.getPlayerY());
    
    printPlayer(player_position_x, player_position_y, screen);
}

ftxui::Element Renderer::toElement(const ftxui::Screen& screen) const
{
    const int width = getWidth();
    const int height = getHeight();

    ftxui::Elements rows;
    rows.reserve(static_cast<size_t>(height));

    for (int y = 0; y < height; ++y)
    {
        ftxui::Elements row_cells;
        row_cells.reserve(static_cast<size_t>(width));

        for (int x = 0; x < width; ++x)
        {
            const auto& cell = screen.CellAt(x, y);
            const std::string glyph = cell.character.empty() ? " " : cell.character;

            ftxui::Element cell_el = ftxui::text(glyph) | ftxui::color(cell.foreground_color);
            if (cell.bold)
            {
                cell_el = cell_el | ftxui::bold;
            }
            row_cells.push_back(std::move(cell_el));
        }

        rows.push_back(ftxui::hbox(std::move(row_cells)));
    }

    return ftxui::vbox(std::move(rows));
}

ftxui::Element Renderer::renderElement(World& world) const
{
    const int x = getWidth();
    const int y = getHeight();

    ftxui::Screen screen = ftxui::Screen::Create(
        ftxui::Dimension::Fixed(x),
        ftxui::Dimension::Fixed(y));

    renderToScreen(world, screen);
    return toElement(screen);
}

void Renderer::printMap(const int x, const int y, ftxui::Screen& screen)
{
    for (int i = 0; i < x; ++i)
    {
        for (int j = 0; j < y; ++j)
        {
            if (i == 0 || i == x - 1 || j == 0 || j == y - 1)
            {
                auto& cell = screen.CellAt(i, j);
                cell.character = "#";
                cell.foreground_color = ftxui::Color::White;
                cell.bold = true;
            }
        }
    }
}

void Renderer::printPlayer(const int x, const int y, ftxui::Screen& screen)
{
    auto& cell = screen.CellAt(x, y);
    cell.character = "@";
    cell.foreground_color = ftxui::Color::Red;
    cell.bold = true;
}

