#pragma once

#include <SFML/Graphics.hpp>

class CombatHudRenderer
{
public:
    static void drawHealthBar(
        sf::RenderWindow& window,
        const sf::Vector2f& position,
        const sf::Vector2f& size,
        int health,
        int maximumHealth,
        const sf::Color& backgroundColor,
        const sf::Color& healthColor);

    static void drawAmmoCounter(sf::RenderWindow& window, int ammo);
};
