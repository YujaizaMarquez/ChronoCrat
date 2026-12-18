#include "include/managers/WorldItemManager.hpp"
#include "include/Player.hpp"
#include <algorithm>
#include <utility>

void WorldItemManager::setPickupRadius(float radius)
{
    pickupRadius = std::max(0.f, radius);
}

void WorldItemManager::addItem(std::unique_ptr<Item> item)
{
    if (item != nullptr)
    {
        items.append(std::move(item));
    }
}

bool WorldItemManager::tryPickup(
    Player& player,
    const sf::Vector2f& playerPosition)
{
    if (player.isDead() || !player.getInventory().hasSpace())
    {
        return false;
    }

    for (std::size_t index = 0; index < items.size(); ++index)
    {
        if (items[index]->tryPickup(playerPosition, pickupRadius))
        {
            return true;
        }
    }

    return false;
}

void WorldItemManager::update(
    float deltaTime,
    Player& player,
    const sf::Vector2f& playerPosition)
{
    for (std::size_t index = 0; index < items.size();)
    {
        items[index]->update(deltaTime, playerPosition);
        if (items[index]->isCollected() && player.getInventory().hasSpace())
        {
            if (player.addItem(std::move(items[index])))
            {
                items.remove_pos_closing_breach(index);
                continue;
            }
        }
        ++index;
    }
}

void WorldItemManager::draw(sf::RenderWindow& window) const
{
    for (std::size_t index = 0; index < items.size(); ++index)
    {
        items[index]->draw(window);
    }
}
