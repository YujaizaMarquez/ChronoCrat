#include "include/enemies/era1/Dragon.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>
#include <cmath>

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

void Dragon::update(float deltaTime, Player& player)
{
    const float dt = std::max(0.f, deltaTime);
    visualTimer += dt;
    updateDeathEffects(dt);

    if (gemAvailable)
    {
        return;
    }

    stompImpactRemaining = std::max(0.f, stompImpactRemaining - dt);
    biteImpactRemaining = std::max(0.f, biteImpactRemaining - dt);
    landingImpactRemaining = std::max(0.f, landingImpactRemaining - dt);

    if (defeatCinematic)
    {
        updateDefeatCinematic(dt);
        return;
    }

    if (getHp() <= 0)
    {
        setHp(0);
        startDefeatCinematic();
        return;
    }

    updatePhaseThresholds();

    if (burnRemaining > 0.f)
    {
        burnRemaining = std::max(0.f, burnRemaining - dt);
        burnDamageTimer -= dt;
        if (burnRemaining > 0.f && burnDamageTimer <= 0.f)
        {
            damagePlayer(player, data.burnDamage);
            burnDamageTimer = data.burnDamageInterval;
        }
    }

    sf::Vector2f dragonPosition = getPosition();
    const sf::Vector2f playerPosition = player.getPosition();
    setFacingRight(playerPosition.x >= dragonPosition.x);

    if (phase == 1)
    {
        if (stompWindupRemaining > 0.f)
        {
            stompWindupRemaining =
                std::max(0.f, stompWindupRemaining - dt);
            if (stompWindupRemaining <= 0.f)
            {
                stompImpactPosition = stompTargetPosition;
                stompImpactRemaining = data.stompImpactDuration;
                if (distanceSquared(playerPosition, stompTargetPosition) <=
                    std::pow(data.stompRadius * worldScale, 2.f))
                {
                    damagePlayer(player, data.stompDamage);
                }
            }
            playAnimation("fire");
        }
        else
        {
            const float approachDistance =
                data.stompApproachDistance * worldScale;
            moveTowardsPlayer(dt, approachDistance, player);
            dragonPosition = getPosition();
            stompCooldown = std::max(0.f, stompCooldown - dt);
            if (stompCooldown <= 0.f &&
                std::abs(playerPosition.x - dragonPosition.x) <=
                    approachDistance)
            {
                stompTargetPosition = playerPosition;
                stompWindupRemaining = data.stompWindup;
                stompCooldown = data.stompCooldown;
                playAnimation("fire");
            }
            else if (std::abs(playerPosition.x - dragonPosition.x) >
                     approachDistance)
            {
                playAnimation("walk");
            }
            else
            {
                playAnimation("idle");
            }
        }
    }
    else if (phase == 2)
    {
        if (flying)
        {
            flightRemaining -= dt;
            fallingFireballTimer -= dt;
            const float altitude =
                data.flightAltitudeMapY * worldScale;
            flightHeight = std::min(
                altitude,
                flightHeight +
                    altitude /
                        data.flightTransitionDuration *
                        dt);
            moveTowardsPlayer(
                dt,
                data.followDistance * worldScale,
                player);
            dragonPosition = getPosition();
            dragonPosition.y =
                data.spawnMapY * worldScale - flightHeight;
            setPosition(dragonPosition);
            playAnimation("fly");

            if (fallingFireballTimer <= 0.f)
            {
                fireProjectiles.push_back({
                    {
                        playerPosition.x,
                        dragonPosition.y +
                            data.fallingFireballSpawnOffsetY * worldScale
                    },
                    {0.f, data.fallingFireballSpeed * worldScale},
                    data.fallingFireballLifetime,
                    playerPosition.y,
                    data.fallingFireballRadius * worldScale,
                    data.fallingFireballDamage,
                    true
                });
                fallingFireballTimer = data.fallingFireballInterval;
            }
            if (flightRemaining <= 0.f)
            {
                flying = false;
                landingRemaining = data.flightTransitionDuration;
            }
        }
        else if (flightHeight > 0.f)
        {
            landingRemaining = std::max(0.f, landingRemaining - dt);
            const float altitude =
                data.flightAltitudeMapY * worldScale;
            flightHeight = std::max(
                0.f,
                flightHeight -
                    altitude /
                        data.flightTransitionDuration *
                        dt);
            dragonPosition.y =
                data.spawnMapY * worldScale - flightHeight;
            setPosition(dragonPosition);
            playAnimation("fly");
            if (flightHeight <= 0.f)
            {
                landingImpactRemaining = data.landingImpactDuration;
                landingImpactPosition = {
                    dragonPosition.x,
                    data.spawnMapY * worldScale
                };
                landingRemaining = data.landingDuration;
                biteTimer = data.biteAfterLandingDelay;
            }
        }
        else
        {
            bool biteAnimationActive =
                biteWindupRemaining > 0.f ||
                biteImpactRemaining > 0.f;
            moveTowardsPlayer(
                dt,
                data.followDistance * worldScale,
                player);
            dragonPosition = getPosition();
            landingRemaining = std::max(0.f, landingRemaining - dt);
            if (biteWindupRemaining > 0.f)
            {
                playAnimation("attack");
                biteWindupRemaining =
                    std::max(0.f, biteWindupRemaining - dt);
                if (biteWindupRemaining <= 0.f)
                {
                    biteImpactRemaining = data.biteImpactDuration;
                    biteAnimationActive = true;
                    biteImpactPosition = playerPosition;
                    biteTimer = data.biteCooldown;
                    const sf::Vector2f difference =
                        playerPosition - dragonPosition;
                    const bool inFront = isFacingRight()
                        ? difference.x >= 0.f
                        : difference.x <= 0.f;
                    if (inFront &&
                        std::abs(difference.y) <=
                            data.biteVerticalRange * worldScale &&
                        distanceSquared(playerPosition, dragonPosition) <=
                            std::pow(data.biteRange * worldScale, 2.f))
                    {
                        damagePlayer(player, data.biteDamage);
                    }
                }
            }
            else
            {
                biteTimer = std::max(0.f, biteTimer - dt);
                if (biteTimer <= 0.f &&
                    std::abs(playerPosition.x - dragonPosition.x) <=
                        data.biteRange * worldScale)
                {
                    biteWindupRemaining = data.biteWindup;
                }
            }
            if (!biteAnimationActive)
            {
                playAnimation(
                    std::abs(playerPosition.x - dragonPosition.x) >
                            data.followDistance * worldScale
                        ? "walk"
                        : "idle");
            }
            if (landingRemaining <= 0.f)
            {
                flying = true;
                flightRemaining = data.flightDuration;
                fallingFireballTimer = data.fallingFireballInterval;
                biteWindupRemaining = 0.f;
                biteTimer = data.biteCooldown;
            }
        }
    }
    else
    {
        if (breathRemaining <= 0.f &&
            breathWindupRemaining <= 0.f)
        {
            moveTowardsPlayer(
                dt,
                data.followDistance * worldScale,
                player);
            dragonPosition = getPosition();
            playAnimation(
                std::abs(playerPosition.x - dragonPosition.x) >
                        data.followDistance * worldScale
                    ? "walk"
                    : "idle");
        }

        horizontalFireballTimer -= dt;
        if (breathRemaining > 0.f)
        {
            playAnimation("fire");
            breathRemaining = std::max(0.f, breathRemaining - dt);
            if (std::abs(playerPosition.y - dragonPosition.y) <=
                    data.breathVerticalRange * worldScale &&
                ((isFacingRight() &&
                  playerPosition.x >= dragonPosition.x) ||
                 (!isFacingRight() &&
                  playerPosition.x <= dragonPosition.x)))
            {
                if (!breathHit)
                {
                    damagePlayer(player, data.breathDamage);
                    breathHit = true;
                }
                startBurning();
            }
        }
        else if (breathWindupRemaining > 0.f)
        {
            playAnimation("fire");
            breathWindupRemaining -= dt;
            if (breathWindupRemaining <= 0.f)
            {
                breathRemaining = data.breathDuration;
                breathHit = false;
            }
        }
        else
        {
            breathCooldown -= dt;
            if (breathCooldown <= 0.f)
            {
                breathWindupRemaining = data.breathWindup;
                breathCooldown = data.breathCooldown;
            }
        }

        if (horizontalFireballTimer <= 0.f)
        {
            playAnimation("fire");
            const float direction = isFacingRight() ? 1.f : -1.f;
            fireProjectiles.push_back({
                {
                    dragonPosition.x +
                        direction *
                            data.horizontalFireballSpawnOffsetX *
                            worldScale,
                    playerPosition.y
                },
                {
                    direction *
                        data.horizontalFireballSpeed * worldScale,
                    0.f
                },
                data.horizontalFireballLifetime,
                playerPosition.y,
                data.horizontalFireballRadius * worldScale,
                data.horizontalFireballDamage,
                false
            });
            horizontalFireballTimer =
                data.horizontalFireballInterval;
        }
    }

    updateFireEffects(dt, player);
    Enemy::update(dt);
}
