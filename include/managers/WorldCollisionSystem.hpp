#pragma once

#include "include/GameConfig.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <optional>
#include <SFML/Graphics.hpp>

class Entity;

class WorldCollisionSystem
{
public:
    void configure(
        const sf::FloatRect& worldBounds,
        float bodyHalfWidth,
        float bodyHeight,
        float walkableMinimumY,
        float walkableMaximumY);

    void initializeFromObstacles(
        const GameConfig::CollisionObstacle* obstacles,
        std::size_t obstacleCount,
        float scale);

    bool collidesAt(const sf::Vector2f& position) const;
    void resolveMovement(
        Entity& entity,
        const sf::Vector2f& previousPosition,
        const std::optional<LevelArenaBounds>& activeArenaBounds) const;

    const sf::FloatRect& getWorldBounds() const;
    const Designar::DynArray<sf::FloatRect>& getMovementAreas() const;
    const Designar::DynArray<sf::FloatRect>& getProjectileAreas() const;

private:
    sf::FloatRect worldBounds;
    float scale = 1.f;
    float bodyHalfWidth = 0.f;
    float bodyHeight = 0.f;
    float walkableMinimumY = 0.f;
    float walkableMaximumY = 0.f;
    Designar::DynArray<sf::FloatRect> movementAreas;
    Designar::DynArray<sf::FloatRect> projectileAreas;
};
