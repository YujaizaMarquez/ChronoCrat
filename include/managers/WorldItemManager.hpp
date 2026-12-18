#pragma once

#include "include/item/Item.hpp"
#include <array.hpp>
#include <memory>

class Player;

class WorldItemManager
{
public:
    void setPickupRadius(float radius);
    void addItem(std::unique_ptr<Item> item);
    bool tryPickup(
        Player& player,
        const sf::Vector2f& playerPosition);
    void update(
        float deltaTime,
        Player& player,
        const sf::Vector2f& playerPosition);
    void draw(sf::RenderWindow& window) const;

private:
    Designar::DynArray<std::unique_ptr<Item>> items;
    float pickupRadius = GameConfig::Item::PickupRadius;
};
