#include <string> // for string, operator+, to_string, basic_string
#include <vector> // for vector

#include "../includes/renderer.h"
#include "../includes/world.h"
// for Component, App
#include "ftxui/component/component.hpp" // for Menu, Renderer, Vertical
#include "ftxui/component/component_base.hpp" // for ComponentBase
#include "ftxui/component/component_options.hpp" // for MenuOption, UnderlineOption
#include "ftxui/component/mouse.hpp" // for ftxui
#include "ftxui/screen/color.hpp" // for Color, Color::Blue, Color::Red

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
#include <signal.h>


#include "../includes/entities.h"

Renderer::Renderer(const World& world) : width_(world.getWidth()), height_(world.getHeight()) {}


int Renderer::getWidth() const { return static_cast<int>(width_); }
int Renderer::getHeight() const { return static_cast<int>(height_); }

void Renderer::renderToScreen(World& world, ftxui::Screen& screen)
{
    printMap(world, screen);

    for (auto monster : world.getMonsters())
    {
        const int monster_x = monster.getX();
        const int monster_y = monster.getY();
        const MonsterType type = monster.getType();
        printMonster(monster_x, monster_y, screen, type);
    }
    if (const auto player = world.getPlayer(); !player.isDead())
    {
        const int player_position_x = static_cast<int>(player.getX());
        const int player_position_y = static_cast<int>(player.getY());
        printPlayer(player_position_x, player_position_y, screen);
    }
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

ftxui::Element Renderer::renderPanel(World& world)
{
    const auto& player = world.getPlayer();
    const size_t armor = player.getArmor();
    const size_t attack = player.getAttack();
    const size_t health = player.getHealth();
    const size_t resistance = player.getResistance();
    const size_t attack_range = player.getAttackRange();
    const size_t kill_count = world.getKillCount();
    const size_t score = world.getScore();
    return ftxui::vbox({ftxui::text("===== PLAYER =====") | ftxui::bold,
                        ftxui::text("Health: " + std::to_string(health)),
                        ftxui::text("Armor: " + std::to_string(armor)),
                        ftxui::text("Resistance: " + std::to_string(resistance) + "%"),
                        ftxui::text("Attack: " + std::to_string(attack)),
                        ftxui::text("Attack range: " + std::to_string(attack_range)),
                        ftxui::text("===== GAME SESSION =====") | ftxui::bold,
                        ftxui::text("Kill count: " + std::to_string(kill_count)),
                        ftxui::text("Score: " + std::to_string(score))}) |
        ftxui::border;
}

ftxui::Element Renderer::renderElement(World& world) const
{
    const int x = getWidth();
    const int y = getHeight();

    ftxui::Screen screen = ftxui::Screen::Create(ftxui::Dimension::Fixed(x), ftxui::Dimension::Fixed(y));

    renderToScreen(world, screen);
    return ftxui::hbox({toElement(screen), ftxui::separator(), renderPanel(world)});
}

void Renderer::printMap(const World& world, ftxui::Screen& screen)
{
    const size_t x = world.getWidth();
    const size_t y = world.getHeight();
    const auto& map = world.getMap();
    for (size_t i = 0; i < x; ++i)
    {
        for (size_t j = 0; j < y; ++j)
        {
            const auto current_cell = map.getCell(i, j);
            auto& cell = screen.CellAt(static_cast<int>(i), static_cast<int>(j));
            switch (current_cell)
            {
            case Map::CellType::wall:
                cell.character = "#";
                cell.foreground_color = ftxui::Color::White;
                cell.bold = true;
                break;
            case Map::CellType::floor:
                cell.character = ".";
                cell.foreground_color = ftxui::Color::Black;
                cell.bold = false;
                break;
            case Map::CellType::spike:
                cell.character = "^";
                cell.foreground_color = ftxui::Color::White;
                cell.bold = true;
                break;

            case Map::CellType::water:
                cell.character = "≈";
                cell.foreground_color = ftxui::Color::Blue;
                cell.bold = true;
                break;
            case Map::CellType::lava:
                cell.character = "~";
                cell.foreground_color = ftxui::Color::Red;
                cell.bold = true;
                break;
            case Map::CellType::portal:
                cell.character = "O";
                cell.foreground_color = ftxui::Color::Purple;
                cell.bold = true;
                break;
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

void Renderer::printMonster(const int x, const int y, ftxui::Screen& screen, const MonsterType type)
{
    auto& cell = screen.CellAt(x, y);
    switch (type)
    {
    case Goblin:
        cell.character = "G";
        cell.foreground_color = ftxui::Color::Green;
        cell.bold = true;
        break;
    case Skeleton:
        cell.character = "S";
        cell.foreground_color = ftxui::Color::White;
        cell.bold = true;
        break;
    case Giant:
        cell.character = "G";
        cell.foreground_color = ftxui::Color::Blue;
        cell.bold = true;
        break;
    case Zombie:
        cell.character = "Z";
        cell.foreground_color = ftxui::Color::Green;
        cell.bold = true;
        break;
    case Blaze:
        cell.character = "B";
        cell.foreground_color = ftxui::Color::Orange1;
        cell.bold = true;
        break;
    case MonsterTypeNone:
        break;
    }
}
