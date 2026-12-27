#pragma once
#include "../includes/world.h"
#include "ftxui/component/animation.hpp"
#include "ftxui/component/app.hpp"
#include "ftxui/dom/elements.hpp"
class Renderer
{
public:
    explicit Renderer(const World& world);
    ~Renderer() = default;
    [[nodiscard]] int getWidth() const;
    [[nodiscard]] int getHeight() const;
    static void printMap(const World& world, ftxui::Screen& screen);
    static void renderToScreen(const World& world, ftxui::Screen& screen);
    [[nodiscard]] ftxui::Element toElement(const ftxui::Screen& screen) const;
    ftxui::Element renderElement(const World& world) const;
    static void printPlayer(int x, int y, ftxui::Screen& screen);
    static void printMonster(int x, int y, ftxui::Screen& screen, MonsterType type);
    static ftxui::Element renderPanel(const World& world);
};
