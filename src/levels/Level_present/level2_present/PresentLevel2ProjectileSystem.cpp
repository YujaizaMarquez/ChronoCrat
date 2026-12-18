#include "include/levels/Level_present/level2_present/PresentLevel2ProjectileSystem.hpp"

#include "include/Player.hpp"
#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/era2/MaduroBoss.hpp"
#include "include/enemies/era2/Tank.hpp"
#include "include/item/Weapon.hpp"
#include "include/managers/EnemyEncounterManager.hpp"

#include <algorithm>
#include <cmath>
#include <utility>
#include <cstddef>
#include <cstdint>

namespace
{
constexpr float RocketSpeed = 1080.f;
constexpr float RocketLifetime = 1.6f;
constexpr float RocketExplosionRadiusMap = 165.f;
constexpr int RocketSplashDamage = 180;

bool isRocketDirectHit(
    const sf::Vector2f& rocketPosition,
    const Tank& tank)
{
    const sf::FloatRect box = tank.getHitbox();
    return box.contains(rocketPosition) ||
        (std::abs(
             rocketPosition.x -
             (box.position.x + box.size.x * 0.5f)) <=
             box.size.x * 0.55f &&
         std::abs(
             rocketPosition.y -
             (box.position.y + box.size.y * 0.5f)) <=
             box.size.y * 0.65f);
}

void applyRocketDamageToTank(
    Tank& tank,
    const sf::Vector2f& rocketPosition,
    bool directHit,
    float splashRadiusSq)
{
    if (!tank.isAlive())
    {
        return;
    }

    const sf::FloatRect box = tank.getHitbox();
    const sf::Vector2f closest{
        std::clamp(
            rocketPosition.x,
            box.position.x,
            box.position.x + box.size.x),
        std::clamp(
            rocketPosition.y,
            box.position.y,
            box.position.y + box.size.y)
    };
    const sf::Vector2f difference = rocketPosition - closest;
    if (directHit ||
        difference.x * difference.x +
            difference.y * difference.y <= splashRadiusSq)
    {
        tank.applyRocketDamage();
    }
}
}

bool PresentLevel2ProjectileSystem::isRocketLauncher(const Weapon& weapon)
{
    return weapon.getWeaponId() == RocketLauncherId;
}

void PresentLevel2ProjectileSystem::setExplosionCallback(
    std::function<void()> callback)
{
    explosionCallback = std::move(callback);
}

void PresentLevel2ProjectileSystem::setProjectileHitCallback(
    std::function<void()> callback)
{
    projectileHitCallback = std::move(callback);
}

void PresentLevel2ProjectileSystem::spawnRocket(
    const sf::Vector2f& position,
    float direction)
{
    rockets.push_back({position, direction * RocketSpeed, RocketLifetime});
}

void PresentLevel2ProjectileSystem::spawnEnemyProjectile(
    const sf::Vector2f& start,
    const sf::Vector2f& target,
    float speedMap,
    float radiusMap,
    int damage,
    bool homesIn,
    const sf::Color& color,
    float worldScale,
    float lifetime,
    bool glowing)
{
    const sf::Vector2f offset = target - start;
    const float distance = std::hypot(offset.x, offset.y);
    if (distance <= 0.001f)
    {
        return;
    }

    const float speed = speedMap * worldScale;
    enemyProjectiles.push_back({
        start,
        {offset.x / distance * speed, offset.y / distance * speed},
        std::max(0.f, lifetime),
        radiusMap * worldScale,
        damage,
        homesIn,
        color,
        glowing
    });
}

void PresentLevel2ProjectileSystem::addExplosion(
    const sf::Vector2f& position,
    float duration,
    float radiusMap)
{
    explosions.push_back({position, 0.f, duration, radiusMap});
    if (explosionCallback)
    {
        explosionCallback();
    }
}

void PresentLevel2ProjectileSystem::updateRockets(
    float deltaTime,
    float worldScale,
    const sf::FloatRect& worldBounds,
    MaduroBoss& boss,
    const EnemyEncounterManager& enemyManager)
{
    const float maxWorldX = worldBounds.position.x + worldBounds.size.x;
    const float splashRadiusSq =
        (RocketExplosionRadiusMap * worldScale) *
        (RocketExplosionRadiusMap * worldScale);

    for (std::size_t index = 0; index < rockets.size();)
    {
        Rocket& rocket = rockets[index];
        rocket.remainingLifetime -= deltaTime;
        rocket.position.x += rocket.velocityX * deltaTime;

        bool detonated =
            rocket.remainingLifetime <= 0.f ||
            rocket.position.x < worldBounds.position.x ||
            rocket.position.x > maxWorldX;
        Tank* directHitTank = nullptr;

        if (!detonated)
        {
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
                if (tank != nullptr && tank->isAlive() &&
                    isRocketDirectHit(rocket.position, *tank))
                {
                    detonated = true;
                    directHitTank = tank;
                    break;
                }

                if (std::hypot(
                        rocket.position.x - enemy.getPosition().x,
                        rocket.position.y - (enemy.getPosition().y - 55.f)) <=
                    46.f)
                {
                    detonated = true;
                    break;
                }
            }
        }

        if (!detonated && boss.isEncounterActive() && !boss.isEscaping() &&
            std::hypot(
                rocket.position.x - boss.getPosition().x,
                rocket.position.y - (boss.getPosition().y - 68.f)) <= 58.f)
        {
            detonated = true;
        }

        if (!detonated)
        {
            ++index;
            continue;
        }

        addExplosion(rocket.position, 0.55f, RocketExplosionRadiusMap);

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
            if (tank != nullptr)
            {
                applyRocketDamageToTank(
                    *tank,
                    rocket.position,
                    tank == directHitTank,
                    splashRadiusSq);
                continue;
            }

            const sf::Vector2f difference =
                enemy.getPosition() - rocket.position;
            if (difference.x * difference.x +
                    difference.y * difference.y <= splashRadiusSq)
            {
                enemy.setHp(enemy.getHp() - RocketSplashDamage);
            }
        }

        if (boss.isEncounterActive() && !boss.isEscaping())
        {
            const sf::Vector2f difference =
                boss.getPosition() - rocket.position;
            if (difference.x * difference.x +
                    difference.y * difference.y <= splashRadiusSq)
            {
                boss.setHp(boss.getHp() - RocketSplashDamage);
            }
        }

        rockets.erase(rockets.begin() + static_cast<std::ptrdiff_t>(index));
    }
}

void PresentLevel2ProjectileSystem::updateEnemyProjectiles(
    float deltaTime,
    Player& player,
    const sf::FloatRect& playerHurtbox,
    const sf::Vector2f& playerCenter,
    const sf::FloatRect& worldBounds)
{
    const float maxX = worldBounds.position.x + worldBounds.size.x;
    const float maxY = worldBounds.position.y + worldBounds.size.y;

    for (std::size_t index = 0; index < enemyProjectiles.size();)
    {
        EnemyProjectile& projectile = enemyProjectiles[index];
        projectile.remainingLifetime -= deltaTime;

        if (projectile.homesIn)
        {
            const float speed = std::hypot(
                projectile.velocity.x,
                projectile.velocity.y);
            const sf::Vector2f offset = playerCenter - projectile.position;
            const float distance = std::hypot(offset.x, offset.y);
            if (distance > 0.001f)
            {
                projectile.velocity = {
                    offset.x / distance * speed,
                    offset.y / distance * speed
                };
            }
        }

        projectile.position += projectile.velocity * deltaTime;
        const sf::FloatRect projectileBounds(
            {projectile.position.x - projectile.radius,
             projectile.position.y - projectile.radius},
            {projectile.radius * 2.f, projectile.radius * 2.f});

        bool remove =
            projectile.remainingLifetime <= 0.f ||
            projectile.position.x < worldBounds.position.x ||
            projectile.position.x > maxX ||
            projectile.position.y < worldBounds.position.y ||
            projectile.position.y > maxY;

        if (!remove && !player.isDead() &&
            playerHurtbox.findIntersection(projectileBounds))
        {
            player.takeHazardDamage(projectile.damage);
            if (projectileHitCallback)
            {
                projectileHitCallback();
            }
            remove = true;
        }

        if (remove)
        {
            enemyProjectiles.erase(
                enemyProjectiles.begin() +
                static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            ++index;
        }
    }
}

void PresentLevel2ProjectileSystem::updateExplosions(float deltaTime)
{
    for (std::size_t index = 0; index < explosions.size();)
    {
        explosions[index].age += deltaTime;
        if (explosions[index].age >= explosions[index].duration)
        {
            explosions.erase(
                explosions.begin() +
                static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            ++index;
        }
    }
}

void PresentLevel2ProjectileSystem::clearEnemyProjectiles()
{
    enemyProjectiles.clear();
}

void PresentLevel2ProjectileSystem::drawEnemyProjectiles(
    sf::RenderWindow& window) const
{
    for (const EnemyProjectile& projectile : enemyProjectiles)
    {
        if (projectile.glowing)
        {
            const float glowRadius = projectile.radius * 1.6f;
            sf::CircleShape glow(glowRadius);
            glow.setOrigin({glowRadius, glowRadius});
            glow.setPosition(projectile.position);
            sf::Color glowColor = projectile.color;
            glowColor.a = 65;
            glow.setFillColor(glowColor);
            window.draw(glow);

            sf::CircleShape shape(projectile.radius);
            shape.setOrigin({projectile.radius, projectile.radius});
            shape.setPosition(projectile.position);
            shape.setFillColor(projectile.color);
            window.draw(shape);
            continue;
        }

        Bullet::drawVisual(
            window,
            projectile.position,
            projectile.radius,
            projectile.color,
            projectile.velocity,
            false);
    }
}

void PresentLevel2ProjectileSystem::draw(
    sf::RenderWindow& window,
    float worldScale) const
{
    for (const Rocket& rocket : rockets)
    {
        const float direction = rocket.velocityX >= 0.f ? 1.f : -1.f;
        sf::RectangleShape body({28.f, 10.f});
        body.setOrigin({14.f, 5.f});
        body.setPosition(rocket.position);
        body.setFillColor(sf::Color(70, 82, 65));
        body.setOutlineColor(sf::Color(235, 195, 75));
        body.setOutlineThickness(1.5f);
        window.draw(body);

        sf::CircleShape flame(7.f);
        flame.setOrigin({7.f, 7.f});
        flame.setPosition({
            rocket.position.x - direction * 18.f,
            rocket.position.y
        });
        flame.setFillColor(sf::Color(255, 145, 35));
        window.draw(flame);
    }

    drawEnemyProjectiles(window);

    for (const Explosion& explosion : explosions)
    {
        const float progress =
            std::clamp(explosion.age / explosion.duration, 0.f, 1.f);
        const float radius =
            explosion.radiusMap * worldScale *
            (0.25f + 0.75f * progress);
        const std::uint8_t alpha =
            static_cast<std::uint8_t>(255.f * (1.f - progress));

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(explosion.position);
        outer.setFillColor(sf::Color(235, 85, 28, alpha));
        outer.setOutlineColor(sf::Color(255, 195, 65, alpha));
        outer.setOutlineThickness(3.f * worldScale);
        window.draw(outer);

        sf::CircleShape inner(radius * 0.55f);
        inner.setOrigin({radius * 0.55f, radius * 0.55f});
        inner.setPosition(explosion.position);
        inner.setFillColor(sf::Color(255, 225, 95, alpha));
        window.draw(inner);
    }
}
