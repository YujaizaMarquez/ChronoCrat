#pragma once

#include <SFML/Graphics.hpp>
#include <array.hpp>

#include <vector>

class Entity;
class Player;

class FirePotionProjectileSystem
{
public:
    void initialize(float worldScale);
    void spawn(const Player& player);
    void update(
        float deltaTime,
        const Designar::DynArray<Entity*>& targets,
        const sf::FloatRect& worldBounds);
    void draw(sf::RenderWindow& window) const;

private:
    struct Projectile
    {
        sf::CircleShape shape;
        float direction = 1.f;
        float remainingLifetime = 0.f;
    };

    float worldScale = 1.f;
    std::vector<Projectile> projectiles;
};
