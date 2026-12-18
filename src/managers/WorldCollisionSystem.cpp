#include "include/managers/WorldCollisionSystem.hpp"
#include "include/Entity.hpp"
#include <algorithm>

void WorldCollisionSystem::configure(
    const sf::FloatRect& bounds,
    float newBodyHalfWidth,
    float newBodyHeight,
    float newWalkableMinimumY,
    float newWalkableMaximumY)
{
    worldBounds = bounds;
    bodyHalfWidth = std::max(0.f, newBodyHalfWidth);
    bodyHeight = std::max(0.f, newBodyHeight);
    walkableMinimumY = newWalkableMinimumY;
    walkableMaximumY = newWalkableMaximumY;
}

void WorldCollisionSystem::initializeFromObstacles(
    const GameConfig::CollisionObstacle* obstacles,
    std::size_t obstacleCount,
    float newScale)
{
    movementAreas.clear();
    projectileAreas.clear();
    scale = std::max(0.f, newScale);

    if (obstacles == nullptr)
    {
        return;
    }

    movementAreas.reserve(obstacleCount);
    projectileAreas.reserve(obstacleCount);

    for (std::size_t index = 0; index < obstacleCount; ++index)
    {
        const GameConfig::CollisionObstacle& obstacle = obstacles[index];
        const GameConfig::Rect& bounds = obstacle.bounds;
        const sf::FloatRect area(
            {bounds.x * scale, bounds.y * scale},
            {bounds.width * scale, bounds.height * scale});

        if (obstacle.blocksMovement)
        {
            movementAreas.append(area);
        }
        if (obstacle.blocksProjectiles)
        {
            projectileAreas.append(area);
        }
    }
}

bool WorldCollisionSystem::collidesAt(const sf::Vector2f& position) const
{
    const float minimumX =
        worldBounds.position.x + bodyHalfWidth;
    const float maximumX =
        worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;

    if (position.x < minimumX ||
        position.x > maximumX ||
        position.y < walkableMinimumY ||
        position.y > walkableMaximumY)
    {
        return true;
    }

    const sf::FloatRect body(
        {position.x - bodyHalfWidth, position.y - bodyHeight},
        {bodyHalfWidth * 2.f, bodyHeight});

    for (const sf::FloatRect& area : movementAreas)
    {
        if (area.findIntersection(body))
        {
            return true;
        }
    }

    return false;
}

void WorldCollisionSystem::resolveMovement(
    Entity& entity,
    const sf::Vector2f& previousPosition,
    const std::optional<LevelArenaBounds>& activeArenaBounds) const
{
    const sf::Vector2f target = entity.getPosition();
    sf::Vector2f resolved = previousPosition;

    float minimumX =
        worldBounds.position.x + bodyHalfWidth;
    float maximumX =
        worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;

    if (activeArenaBounds.has_value())
    {
        minimumX = std::max(minimumX, activeArenaBounds->minimumX);
        maximumX = std::min(maximumX, activeArenaBounds->maximumX);
    }

    sf::Vector2f candidate(
        std::clamp(target.x, minimumX, maximumX),
        resolved.y);
    if (!collidesAt(candidate))
    {
        resolved.x = candidate.x;
    }

    candidate = {
        resolved.x,
        std::clamp(target.y, walkableMinimumY, walkableMaximumY)
    };
    if (!collidesAt(candidate))
    {
        resolved.y = candidate.y;
    }

    entity.setPosition(resolved);
}

const sf::FloatRect& WorldCollisionSystem::getWorldBounds() const
{
    return worldBounds;
}

const Designar::DynArray<sf::FloatRect>&
WorldCollisionSystem::getMovementAreas() const
{
    return movementAreas;
}

const Designar::DynArray<sf::FloatRect>&
WorldCollisionSystem::getProjectileAreas() const
{
    return projectileAreas;
}
