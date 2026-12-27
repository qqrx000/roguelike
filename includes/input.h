#pragma once
#include <ftxui/component/component.hpp>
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
        Restart,
        Save,
        Load,
        Unknown
    };
    static Action getAction(const ftxui::Event& e);
};
