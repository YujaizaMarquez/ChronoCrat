#include "include/levels/Level_present/potions/FirePotionProjectileSystem.hpp"

#include "include/Entity.hpp"
#include "include/GameConfig.hpp"
#include "include/Player.hpp"

#include <algorithm>
#include <utility>

void FirePotionProjectileSystem::initialize(float scale)
{
    worldScale = scale;
}

void FirePotionProjectileSystem::spawn(const Player& player)
{
    const float radius =
        GameConfig::Level2::FireProjectileRadius * worldScale;
    const float direction =
        player.isFacingRight() ? 1.f : -1.f;
    const sf::Vector2f playerPosition =
        player.getPosition();

    Projectile projectile;
    projectile.shape.setRadius(radius);
    projectile.shape.setOrigin({radius, radius});
    projectile.shape.setFillColor(
        GameConfig::Level2::FireProjectileColor);
    projectile.shape.setOutlineColor(sf::Color(255, 215, 70));
    projectile.shape.setOutlineThickness(std::max(2.f, radius * 0.06f));
    projectile.shape.setPosition({
        playerPosition.x +
            direction * (GameConfig::Level2::BodyHalfWidth + radius),
        playerPosition.y - GameConfig::Level2::BodyHeight * 0.65f
    });
    projectile.direction = direction;
    projectile.remainingLifetime =
        GameConfig::Level2::FireProjectileLifetime;
    projectiles.push_back(std::move(projectile));
}

void FirePotionProjectileSystem::update(
    float deltaTime,
    const Designar::DynArray<Entity*>& targets,
    const sf::FloatRect& worldBounds)
{
    const float speed =
        GameConfig::Level2::FireProjectileSpeed * worldScale;

    for (std::size_t index = 0; index < projectiles.size();)
    {
        Projectile& projectile = projectiles[index];
        projectile.remainingLifetime -= deltaTime;
        projectile.shape.move({
            projectile.direction * speed * deltaTime,
            0.f
        });

        const sf::FloatRect projectileBounds =
            projectile.shape.getGlobalBounds();
        if (projectile.remainingLifetime <= 0.f ||
            !worldBounds.findIntersection(projectileBounds).has_value())
        {
            projectiles.erase(projectiles.begin() + index);
            continue;
        }

        const float blastRadius =
            projectile.shape.getRadius() +
            GameConfig::Level2::BodyHalfWidth;
        const sf::Vector2f blastCenter =
            projectile.shape.getPosition();
        const auto isWithinBlast =
            [blastRadius, blastCenter](const Entity& target)
        {
            if (target.getHp() <= 0)
            {
                return false;
            }

            const sf::Vector2f targetCenter{
                target.getPosition().x,
                target.getPosition().y -
                    GameConfig::Level2::BodyHeight / 2.f
            };
            const sf::Vector2f difference =
                targetCenter - blastCenter;
            return difference.x * difference.x +
                       difference.y * difference.y <=
                   blastRadius * blastRadius;
        };

        bool hitTarget = false;
        for (std::size_t targetIndex = 0;
             targetIndex < targets.size();
             ++targetIndex)
        {
            if (targets[targetIndex] != nullptr)
            {
                hitTarget =
                    hitTarget || isWithinBlast(*targets[targetIndex]);
            }
        }

        if (!hitTarget)
        {
            ++index;
            continue;
        }

        for (std::size_t targetIndex = 0;
             targetIndex < targets.size();
             ++targetIndex)
        {
            Entity* target = targets[targetIndex];
            if (target == nullptr || !isWithinBlast(*target))
            {
                continue;
            }

            const int damage = std::max(
                1,
                static_cast<int>(
                    static_cast<float>(target->getMaxHp()) *
                    GameConfig::Level2::FireProjectileDamageFraction));
            target->setHp(std::max(0, target->getHp() - damage));
        }

        projectiles.erase(projectiles.begin() + index);
    }
}

void FirePotionProjectileSystem::draw(
    sf::RenderWindow& window) const
{
    for (const Projectile& projectile : projectiles)
    {
        window.draw(projectile.shape);
    }
}
