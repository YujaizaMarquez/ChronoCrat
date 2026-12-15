#include "include/levels/Level_present/mask/PresentLevel1MaskPickup.hpp"

#include "include/GameConfig.hpp"
#include "include/Player.hpp"
#include "include/item/MaskItem.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

void PresentLevel1MaskPickup::initialize(float worldScale)
{
    const sf::Vector2f position{
        GameConfig::Level2::TapabocasMapX * worldScale,
        GameConfig::Level2::TapabocasMapY * worldScale
    };
    const sf::Vector2f scale{
        GameConfig::Level2::TapabocasVisualScale,
        GameConfig::Level2::TapabocasVisualScale
    };

    if (!mask.loadFromFile(
            GameConfig::Level2::TapabocasImagePath,
            position,
            scale))
    {
        throw std::runtime_error(
            "No se pudo cargar tapabocas_girando.png");
    }

    initialized = true;
    collected = false;
}

void PresentLevel1MaskPickup::update(
    float deltaTime,
    Player& player,
    bool pickupEnabled)
{
    if (!initialized || collected)
    {
        return;
    }

    mask.update(deltaTime);

    if (!pickupEnabled ||
        player.isDead() ||
        !player.getInventory().hasSpace())
    {
        return;
    }

    const sf::Vector2f difference =
        mask.getPosition() - player.getPosition();
    const float distance = std::sqrt(
        difference.x * difference.x +
        difference.y * difference.y);
    if (distance > GameConfig::Level2::TapabocasEquipRadius)
    {
        return;
    }

    auto maskItem = std::make_unique<MaskItem>();
    if (!player.addItem(std::move(maskItem)))
    {
        throw std::logic_error(
            "No se pudo guardar el tapabocas en el inventario");
    }

    collected = true;
}

void PresentLevel1MaskPickup::draw(sf::RenderWindow& window) const
{
    if (initialized && !collected)
    {
        mask.draw(window);
    }
}
