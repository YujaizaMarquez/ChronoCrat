#pragma once

#include "include/enemies/era3/Chavezneitor.hpp"
#include <SFML/Graphics.hpp>
#include <string>

class FutureMiniBossHudRenderer
{
public:
    static void drawBossHud(
        sf::RenderWindow& window,
        const Chavezneitor& boss,
        float introTimeRemaining);

private:
    static void drawPixelText(
        sf::RenderWindow& window,
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};
