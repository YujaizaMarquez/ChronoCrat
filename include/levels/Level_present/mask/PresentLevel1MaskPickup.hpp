#pragma once

#include "include/levels/Level_present/mask/Mask.hpp"

class Player;

class PresentLevel1MaskPickup
{
public:
    void initialize(float worldScale);
    void update(float deltaTime, Player& player, bool pickupEnabled);
    void draw(sf::RenderWindow& window) const;

private:
    Mask mask;
    bool initialized = false;
    bool collected = false;
};
