#pragma once

#include <SFML/Graphics.hpp>

#include <optional>

class PresentLevel2Hud
{
public:
    struct Health
    {
        int current = 0;
        int maximum = 0;
    };

    struct Data
    {
        int playerHealth = 0;
        int playerMaximumHealth = 0;
        std::optional<int> ammo;
        int carriedBombs = 0;
        bool bossEscaping = false;
        bool bossShieldActive = false;
        std::optional<Health> boss;
        std::optional<Health> primaryTank;
        std::optional<Health> extraTank;
    };

    static void draw(sf::RenderWindow& window, const Data& data);

private:
    static void drawResources(sf::RenderWindow& window, const Data& data);
    static void drawTargetHealth(sf::RenderWindow& window, const Data& data);
};
