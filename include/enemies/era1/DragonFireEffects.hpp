#pragma once

#include "include/Player.hpp"
#include <SFML/Graphics.hpp>
#include <vector>

class DragonFireEffects
{
public:
    struct Config
    {
        float worldScale = 1.f;
        float playerHalfWidth = 0.f;
        float fireballImpactRadius = 0.f;
        float firePatchDuration = 0.f;
        float firePatchDamageInterval = 0.f;
        int fallingFireballDamage = 0;
        float burnDuration = 0.f;
        float burnDamageInterval = 0.f;
        int burnDamage = 0;
    };

    struct Projectile
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float remainingTime;
        float targetY;
        float radius;
        int damage;
        bool falling;
    };

    void configure(const Config& config);
    void spawnProjectile(const Projectile& projectile);
    void updateBurning(float deltaTime, Player& player);
    void updateProjectilesAndPatches(float deltaTime, Player& player);
    void startBurning();
    void clear();

    void drawPatches(
        sf::RenderWindow& window,
        float visualTimer) const;
    void drawProjectiles(sf::RenderWindow& window) const;
    void drawBurn(
        sf::RenderWindow& window,
        const Player& player,
        float visualTimer) const;
    static void drawFlameTongue(
        sf::RenderWindow& window,
        const sf::Vector2f& base,
        float width,
        float height,
        float sway,
        const sf::Color& color);

private:
    struct FirePatch
    {
        sf::Vector2f position;
        float radius;
        float remainingTime;
        float damageTimer;
    };

    Config config;
    std::vector<Projectile> projectiles;
    std::vector<FirePatch> patches;
    float burnRemaining = 0.f;
    float burnDamageTimer = 0.f;

    void damagePlayer(Player& player, int damage) const;
};
