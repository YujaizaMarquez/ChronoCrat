#pragma once

#include "include/State.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <string>

class SettingsState final : public State
{
public:
    SettingsState(
        sf::RenderWindow* window,
        Game* game,
        State& backgroundState);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    State& backgroundState;
    sf::RectangleShape backdrop;
    sf::RectangleShape panel;
    std::array<sf::RectangleShape, 3> actionButtons;
    std::array<sf::RectangleShape, 2> volumeTracks;
    std::array<sf::RectangleShape, 2> volumeFills;
    int selectedButton = 0;

    void updateLayout();
    void updateHover();
    int getHoveredButton(const sf::Vector2f& position) const;
    void activateButton(int index);
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};
