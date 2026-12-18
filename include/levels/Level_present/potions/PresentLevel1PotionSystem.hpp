#pragma once

#include "include/item/PotionItem.hpp"
#include <SFML/Graphics.hpp>
#include <array.hpp>

#include <memory>

class Player;

class PresentLevel1PotionSystem
{
public:
    void initialize(float worldScale);
    bool tryPickup(const sf::Vector2f& playerPosition);
    void update(float deltaTime, const sf::Vector2f& playerPosition);
    bool use(Player& player);
    void drawPotions(sf::RenderWindow& window) const;

    int getGrayPotionCount() const;
    int getOrangePotionCount() const;

private:
    Designar::DynArray<std::unique_ptr<PotionItem>> potions;
    int grayPotionCount = 0;
    int orangePotionCount = 0;
};
