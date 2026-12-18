#include "include/levels/Level_present/potions/PresentLevel1PotionSystem.hpp"

#include "include/GameConfig.hpp"
#include "include/Player.hpp"

#include <stdexcept>
#include <utility>

void PresentLevel1PotionSystem::initialize(float scale)
{
    auto grayPotion = std::make_unique<PotionItem>(
        ItemType::GrayPotion,
        GameConfig::Level2::GrayPotionImagePath);
    grayPotion->setPosition({
        GameConfig::Level2::GrayPotionMapX * scale,
        GameConfig::Level2::GrayPotionMapY * scale
    });
    potions.append(std::move(grayPotion));

    auto orangePotion = std::make_unique<PotionItem>(
        ItemType::OrangePotion,
        GameConfig::Level2::OrangePotionImagePath);
    orangePotion->setPosition({
        GameConfig::Level2::OrangePotionMapX * scale,
        GameConfig::Level2::OrangePotionMapY * scale
    });
    potions.append(std::move(orangePotion));
}

bool PresentLevel1PotionSystem::tryPickup(
    const sf::Vector2f& playerPosition)
{
    for (std::size_t index = 0; index < potions.size(); ++index)
    {
        if (potions[index]->tryPickup(
                playerPosition,
                GameConfig::Level2::PotionPickupRadius))
        {
            return true;
        }
    }

    return false;
}

void PresentLevel1PotionSystem::update(
    float deltaTime,
    const sf::Vector2f& playerPosition)
{
    for (std::size_t index = 0; index < potions.size();)
    {
        PotionItem& potion = *potions[index];
        potion.update(deltaTime, playerPosition);

        if (potion.isCollected())
        {
            if (potion.getType() == ItemType::GrayPotion)
            {
                ++grayPotionCount;
            }
            else if (potion.getType() == ItemType::OrangePotion)
            {
                ++orangePotionCount;
            }
            else
            {
                throw std::logic_error(
                    "Tipo de objeto inesperado en la lista de pociones");
            }

            potions.remove_pos_closing_breach(index);
            continue;
        }

        ++index;
    }
}

bool PresentLevel1PotionSystem::use(Player& player)
{
    if (orangePotionCount > 0)
    {
        player.setFirePotionSelected(true);
        if (!player.beginFirePotionShot())
        {
            player.setFirePotionSelected(false);
            return false;
        }

        player.setFirePotionSelected(false);
        player.clearGrayPotionEffect();
        --orangePotionCount;
        return true;
    }

    if (grayPotionCount > 0)
    {
        player.setFirePotionSelected(false);
        player.applyGrayPotionEffect(
            GameConfig::Player::GrayPotionDuration,
            GameConfig::Player::GrayPotionSpeedMultiplier);
        --grayPotionCount;
    }

    return false;
}

void PresentLevel1PotionSystem::drawPotions(
    sf::RenderWindow& window) const
{
    for (std::size_t index = 0; index < potions.size(); ++index)
    {
        potions[index]->draw(window);
    }
}

int PresentLevel1PotionSystem::getGrayPotionCount() const
{
    return grayPotionCount;
}

int PresentLevel1PotionSystem::getOrangePotionCount() const
{
    return orangePotionCount;
}
