#pragma once

#include <SFML/Graphics.hpp>

class PlayerDamageFlash
{
public:
    void update(
        float deltaTime,
        int previousHealth,
        int currentHealth,
        const sf::Color& color);
    void draw(sf::RenderTarget& target) const;

private:
    float remainingTime = 0.f;
    sf::Color color{220, 30, 30};
};
