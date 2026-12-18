#include "include/enemies/shared/Bullet.hpp"
#include <algorithm>
#include <cmath>

Bullet::Bullet(
    const sf::Vector2f& position,
    float horizontalDirection,
    float speed,
    int damage,
    sf::Color color,
    float radius,
    float rangeMultiplier)
    : horizontalSpeed((horizontalDirection < 0.f ? -1.f : 1.f) * std::abs(speed)),
      lifetime(GameConfig::Bullet::Lifetime * std::max(0.1f, rangeMultiplier)),
      damage(damage),
      radius(std::max(0.f, radius)),
      shape(this->radius)
{
    shape.setOrigin({this->radius, this->radius});
    shape.setPosition(position);
    shape.setFillColor(color);
}

bool Bullet::update(
    float deltaTime,
    Entity& target,
    const Designar::DynArray<sf::FloatRect>& collisionAreas,
    const sf::FloatRect& worldBounds,
    const EntityHitCallback& onEntityHit)
{
    Designar::DynArray<Entity*> targets;
    targets.append(&target);
    return update(
        deltaTime,
        targets,
        collisionAreas,
        worldBounds,
        onEntityHit);
}

bool Bullet::update(
    float deltaTime,
    const Designar::DynArray<Entity*>& targets,
    const Designar::DynArray<sf::FloatRect>& collisionAreas,
    const sf::FloatRect& worldBounds,
    const EntityHitCallback& onEntityHit)
{
    const float dt = std::max(0.f, deltaTime);
    lifetime -= dt;
    if (lifetime <= 0.f)
    {
        return false;
    }

    const sf::Vector2f start = shape.getPosition();
    const float horizontalTravel = horizontalSpeed * dt;
    const int steps = std::max(
        1,
        static_cast<int>(std::ceil(
            std::abs(horizontalTravel) / GameConfig::Bullet::CollisionStep)));

    for (int step = 1; step <= steps; ++step)
    {
        const float fraction = static_cast<float>(step) / steps;
        const sf::Vector2f position(
            start.x + horizontalTravel * fraction,
            start.y);
        const sf::FloatRect bulletBounds(
            {position.x - radius, position.y - radius},
            {radius * 2.f, radius * 2.f});

        if (position.x < worldBounds.position.x ||
            position.x > worldBounds.position.x + worldBounds.size.x ||
            position.y < worldBounds.position.y ||
            position.y > worldBounds.position.y + worldBounds.size.y)
        {
            return false;
        }

        for (std::size_t areaIndex = 0; areaIndex < collisionAreas.size(); ++areaIndex)
        {
            const sf::FloatRect& area = collisionAreas[areaIndex];
            if (area.findIntersection(bulletBounds))
            {
                return false;
            }
        }

        for (std::size_t targetIndex = 0; targetIndex < targets.size(); ++targetIndex)
        {
            Entity* target = targets[targetIndex];
            if (target == nullptr || target->getHp() <= 0)
            {
                continue;
            }

            const sf::Vector2f targetPosition = target->getPosition();
            const sf::FloatRect targetBounds(
                {targetPosition.x - GameConfig::Bullet::TargetHalfWidth,
                 targetPosition.y - GameConfig::Bullet::TargetHeight},
                {GameConfig::Bullet::TargetHalfWidth * 2.f,
                 GameConfig::Bullet::TargetHeight});
            if (targetBounds.findIntersection(bulletBounds))
            {
                target->setHp(target->getHp() - damage);
                if (onEntityHit)
                {
                    onEntityHit();
                }
                return false;
            }
        }
    }

    shape.move({horizontalTravel, 0.f});
    return true;
}

sf::FloatRect Bullet::getSweptBounds(float deltaTime) const
{
    const float horizontalTravel =
        horizontalSpeed * std::max(0.f, deltaTime);
    const sf::Vector2f start = shape.getPosition();
    const float endX = start.x + horizontalTravel;
    return sf::FloatRect(
        {std::min(start.x, endX) - radius, start.y - radius},
        {std::abs(horizontalTravel) + radius * 2.f, radius * 2.f});
}

int Bullet::getDamage() const
{
    return damage;
}

void Bullet::draw(sf::RenderWindow& window) const
{
    drawVisual(
        window,
        shape.getPosition(),
        radius,
        shape.getFillColor(),
        {horizontalSpeed, 0.f});
}

void Bullet::drawVisual(
    sf::RenderTarget& target,
    const sf::Vector2f& position,
    float radius,
    const sf::Color& color,
    const sf::Vector2f& velocity,
    bool strongerGlow)
{
    if (radius <= 0.f)
    {
        return;
    }

    constexpr float RadiansToDegrees = 57.2957795f;
    const float angle =
        std::atan2(velocity.y, velocity.x) * RadiansToDegrees;
    const sf::Vector2f bodySize{radius * 1.4f, radius * 0.55f};

    const auto drawGlow = [&](float widthScale, float heightScale, float opacity)
    {
        const sf::Vector2f glowSize{
            radius * widthScale,
            radius * heightScale
        };
        sf::RectangleShape glow(glowSize);
        glow.setOrigin(glowSize * 0.5f);
        glow.setPosition(position);
        glow.setRotation(sf::degrees(angle));
        sf::Color glowColor = color;
        glowColor.a = static_cast<std::uint8_t>(
            static_cast<float>(color.a) * opacity);
        glow.setFillColor(glowColor);
        target.draw(glow);
    };

    if (strongerGlow)
    {
        drawGlow(3.f, 1.8f, 0.18f);
    }
    drawGlow(2.4f, 1.5f, 0.12f);
    drawGlow(1.8f, 1.f, 0.18f);

    sf::RectangleShape body(bodySize);
    body.setOrigin(bodySize * 0.5f);
    body.setPosition(position);
    body.setRotation(sf::degrees(angle));
    body.setFillColor(color);
    target.draw(body);
}
