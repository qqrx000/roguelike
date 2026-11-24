#pragma once
#include "world.h"
class Renderer
{
public:
    explicit Renderer(const World& world);
    ~Renderer() = default;
    [[nodiscard]] int getWidth() const;
    [[nodiscard]] int getHeight() const;
    static void printMap(int x, int y, ftxui::Screen& screen) ;
    void renderToScreen(World& world, ftxui::Screen& screen) const;
    [[nodiscard]] ftxui::Element toElement(const ftxui::Screen& screen) const;
    ftxui::Element renderElement(World& world) const;
    static void printPlayer(int x, int y, ftxui::Screen& screen);

private:
    size_t width_;
    size_t height_;
};
