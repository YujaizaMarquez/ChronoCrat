#pragma once

#include "include/GameConfig.hpp"
#include "include/item/CoinItem.hpp"
#include "include/item/Item.hpp"
#include "include/managers/WorldItemManager.hpp"
#include <array.hpp>
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

class LevelHudRenderer;

class LevelRewardSystem
{
public:
    void addWorldCoin(
        const sf::Vector2f& position,
        unsigned int value = GameConfig::Coin::Value);
    void updateWorldCoins(
        float deltaTime,
        const sf::Vector2f& playerPosition,
        const std::function<void(std::uint64_t)>& onCoinCollected);
    void addEnemyDropRule(
        int chancePercent,
        std::function<std::unique_ptr<Item>()> factory);
    void clearEnemyDropRules();
    void spawnEnemyDrop(
        const sf::Vector2f& position,
        WorldItemManager& worldItemManager);

    void drawWorldCoins(sf::RenderWindow& window) const;
    void updateCoinPickupNotices(float deltaTime);
    void drawCoinPickupNotices(
        sf::RenderWindow& window,
        const LevelHudRenderer& hudRenderer) const;

private:
    struct WorldCoinDrop
    {
        std::unique_ptr<CoinItem> coin;
        std::uint64_t value;
    };

    struct CoinPickupNotice
    {
        std::uint64_t value;
        sf::Vector2f position;
        float remainingTime;
    };

    struct EnemyDropRule
    {
        int chancePercent;
        std::function<std::unique_ptr<Item>()> factory;
    };

    std::vector<WorldCoinDrop> worldCoins;
    std::vector<CoinPickupNotice> coinPickupNotices;
    Designar::DynArray<EnemyDropRule> enemyDropRules;
};
