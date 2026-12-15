#pragma once

#include <SFML/Graphics.hpp>

class PotionHudRenderer
{
public:
    static void draw(
        sf::RenderWindow& window,
        int grayPotionCount,
        int orangePotionCount);
};
