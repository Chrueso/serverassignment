#include "Style.h"
#include "Sfx.h"
#include <filesystem>
#include <optional>

static void applyTheme(const tgui::Container::Ptr& container, tgui::Theme& theme, const tgui::Font& titleFont)
{
    for (const auto& widget : container->getWidgets())
    {
        const tgui::String type = widget->getWidgetType();
        if (auto renderer = theme.getRendererNoThrow(type))
            widget->setRenderer(renderer);

        if (type == "Label" && std::static_pointer_cast<tgui::Label>(widget)->getTextSize() >= 24)
            widget->getRenderer()->setFont(titleFont);

        if (type == "Button" || type == "BitmapButton")
            std::static_pointer_cast<tgui::Button>(widget)->onPress([] { Sfx::play("click"); });

        if (auto child = std::dynamic_pointer_cast<tgui::Container>(widget))
            applyTheme(child, theme, titleFont);
    }
}

void Style::apply(tgui::Gui& gui)
{
    tgui::Theme theme("../assets/theme.txt");
    tgui::Font titleFont("../assets/ui/kenney_future_narrow.ttf");
    applyTheme(gui.getContainer(), theme, titleFont);
}

void Style::drawBackground(sf::RenderWindow& window)
{
    static std::optional<sf::Texture> background;
    static bool checked = false;
    if (!checked)
    {
        checked = true;
        const char* path = "../assets/ui/background.png";
        sf::Texture texture;
        if (std::filesystem::exists(path) && texture.loadFromFile(path))
            background = std::move(texture);
    }

    if (background)
    {
        window.draw(sf::Sprite(*background));
        return;
    }

    sf::Vector2f size(window.getSize());
    const sf::Color top(142, 211, 245);
    const sf::Color bottom(226, 244, 252);
    sf::Vertex gradient[] = {
        { { 0.f, 0.f }, top },
        { { size.x, 0.f }, top },
        { { 0.f, size.y }, bottom },
        { { size.x, size.y }, bottom },
    };
    window.draw(gradient, 4, sf::PrimitiveType::TriangleStrip);
}
