#include "include/levels/LevelState/LevelRewardSystem.hpp"

#include "include/levels/LevelState/LevelHudRenderer.hpp"

#include <algorithm>
#include <random>
#include <utility>

void LevelRewardSystem::addWorldCoin(
    const sf::Vector2f& position,
    unsigned int value)
{
    auto coin = std::make_unique<CoinItem>();
    coin->setPosition(position);
    worldCoins.push_back({std::move(coin), value});
}

void LevelRewardSystem::updateWorldCoins(
    float deltaTime,
    const sf::Vector2f& playerPosition,
    const std::function<void(std::uint64_t)>& onCoinCollected)
{
    for (std::size_t index = 0; index < worldCoins.size();)
    {
        WorldCoinDrop& drop = worldCoins[index];
        CoinItem& coin = *drop.coin;
        coin.tryPickup(playerPosition, GameConfig::Coin::PickupRadius);
        coin.update(deltaTime, playerPosition);

        if (coin.isCollected())
        {
            onCoinCollected(drop.value);
            coinPickupNotices.push_back({
                drop.value,
                playerPosition,
                GameConfig::Coin::PickupNoticeDuration
            });
            worldCoins.erase(worldCoins.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void LevelRewardSystem::addEnemyDropRule(
    int chancePercent,
    std::function<std::unique_ptr<Item>()> factory)
{
    if (chancePercent <= 0 || !factory)
    {
        return;
    }

    enemyDropRules.append(EnemyDropRule{chancePercent, std::move(factory)});
}

void LevelRewardSystem::clearEnemyDropRules()
{
    enemyDropRules.clear();
}

void LevelRewardSystem::spawnEnemyDrop(
    const sf::Vector2f& position,
    WorldItemManager& worldItemManager)
{
    static std::mt19937 rng(std::random_device{}());
    if (!enemyDropRules.is_empty())
    {
        std::uniform_int_distribution<int> rollDist(1, 100);
        const int roll = rollDist(rng);

        int accumulatedChance = 0;
        for (std::size_t index = 0; index < enemyDropRules.size(); ++index)
        {
            const EnemyDropRule& rule = enemyDropRules[index];
            accumulatedChance += rule.chancePercent;
            if (roll <= accumulatedChance)
            {
                if (std::unique_ptr<Item> droppedItem = rule.factory())
                {
                    droppedItem->setPosition(position);
                    worldItemManager.addItem(std::move(droppedItem));
                }
                break;
            }
        }
    }

    std::uniform_int_distribution<int> coinRoll(1, 100);
    if (coinRoll(rng) <= GameConfig::Coin::EnemyDropChancePercent)
    {
        std::uniform_int_distribution<unsigned int> coinValue(
            GameConfig::Coin::EnemyDropMinimumValue,
            GameConfig::Coin::EnemyDropMaximumValue);
        addWorldCoin(position, coinValue(rng));
    }
}

void LevelRewardSystem::drawWorldCoins(sf::RenderWindow& window) const
{
    for (const WorldCoinDrop& drop : worldCoins)
    {
        drop.coin->draw(window);
    }
}

void LevelRewardSystem::updateCoinPickupNotices(float deltaTime)
{
    const float dt = std::max(0.f, deltaTime);
    for (std::size_t index = 0; index < coinPickupNotices.size();)
    {
        CoinPickupNotice& notice = coinPickupNotices[index];
        notice.remainingTime -= dt;
        notice.position.y -= GameConfig::Coin::PickupNoticeRiseSpeed * dt;
        if (notice.remainingTime <= 0.f)
        {
            coinPickupNotices.erase(coinPickupNotices.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void LevelRewardSystem::drawCoinPickupNotices(
    sf::RenderWindow& window,
    const LevelHudRenderer& hudRenderer) const
{
    for (const CoinPickupNotice& notice : coinPickupNotices)
    {
        hudRenderer.drawAmountNotice(
            window,
            notice.value,
            notice.position,
            sf::Color(255, 222, 112));
    }
}
