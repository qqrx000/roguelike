#pragma once
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
class Input
{
public:
    enum class Action
    {
        MoveUp,
        MoveDown,
        MoveLeft,
        MoveRight,
        Exit,
        Pause,
        Attack,
        Unknown
    };
    static Action getAction(const ftxui::Event& e);
};