#include "../includes/input.h"

Input::Action Input::getAction(const ftxui::Event& e)
{
    if (e == ftxui::Event::F4)
        return Action::Exit;
    if (e == ftxui::Event::Character('w'))
        return Action::MoveUp;
    if (e == ftxui::Event::Character('a'))
        return Action::MoveLeft;
    if (e == ftxui::Event::Character('s'))
        return Action::MoveDown;
    if (e == ftxui::Event::Character('d'))
        return Action::MoveRight;
    if (e == ftxui::Event::Escape)
        return Action::Pause;
    if (e == ftxui::Event::Character('k'))
        return Action::Attack; 
    return Action::Unknown;
}
