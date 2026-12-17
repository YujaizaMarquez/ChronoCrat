#pragma once

#include <SFML/Graphics.hpp>
#include <cstdint>

class LevelHudRenderer
{
public:
    void drawAmountNotice(
        sf::RenderWindow& window,
        std::uint64_t amount,
        const sf::Vector2f& position,
        const sf::Color& color) const;
    void drawCoinCounter(
        sf::RenderWindow& window,
        std::uint64_t accumulatedCoins) const;
};
