#pragma once
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>
#include <SFML/Graphics.hpp>

namespace Style
{
    void apply(tgui::Gui& gui);

    void drawBackground(sf::RenderWindow& window);

    inline const tgui::Color Me(20, 140, 60);
    inline const tgui::Color Room(30, 100, 200);
    inline const tgui::Color Lobby(60, 60, 75);
    inline const tgui::Color Event(210, 120, 0);
    inline const tgui::Color Battle(150, 60, 180);
    inline const tgui::Color Bad(210, 45, 55);
}
