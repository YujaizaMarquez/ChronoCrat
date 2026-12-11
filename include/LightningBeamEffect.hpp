#pragma once

#include <SFML/Graphics.hpp>

namespace LightningBeamEffect
{
float distanceToSegment(
    const sf::Vector2f& point,
    const sf::Vector2f& start,
    const sf::Vector2f& end);

void draw(
    sf::RenderWindow& window,
    const sf::Vector2f& start,
    const sf::Vector2f& end,
    float timer,
    float warningDuration,
    float activeDuration,
    const sf::Color& color,
    float visualTimer);
}
