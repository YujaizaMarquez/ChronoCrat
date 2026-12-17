#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class CombatHudRenderer
{
public:
    static void drawPanel(
        sf::RenderWindow& window,
        const sf::Vector2f& position,
        const sf::Vector2f& size,
        const sf::Color& fillColor,
        const sf::Color& outlineColor = sf::Color::Transparent,
        float outlineThickness = 0.f);

    static void drawPixelText(
        sf::RenderWindow& window,
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);

    static void drawPlayerHealthBar(
        sf::RenderWindow& window,
        int health,
        int maximumHealth,
        const sf::Color& backgroundColor,
        const sf::Color& healthColor,
        const sf::Color& outlineColor = sf::Color::Transparent,
        float outlineThickness = 0.f);

    static void drawHealthBar(
        sf::RenderWindow& window,
        const sf::Vector2f& position,
        const sf::Vector2f& size,
        int health,
        int maximumHealth,
        const sf::Color& backgroundColor,
        const sf::Color& healthColor,
        const sf::Color& outlineColor = sf::Color::Transparent,
        float outlineThickness = 0.f);
    static void drawHealthBar(
        sf::RenderWindow& window,
        const sf::Vector2f& position,
        const sf::Vector2f& size,
        float healthFraction,
        const sf::Color& backgroundColor,
        const sf::Color& healthColor,
        const sf::Color& outlineColor = sf::Color::Transparent,
        float outlineThickness = 0.f);

    static void drawAmmoCounter(sf::RenderWindow& window, int ammo);
    static void drawBleedIndicator(
        sf::RenderWindow& window,
        float remainingFraction);
};
