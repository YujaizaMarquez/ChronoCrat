#pragma once

#include "include/Entity.hpp"
#include "include/GameConfig.hpp"
#include <array.hpp>
#include <functional>

class Bullet
{
public:
    using EntityHitCallback = std::function<void()>;

    Bullet(
        const sf::Vector2f& position,
        float horizontalDirection,
        float speed,
        int damage,
        sf::Color color = GameConfig::Bullet::DefaultColor,
        float radius = GameConfig::Bullet::Radius,
        float rangeMultiplier = 1.f);

    bool update(
        float deltaTime,
        Entity& target,
        const Designar::DynArray<sf::FloatRect>& collisionAreas,
        const sf::FloatRect& worldBounds,
        const EntityHitCallback& onEntityHit = {});
    bool update(
        float deltaTime,
        const Designar::DynArray<Entity*>& targets,
        const Designar::DynArray<sf::FloatRect>& collisionAreas,
        const sf::FloatRect& worldBounds,
        const EntityHitCallback& onEntityHit = {});
    sf::FloatRect getSweptBounds(float deltaTime) const;
    int getDamage() const;
    void draw(sf::RenderWindow& window) const;
    static void drawVisual(
        sf::RenderTarget& target,
        const sf::Vector2f& position,
        float radius,
        const sf::Color& color,
        const sf::Vector2f& velocity,
        bool strongerGlow = false);

private:
    float horizontalSpeed;
    float lifetime = GameConfig::Bullet::Lifetime;
    int damage;
    float radius;
    sf::CircleShape shape;
};
