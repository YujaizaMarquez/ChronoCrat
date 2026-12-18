#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/GameConfig.hpp"
#include "include/Player.hpp"
#include <array.hpp>

#include <functional>

class Weapon;

class PlayerWeaponSystem
{
public:
    using SpecialProjectileHandler =
        std::function<bool(const Weapon&, const sf::Vector2f&, float)>;
    using ShotCallback = std::function<void()>;
    using ProjectileCollisionHandler =
        std::function<bool(const Bullet&, float)>;
    using EntityHitCallback = std::function<void()>;

    struct Config
    {
        float projectileSpawnOffsetX = 0.f;
        float projectileSpawnOffsetY = 0.f;
        float projectileSpeed = 0.f;
        sf::Color projectileColor = GameConfig::Bullet::DefaultColor;
        float projectileRadius = GameConfig::Bullet::Radius;
        float equippedWeaponFacingOffset = 0.f;
        float equippedWeaponHeightOffset = 0.f;
    };

    void updateWeapon(
        Player& player,
        float deltaTime,
        const Config& config,
        bool firingEnabled,
        const SpecialProjectileHandler& specialProjectileHandler = {},
        const ShotCallback& onNormalShot = {});
    void updateProjectiles(
        float deltaTime,
        const Designar::DynArray<Entity*>& targets,
        const Designar::DynArray<sf::FloatRect>& collisionAreas,
        const sf::FloatRect& worldBounds,
        const ProjectileCollisionHandler& collisionHandler = {},
        const EntityHitCallback& onEntityHit = {});
    void clearProjectiles();
    void drawEquippedWeapon(
        Player& player,
        sf::RenderWindow& window,
        const Config& config) const;
    void drawProjectiles(sf::RenderWindow& window) const;

private:
    Designar::DynArray<Bullet> projectiles;
};
