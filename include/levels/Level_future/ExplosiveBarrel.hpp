#pragma once

#include "include/enemies/shared/Bullet.hpp"

#include <functional>
#include <array.hpp>
#include <SFML/Graphics.hpp>
#include <memory>

class Enemy;
class Player;

class ExplosiveBarrel
{
public:
    ExplosiveBarrel(const sf::Vector2f& position, float worldScale);

    const sf::Vector2f& getPosition() const;
    float getExplosionRadius() const;
    bool isDestroyed() const;
    bool isExploded() const;
    bool receiveProjectileHit(const Bullet& bullet, float deltaTime);
    void detonate(
        Player& player,
        const Designar::DynArray<std::unique_ptr<Enemy>>& enemies,
        Designar::DynArray<ExplosiveBarrel>& barrels,
        bool canDamagePlayer,
        const std::function<void()>& onExplosion);
    void update(float deltaTime);
    void drawBarrel(sf::RenderWindow& window) const;
    void drawExplosion(sf::RenderWindow& window) const;

private:
    bool beginDetonation();

    sf::Vector2f position;
    float worldScale;
    int health;
    bool exploded = false;
    float hitFlashTimer = 0.f;
    float explosionTimer = 0.f;
};
