#include "include/enemies/era1/DragonFireEffects.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace
{
float distanceSquared(
    const sf::Vector2f& first,
    const sf::Vector2f& second)
{
    const sf::Vector2f difference = first - second;
    return difference.x * difference.x +
           difference.y * difference.y;
}
}

void DragonFireEffects::configure(const Config& newConfig)
{
    config = newConfig;
}

void DragonFireEffects::spawnProjectile(const Projectile& projectile)
{
    projectiles.push_back(projectile);
}

void DragonFireEffects::updateBurning(float deltaTime, Player& player)
{
    const float dt = std::max(0.f, deltaTime);
    if (burnRemaining <= 0.f)
    {
        return;
    }

    burnRemaining = std::max(0.f, burnRemaining - dt);
    burnDamageTimer -= dt;
    if (burnRemaining > 0.f && burnDamageTimer <= 0.f)
    {
        damagePlayer(player, config.burnDamage);
        burnDamageTimer = config.burnDamageInterval;
    }
}

void DragonFireEffects::updateProjectilesAndPatches(
    float deltaTime,
    Player& player)
{
    const float dt = std::max(0.f, deltaTime);
    const sf::Vector2f playerPosition = player.getPosition();
    for (std::size_t index = 0; index < projectiles.size();)
    {
        Projectile& projectile = projectiles[index];
        projectile.remainingTime -= dt;
        projectile.position += projectile.velocity * dt;
        bool remove = projectile.remainingTime <= 0.f;

        if (projectile.falling &&
            projectile.position.y >= projectile.targetY)
        {
            projectile.position.y = projectile.targetY;
            patches.push_back({
                projectile.position,
                config.fireballImpactRadius,
                config.firePatchDuration,
                0.f
            });
            remove = true;
        }
        else if (!projectile.falling &&
                 distanceSquared(projectile.position, playerPosition) <=
                     std::pow(
                         projectile.radius + config.playerHalfWidth,
                         2.f))
        {
            damagePlayer(player, projectile.damage);
            startBurning();
            remove = true;
        }

        if (remove)
        {
            projectiles.erase(projectiles.begin() + index);
        }
        else
        {
            ++index;
        }
    }

    for (std::size_t index = 0; index < patches.size();)
    {
        FirePatch& patch = patches[index];
        patch.remainingTime -= dt;
        patch.damageTimer -= dt;
        if (patch.remainingTime <= 0.f)
        {
            patches.erase(patches.begin() + index);
            continue;
        }

        if (patch.damageTimer <= 0.f &&
            distanceSquared(patch.position, playerPosition) <=
                std::pow(
                    patch.radius + config.playerHalfWidth,
                    2.f))
        {
            damagePlayer(player, config.fallingFireballDamage);
            startBurning();
            patch.damageTimer = config.firePatchDamageInterval;
        }
        ++index;
    }
}

void DragonFireEffects::startBurning()
{
    if (burnRemaining <= 0.f)
    {
        burnDamageTimer = config.burnDamageInterval;
    }
    burnRemaining = config.burnDuration;
}

void DragonFireEffects::clear()
{
    projectiles.clear();
    patches.clear();
    burnRemaining = 0.f;
    burnDamageTimer = 0.f;
}

void DragonFireEffects::drawPatches(
    sf::RenderWindow& window,
    float visualTimer) const
{
    for (const FirePatch& patch : patches)
    {
        const float pulse =
            0.9f + 0.1f * std::sin(visualTimer * 13.f +
                                   patch.position.x * 0.025f);
        const float radius = patch.radius;
        sf::CircleShape glow(radius * 1.35f);
        glow.setOrigin({radius * 1.35f, radius * 1.35f});
        glow.setPosition(patch.position);
        glow.setFillColor(sf::Color(255, 74, 9, 55));
        window.draw(glow);

        sf::CircleShape base(radius * 0.62f);
        base.setOrigin({radius * 0.62f, radius * 0.62f});
        base.setScale({1.55f, 0.42f});
        base.setPosition({
            patch.position.x,
            patch.position.y + 3.f * config.worldScale
        });
        base.setFillColor(sf::Color(155, 38, 9, 205));
        base.setOutlineColor(sf::Color(255, 125, 22, 185));
        base.setOutlineThickness(2.f * config.worldScale);
        window.draw(base);

        for (int tongueIndex = 0; tongueIndex < 3; ++tongueIndex)
        {
            const float index = static_cast<float>(tongueIndex);
            const float sway =
                std::sin(visualTimer * 15.f + index * 2.1f) *
                radius * 0.12f;
            const float xOffset =
                (index - 1.f) * radius * 0.48f;
            const float height =
                radius * (0.72f + 0.22f * pulse - index * 0.035f);
            const float width =
                radius * (0.22f - index * 0.025f);
            const sf::Vector2f tongueBase(
                patch.position.x + xOffset,
                patch.position.y + 4.f * config.worldScale);
            drawFlameTongue(
                window,
                tongueBase,
                width,
                height,
                sway,
                sf::Color(255, 91 + tongueIndex * 12, 12, 230));
            if (tongueIndex == 1)
            {
                drawFlameTongue(
                    window,
                    tongueBase,
                    width * 0.48f,
                    height * 0.65f,
                    sway * 0.45f,
                    sf::Color(255, 214, 75, 235));
            }
        }
    }
}

void DragonFireEffects::drawProjectiles(sf::RenderWindow& window) const
{
    for (const Projectile& projectile : projectiles)
    {
        const float radius = projectile.radius;
        const float speed = std::hypot(
            projectile.velocity.x,
            projectile.velocity.y);
        const sf::Vector2f trailDirection =
            speed > 0.f
                ? -projectile.velocity / speed
                : sf::Vector2f(0.f, -1.f);
        for (int trailIndex = 3; trailIndex > 0; --trailIndex)
        {
            const float trailScale =
                1.f - static_cast<float>(trailIndex) * 0.17f;
            const float trailRadius = radius * trailScale;
            sf::CircleShape trail(trailRadius);
            trail.setOrigin({trailRadius, trailRadius});
            trail.setPosition(
                projectile.position +
                trailDirection * radius *
                    static_cast<float>(trailIndex) * 0.78f);
            trail.setFillColor(sf::Color(
                255,
                91,
                16,
                static_cast<std::uint8_t>(
                    75 + (3 - trailIndex) * 35)));
            window.draw(trail);
        }

        sf::CircleShape glow(radius * 1.65f);
        glow.setOrigin({radius * 1.65f, radius * 1.65f});
        glow.setPosition(projectile.position);
        glow.setFillColor(sf::Color(255, 61, 8, 105));
        window.draw(glow);

        sf::CircleShape fireball(radius);
        fireball.setOrigin({radius, radius});
        fireball.setPosition(projectile.position);
        fireball.setFillColor(sf::Color(255, 105, 18));
        fireball.setOutlineColor(sf::Color(255, 220, 92));
        fireball.setOutlineThickness(2.5f * config.worldScale);
        window.draw(fireball);

        const float coreRadius = radius * 0.48f;
        sf::CircleShape core(coreRadius);
        core.setOrigin({coreRadius, coreRadius});
        core.setPosition(
            projectile.position +
            sf::Vector2f(-radius * 0.16f, -radius * 0.16f));
        core.setFillColor(sf::Color(255, 238, 150));
        window.draw(core);
    }
}

void DragonFireEffects::drawBurn(
    sf::RenderWindow& window,
    const Player& player,
    float visualTimer) const
{
    if (burnRemaining <= 0.f)
    {
        return;
    }

    const sf::Vector2f position = player.getPosition();
    const float pulse = std::sin(visualTimer * 18.f);
    const float radius = 36.f * config.worldScale;
    sf::CircleShape glow(radius);
    glow.setOrigin({radius, radius});
    glow.setPosition({
        position.x,
        position.y - 20.f * config.worldScale
    });
    glow.setFillColor(sf::Color(255, 70, 10, 78));
    window.draw(glow);

    for (int tongueIndex = 0; tongueIndex < 3; ++tongueIndex)
    {
        const float index = static_cast<float>(tongueIndex);
        const float width =
            (9.f + (2.f - index) * 2.f) * config.worldScale;
        const float height =
            (34.f + 10.f * std::sin(
                visualTimer * 17.f + index)) *
            config.worldScale;
        const sf::Vector2f base(
            position.x + (index - 1.f) * 16.f * config.worldScale,
            position.y + 4.f * config.worldScale);
        drawFlameTongue(
            window,
            base,
            width,
            height,
            pulse * 3.f * config.worldScale,
            sf::Color(
                255,
                105 + tongueIndex * 22,
                15,
                225));
        if (tongueIndex == 1)
        {
            drawFlameTongue(
                window,
                base,
                width * 0.45f,
                height * 0.58f,
                pulse * 1.5f * config.worldScale,
                sf::Color(255, 224, 90, 235));
        }
    }
}

void DragonFireEffects::drawFlameTongue(
    sf::RenderWindow& window,
    const sf::Vector2f& base,
    float width,
    float height,
    float sway,
    const sf::Color& color)
{
    sf::ConvexShape flame;
    flame.setPointCount(7);
    flame.setPoint(0, {-width, 0.f});
    flame.setPoint(1, {-width * 0.72f, -height * 0.4f});
    flame.setPoint(2, {-width * 0.34f, -height * 0.58f});
    flame.setPoint(3, {sway, -height});
    flame.setPoint(4, {width * 0.3f, -height * 0.66f});
    flame.setPoint(5, {width * 0.7f, -height * 0.36f});
    flame.setPoint(6, {width, 0.f});
    flame.setPosition(base);
    flame.setFillColor(color);
    window.draw(flame);
}

void DragonFireEffects::damagePlayer(Player& player, int damage) const
{
    if (!player.isDead())
    {
        player.takeHazardDamage(damage);
    }
}
