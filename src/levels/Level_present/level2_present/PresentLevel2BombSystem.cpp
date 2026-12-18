#include "include/levels/Level_present/level2_present/PresentLevel2BombSystem.hpp"

#include "include/Player.hpp"
#include "include/enemies/era2/MaduroBoss.hpp"
#include "include/enemies/era2/Tank.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2ProjectileSystem.hpp"
#include "include/managers/EnemyEncounterManager.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

namespace
{
constexpr int MaxCarriedCount = 6;
constexpr float PickupRadiusMap = 85.f;
constexpr float ThrowRangeMap = 580.f;
constexpr float FlightSpeedMap = 880.f;
constexpr float ArcHeightMap = 145.f;
constexpr float ExplosionRadiusMap = 120.f;
constexpr float RespawnInterval = 2.1f;
constexpr float BombRespawnPickupSearchRadiusMap = 440.f;
constexpr float Pi = 3.14159265359f;
constexpr std::array<sf::Vector2f, 6> InitialPickupPositions{{
    {380.f, 645.f},
    {560.f, 645.f},
    {720.f, 645.f},
    {2200.f, 645.f},
    {3650.f, 645.f},
    {4750.f, 645.f}
}};

void prepareBombSprite(
    sf::Sprite& sprite,
    int frameSize,
    float worldScale)
{
    sprite.setTextureRect(sf::IntRect({0, 0}, {frameSize, frameSize}));
    sprite.setOrigin({
        static_cast<float>(frameSize) * 0.5f,
        static_cast<float>(frameSize) * 0.5f
    });
    sprite.setScale({worldScale * 0.9f, worldScale * 0.9f});
}
}

void PresentLevel2BombSystem::initialize(float worldScale)
{
    pickups.clear();
    thrownBombs.clear();
    carriedCount = 0;
    respawnTimer = 0.f;
    for (const sf::Vector2f& position : InitialPickupPositions)
    {
        pickups.push_back({
            {position.x * worldScale, position.y * worldScale}
        });
    }
}

bool PresentLevel2BombSystem::tryPickup(
    const Player& player,
    float worldScale)
{
    if (carriedCount >= MaxCarriedCount)
    {
        return false;
    }

    const float radius = PickupRadiusMap * worldScale;
    const float radiusSquared = radius * radius;
    const sf::Vector2f playerPosition = player.getPosition();

    for (std::size_t index = 0; index < pickups.size(); ++index)
    {
        const sf::Vector2f difference =
            pickups[index].position - playerPosition;
        if (difference.x * difference.x +
                difference.y * difference.y <= radiusSquared)
        {
            ++carriedCount;
            pickups.erase(
                pickups.begin() + static_cast<std::ptrdiff_t>(index));
            return true;
        }
    }

    return false;
}

void PresentLevel2BombSystem::throwBomb(
    const Player& player,
    const sf::Vector2f& playerCenter,
    float worldScale,
    const sf::FloatRect& worldBounds)
{
    if (carriedCount <= 0)
    {
        return;
    }

    --carriedCount;
    const float direction = player.isFacingRight() ? 1.f : -1.f;
    const float maxWorldX = worldBounds.position.x + worldBounds.size.x;
    const sf::Vector2f target{
        std::clamp(
            playerCenter.x + direction * ThrowRangeMap * worldScale,
            worldBounds.position.x + 40.f,
            maxWorldX - 40.f),
        player.getPosition().y
    };
    const float distance = std::hypot(
        target.x - playerCenter.x,
        target.y - playerCenter.y);
    const float flightDuration = std::clamp(
        distance / (FlightSpeedMap * worldScale),
        0.45f,
        1.35f);

    thrownBombs.push_back({
        playerCenter,
        target,
        playerCenter,
        0.f,
        flightDuration
    });
}

void PresentLevel2BombSystem::updateRespawn(
    float deltaTime,
    float worldScale,
    const Player& player,
    bool tankEncounterActive,
    const sf::FloatRect& worldBounds)
{
    if (!tankEncounterActive || carriedCount > 0 || !thrownBombs.empty())
    {
        respawnTimer = 0.f;
        return;
    }

    const sf::Vector2f playerPosition = player.getPosition();
    const float searchRadius =
        BombRespawnPickupSearchRadiusMap * worldScale;
    const float searchRadiusSquared = searchRadius * searchRadius;
    const bool hasNearbyPickup = std::any_of(
        pickups.begin(),
        pickups.end(),
        [&playerPosition, searchRadiusSquared](const Pickup& pickup)
        {
            const sf::Vector2f difference =
                pickup.position - playerPosition;
            return difference.x * difference.x +
                       difference.y * difference.y <=
                   searchRadiusSquared;
        });

    if (hasNearbyPickup)
    {
        respawnTimer = 0.f;
        return;
    }

    respawnTimer += deltaTime;
    if (respawnTimer < RespawnInterval)
    {
        return;
    }

    respawnTimer = 0.f;
    const float minWorldX =
        worldBounds.position.x + 90.f * worldScale;
    const float maxWorldX =
        worldBounds.position.x + worldBounds.size.x - 90.f * worldScale;
    const float offset =
        (player.isFacingRight() ? 95.f : -95.f) * worldScale;
    const float pickupX = std::clamp(
        playerPosition.x + offset,
        minWorldX,
        maxWorldX);
    pickups.push_back({{pickupX, playerPosition.y}});
}

void PresentLevel2BombSystem::updateThrownBombs(
    float deltaTime,
    float worldScale,
    MaduroBoss& boss,
    const EnemyEncounterManager& enemyManager,
    PresentLevel2ProjectileSystem& projectileSystem)
{
    const float arcHeight = ArcHeightMap * worldScale;
    const float blastRadius = ExplosionRadiusMap * worldScale;
    const float blastRadiusSquared = blastRadius * blastRadius;

    for (std::size_t index = 0; index < thrownBombs.size();)
    {
        ThrownBomb& bomb = thrownBombs[index];
        bomb.elapsed += deltaTime;
        const float progress =
            std::clamp(bomb.elapsed / bomb.flightDuration, 0.f, 1.f);
        bomb.position =
            bomb.start + (bomb.target - bomb.start) * progress;
        bomb.position.y -= std::sin(progress * Pi) * arcHeight;

        if (progress < 1.f)
        {
            ++index;
            continue;
        }

        projectileSystem.addExplosion(
            bomb.target,
            0.45f,
            ExplosionRadiusMap);

        const auto& enemies = enemyManager.getLooseEnemies();
        for (std::size_t enemyIndex = 0;
             enemyIndex < enemies.size();
             ++enemyIndex)
        {
            Enemy& enemy = *enemies[enemyIndex];
            if (enemy.getHp() <= 0)
            {
                continue;
            }

            Tank* tank = dynamic_cast<Tank*>(&enemy);
            if (tank != nullptr && tank->isAlive())
            {
                const sf::FloatRect box = tank->getHitbox();
                const sf::Vector2f closest{
                    std::clamp(
                        bomb.target.x,
                        box.position.x,
                        box.position.x + box.size.x),
                    std::clamp(
                        bomb.target.y,
                        box.position.y,
                        box.position.y + box.size.y)
                };
                const sf::Vector2f tankDifference = bomb.target - closest;
                if (tankDifference.x * tankDifference.x +
                        tankDifference.y * tankDifference.y <= blastRadiusSquared)
                {
                    tank->applyBombDamage();
                }
            }

            const sf::Vector2f difference =
                enemy.getPosition() - bomb.target;
            if (difference.x * difference.x +
                    difference.y * difference.y <= blastRadiusSquared)
            {
                enemy.setHp(enemy.getHp() - 65);
            }
        }

        if (boss.isEncounterActive() && !boss.isEscaping())
        {
            const sf::Vector2f difference =
                boss.getPosition() - bomb.target;
            if (difference.x * difference.x +
                    difference.y * difference.y <= blastRadiusSquared)
            {
                boss.setHp(boss.getHp() - 75);
            }
        }

        thrownBombs.erase(
            thrownBombs.begin() + static_cast<std::ptrdiff_t>(index));
    }
}

void PresentLevel2BombSystem::drawPickups(
    sf::RenderWindow& window,
    const sf::Texture& texture,
    float worldScale) const
{
    sf::Sprite sprite(texture);
    const int frameSize =
        std::max(1, static_cast<int>(texture.getSize().y));
    prepareBombSprite(sprite, frameSize, worldScale);
    for (const Pickup& pickup : pickups)
    {
        sprite.setPosition({
            pickup.position.x,
            pickup.position.y - 10.f * worldScale
        });
        window.draw(sprite);
    }
}

void PresentLevel2BombSystem::drawThrownBombs(
    sf::RenderWindow& window,
    const sf::Texture& texture,
    float worldScale) const
{
    sf::Sprite sprite(texture);
    const int frameSize =
        std::max(1, static_cast<int>(texture.getSize().y));
    prepareBombSprite(sprite, frameSize, worldScale);
    for (const ThrownBomb& bomb : thrownBombs)
    {
        sprite.setPosition(bomb.position);
        window.draw(sprite);
    }
}

int PresentLevel2BombSystem::getCarriedCount() const
{
    return carriedCount;
}
