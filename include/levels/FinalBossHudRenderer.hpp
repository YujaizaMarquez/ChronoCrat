#pragma once

#include "include/enemies/shared/FinalBoss.hpp"
#include <SFML/Graphics.hpp>

class FinalBossHudRenderer
{
public:
    static void drawBossHud(
        sf::RenderWindow& window,
        const FinalBoss& boss,
        float introTimeRemaining);
};
