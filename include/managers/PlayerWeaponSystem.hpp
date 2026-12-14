#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/GameConfig.hpp"
#include "include/Player.hpp"
#include <array.hpp>

class PlayerWeaponSystem
{
public:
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
        bool firingEnabled);
    void updateProjectiles(
        float deltaTime,
        const Designar::DynArray<Entity*>& targets,
        const Designar::DynArray<sf::FloatRect>& collisionAreas,
        const sf::FloatRect& worldBounds);
    void clearProjectiles();
    void drawEquippedWeapon(
        Player& player,
        sf::RenderWindow& window,
        const Config& config) const;
    void drawProjectiles(sf::RenderWindow& window) const;

private:
    Designar::DynArray<Bullet> projectiles;
};
