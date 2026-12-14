#pragma once

#include <SFML/Graphics.hpp>

class CombatHudRenderer
{
public:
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

    static void drawAmmoCounter(sf::RenderWindow& window, int ammo);
};
