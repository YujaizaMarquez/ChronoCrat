#include "include/levels/Level_future/ExplosiveBarrel.hpp"

#include "include/GameConfig.hpp"
#include "include/Player.hpp"
#include "include/enemies/shared/Enemy.hpp"

#include <algorithm>
#include <cstdint>

namespace
{
bool isWithinRadius(
    const sf::Vector2f& first,
    const sf::Vector2f& second,
    float radius)
{
    const sf::Vector2f difference = first - second;
    return difference.x * difference.x + difference.y * difference.y <=
        radius * radius;
}
}

ExplosiveBarrel::ExplosiveBarrel(
    const sf::Vector2f& barrelPosition,
    float scale)
    : position(barrelPosition),
      worldScale(scale),
      health(GameConfig::FutureLevel2::BarrelMaxHp)
{
}

const sf::Vector2f& ExplosiveBarrel::getPosition() const
{
    return position;
}

float ExplosiveBarrel::getExplosionRadius() const
{
    return GameConfig::FutureLevel2::BarrelExplosionRadiusMap * worldScale;
}

bool ExplosiveBarrel::isDestroyed() const
{
    return health <= 0;
}

bool ExplosiveBarrel::isExploded() const
{
    return exploded;
}

bool ExplosiveBarrel::receiveProjectileHit(
    const Bullet& bullet,
    float deltaTime)
{
    if (exploded)
    {
        return false;
    }

    const float hitHalfWidth =
        GameConfig::FutureLevel2::BarrelHitHalfWidthMap * worldScale;
    const float hitHeight =
        GameConfig::FutureLevel2::BarrelHitHeightMap * worldScale;
    const sf::FloatRect barrelBounds(
        {position.x - hitHalfWidth, position.y - hitHeight},
        {hitHalfWidth * 2.f, hitHeight + 12.f * worldScale});
    if (!bullet.getSweptBounds(deltaTime).findIntersection(barrelBounds))
    {
        return false;
    }

    health -= bullet.getDamage();
    hitFlashTimer = 0.16f;
    return true;
}

bool ExplosiveBarrel::beginDetonation()
{
    if (exploded)
    {
        return false;
    }

    exploded = true;
    health = 0;
    explosionTimer = 0.f;
    return true;
}

void ExplosiveBarrel::detonate(
    Player& player,
    const Designar::DynArray<std::unique_ptr<Enemy>>& enemies,
    Designar::DynArray<ExplosiveBarrel>& barrels,
    bool canDamagePlayer,
    const std::function<void()>& onExplosion)
{
    if (!beginDetonation())
    {
        return;
    }

    if (onExplosion)
    {
        onExplosion();
    }

    const float radius = getExplosionRadius();
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        Enemy& enemy = *enemies[index];
        if (enemy.getHp() > 0 &&
            isWithinRadius(enemy.getPosition(), position, radius))
        {
            enemy.setHp(std::max(
                0,
                enemy.getHp() - GameConfig::FutureLevel2::BarrelEnemyDamage));
        }
    }

    if (canDamagePlayer &&
        isWithinRadius(
            player.getPosition(),
            position,
            radius * 0.75f))
    {
        player.takeHazardDamage(
            GameConfig::FutureLevel2::BarrelPlayerDamage);
    }

    for (std::size_t index = 0; index < barrels.size(); ++index)
    {
        ExplosiveBarrel& other = barrels[index];
        if (&other != this &&
            !other.isExploded() &&
            isWithinRadius(other.getPosition(), position, radius))
        {
            other.detonate(
                player,
                enemies,
                barrels,
                canDamagePlayer,
                onExplosion);
        }
    }
}

void ExplosiveBarrel::update(float deltaTime)
{
    hitFlashTimer = std::max(0.f, hitFlashTimer - deltaTime);
    if (exploded)
    {
        explosionTimer += deltaTime;
    }
}

void ExplosiveBarrel::drawBarrel(sf::RenderWindow& window) const
{
    if (exploded)
    {
        return;
    }

    const float barrelWidth = 34.f * worldScale;
    const float barrelHeight = 50.f * worldScale;
    sf::RectangleShape body({barrelWidth, barrelHeight});
    body.setOrigin({barrelWidth * 0.5f, barrelHeight});
    body.setPosition(position);
    if (hitFlashTimer > 0.f)
    {
        body.setFillColor(sf::Color(255, 240, 140));
    }
    else if (health < GameConfig::FutureLevel2::BarrelMaxHp)
    {
        body.setFillColor(sf::Color(235, 75, 35));
    }
    else
    {
        body.setFillColor(sf::Color(190, 42, 35));
    }
    body.setOutlineThickness(2.f);
    body.setOutlineColor(sf::Color(55, 18, 16));
    window.draw(body);

    sf::RectangleShape hazardBand({barrelWidth, 10.f * worldScale});
    hazardBand.setOrigin({barrelWidth * 0.5f, barrelHeight * 0.58f});
    hazardBand.setPosition(position);
    hazardBand.setFillColor(sf::Color(245, 200, 50));
    window.draw(hazardBand);
}

void ExplosiveBarrel::drawExplosion(sf::RenderWindow& window) const
{
    constexpr float explosionDuration =
        GameConfig::FutureLevel2::BarrelExplosionDuration;
    if (!exploded || explosionTimer >= explosionDuration)
    {
        return;
    }

    const float progress =
        std::clamp(explosionTimer / explosionDuration, 0.f, 1.f);
    const float currentRadius =
        getExplosionRadius() * (0.25f + 0.75f * progress);
    const auto outerAlpha =
        static_cast<std::uint8_t>((1.f - progress) * 195.f);

    sf::CircleShape shockwave(currentRadius);
    shockwave.setOrigin({currentRadius, currentRadius});
    shockwave.setPosition(position);
    shockwave.setFillColor(sf::Color(255, 130, 35, outerAlpha));
    window.draw(shockwave);

    const float coreRadius = currentRadius * 0.55f;
    sf::CircleShape core(coreRadius);
    core.setOrigin({coreRadius, coreRadius});
    core.setPosition(position);
    core.setFillColor(sf::Color(255, 245, 150, outerAlpha));
    window.draw(core);
}
