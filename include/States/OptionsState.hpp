#pragma once

#include "include/State.hpp"
#include <array>
#include <string>

class LevelState;

class OptionsState final : public State
{
public:
    OptionsState(sf::RenderWindow* window, Game* game, LevelState& pausedLevel);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    LevelState& pausedLevel;
    sf::RectangleShape backdrop;
    sf::RectangleShape panel;
    std::array<sf::RectangleShape, 3> buttons;
    std::array<std::string, 3> buttonLabels{
        "CONTINUAR",
        "VOLVER AL LOBBY",
        "MENU PRINCIPAL"
    };
    int selectedButton = 0;

    void updateLayout();
    void updateHover();
    int getSelectedButton(sf::Vector2f mousePosition) const;
    void activateButton(int index);
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};
