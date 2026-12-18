#include "include/enemies/era2/AlienBoss.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
constexpr float Pi = 3.14159265f;
}

AlienBoss::AlienBoss(
    const sf::Vector2f& worldPosition,
    float newWorldScale,
    bool facingRight,
    BeamCallback beamCallback,
    ProjectileCallback projectileCallback)
    : onFireBeam(std::move(beamCallback)),
      onFireProjectile(std::move(projectileCallback)),
      groundPosition(worldPosition),
      worldScale(std::max(0.f, newWorldScale))
{
    if (!onFireBeam || !onFireProjectile)
    {
        throw std::invalid_argument(
            "AlienBoss requiere callbacks para sus ataques a distancia");
    }

    setMaxHp(GameConfig::PresentLevel3::MoonBossHealth);
    Entity::setHp(GameConfig::PresentLevel3::MoonBossHealth);
    setCombatStats(0.f, 0.f, 0, 0.f, GameConfig::Enemy::ExperienceReward);
    setIsBoss(true);
    setFacingRight(facingRight);
    setPosition(worldPosition);

    if (!attackTexture.loadFromFile(
            GameConfig::PresentLevel3::MoonAlienAttackSpritePath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar el sprite del jefe lunar: ") +
            GameConfig::PresentLevel3::MoonAlienAttackSpritePath);
    }
    if (!deathTexture.loadFromFile(
            GameConfig::PresentLevel3::MoonAlienDeathSpritePath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar la muerte del jefe lunar: ") +
            GameConfig::PresentLevel3::MoonAlienDeathSpritePath);
    }

    attackTexture.setSmooth(false);
    deathTexture.setSmooth(false);
    sprite.emplace(attackTexture);
    animation.attachSprite(*sprite);
    animation.addClip("attack", 0, 5, 0.12f, true);
    animation.addClip("death", 0, 5, 0.13f, false);
    animation.play("attack", true);
    updateSprite();
    buildBehaviorTree();
}

bool AlienBoss::isDying() const
{
    return dying;
}

int AlienBoss::getPhase() const
{
    return phase;
}

void AlienBoss::buildBehaviorTree()
{
    behaviorTree = std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            return stepBoss(context.dt, context.player);
        });
}

void AlienBoss::updateAdditionalSystems(float dt, Player& player)
{
    animation.update(std::max(0.f, dt));
    if (getHp() > 0 && !dying && !jumping && !player.isDead())
    {
        player.attackTarget(*this);
    }
}

bool AlienBoss::usesBaseMeleeDamage() const
{
    return false;
}

bool AlienBoss::shouldResolveWorldCollision() const
{
    return !jumping;
}

NodeStatus AlienBoss::stepBoss(float dt, Player& player)
{
    const float safeDt = std::max(0.f, dt);
    if (getHp() <= 0)
    {
        return stepDeath(safeDt, player);
    }

    const float healthFraction =
        static_cast<float>(getHp()) /
        static_cast<float>(std::max(1, getMaxHp()));
    if (phase == 1 &&
        healthFraction <=
            GameConfig::PresentLevel3::MoonBossPhaseTwoHealthFraction)
    {
        phase = 2;
        jumpCooldown = 0.9f;
        jumping = false;
        jumpHeight = 0.f;
    }
    else if (phase == 2 &&
             healthFraction <=
                 GameConfig::PresentLevel3::MoonBossPhaseThreeHealthFraction)
    {
        phase = 3;
        jumpCooldown = 0.6f;
        eyeRayCooldown = 0.8f;
        jumping = false;
        jumpHeight = 0.f;
    }

    if (phase == 1)
    {
        const sf::Vector2f toPlayer = player.getPosition() - groundPosition;
        const float distance = std::hypot(toPlayer.x, toPlayer.y);
        const float keepDistance =
            GameConfig::PresentLevel3::MoonBossKeepDistanceMap * worldScale;
        if (distance > keepDistance)
        {
            const float movement = std::min(
                GameConfig::PresentLevel3::MoonBossChaseSpeedMap *
                    worldScale * safeDt,
                distance - keepDistance);
            groundPosition += (toPlayer / distance) * movement;
            groundPosition.x = std::clamp(
                groundPosition.x,
                100.f * worldScale,
                (GameConfig::PresentLevel3::MoonMapImageWidth - 100.f) *
                    worldScale);
            groundPosition.y = std::clamp(
                groundPosition.y,
                GameConfig::PresentLevel3::MoonWalkableMinimumMapY *
                    worldScale,
                GameConfig::PresentLevel3::MoonWalkableMaximumMapY *
                    worldScale);
        }
    }

    const bool facingRight = player.getPosition().x >= groundPosition.x;
    setFacingRight(facingRight);
    if (phase == 1)
    {
        shotCooldown -= safeDt;
        if (shotCooldown <= 0.f)
        {
            const sf::Vector2f muzzle{
                groundPosition.x + (facingRight ? 35.f : -35.f) * worldScale,
                groundPosition.y - 44.f * worldScale
            };
            const float playerHeight =
                64.f * GameConfig::PresentLevel3::PlayerVisualScale * 0.8f;
            const sf::Vector2f playerCenter{
                player.getPosition().x,
                player.getPosition().y - playerHeight * 0.5f
            };
            const sf::Vector2f direction = playerCenter - muzzle;
            const float distance = std::hypot(direction.x, direction.y);
            if (distance > 0.01f)
            {
                onFireProjectile(muzzle, playerCenter);
            }
            shotCooldown =
                GameConfig::PresentLevel3::MoonBossShotInterval;
        }
    }
    else
    {
        jumpCooldown -= safeDt;
        if (!jumping && jumpCooldown <= 0.f)
        {
            jumping = true;
            jumpTimer = 0.f;
            jumpStart = groundPosition;
            jumpTarget = player.getPosition();
            jumpTarget.x = std::clamp(
                jumpTarget.x,
                100.f * worldScale,
                (GameConfig::PresentLevel3::MoonMapImageWidth - 100.f) *
                    worldScale);
            jumpTarget.y = std::clamp(
                jumpTarget.y,
                GameConfig::PresentLevel3::MoonWalkableMinimumMapY *
                    worldScale,
                GameConfig::PresentLevel3::MoonWalkableMaximumMapY *
                    worldScale);
        }

        if (jumping)
        {
            jumpTimer += safeDt;
            const float progress = std::clamp(
                jumpTimer /
                    GameConfig::PresentLevel3::MoonBossJumpDuration,
                0.f,
                1.f);
            groundPosition = {
                jumpStart.x + (jumpTarget.x - jumpStart.x) * progress,
                jumpStart.y + (jumpTarget.y - jumpStart.y) * progress
            };
            jumpHeight =
                std::sin(progress * Pi) *
                GameConfig::PresentLevel3::MoonBossJumpHeightMap *
                worldScale;

            if (progress >= 1.f)
            {
                groundPosition = jumpTarget;
                jumpHeight = 0.f;
                jumping = false;
                jumpCooldown = phase == 2
                    ? GameConfig::PresentLevel3::MoonBossJumpCooldownPhaseTwo
                    : GameConfig::PresentLevel3::MoonBossJumpCooldownPhaseThree;
                const sf::Vector2f offset =
                    player.getPosition() - groundPosition;
                if (std::hypot(offset.x, offset.y) <=
                    GameConfig::PresentLevel3::MoonBossStompRadiusMap *
                        worldScale)
                {
                    player.takeHazardDamage(
                        GameConfig::PresentLevel3::MoonBossStompDamage);
                }
            }
        }
    }

    if (phase == 3)
    {
        eyeRayCooldown -= safeDt;
        if (eyeRayCooldown <= 0.f)
        {
            const float direction = facingRight ? 1.f : -1.f;
            const sf::Vector2f eyeCenter{
                groundPosition.x + direction * 19.f * worldScale,
                groundPosition.y - jumpHeight - 46.f * worldScale
            };
            onFireBeam(
                {eyeCenter.x, eyeCenter.y - 5.f * worldScale},
                GameConfig::PresentLevel3::MoonBossEyeRayDamage);
            onFireBeam(
                {eyeCenter.x + direction * 5.f * worldScale,
                 eyeCenter.y + 3.f * worldScale},
                GameConfig::PresentLevel3::MoonBossEyeRayDamage);
            eyeRayCooldown =
                GameConfig::PresentLevel3::MoonBossEyeRayInterval;
        }
    }

    setPosition({groundPosition.x, groundPosition.y - jumpHeight});
    updateSprite();
    return NodeStatus::Running;
}

NodeStatus AlienBoss::stepDeath(float dt, Player& player)
{
    if (!dying)
    {
        dying = true;
        deathTimer = 0.f;
        jumpHeight = 0.f;
        jumping = false;
        setPosition(groundPosition);
        if (sprite)
        {
            sprite->setTexture(deathTexture, true);
            animation.play("death", true);
        }
    }

    deathTimer += dt;
    if (sprite)
    {
        sprite->setPosition(groundPosition);
    }

    if (deathTimer >= GameConfig::PresentLevel3::MoonBossDeathDuration)
    {
        return Enemy::stepDeath(0.f, player);
    }
    return NodeStatus::Running;
}

void AlienBoss::updateSprite()
{
    if (!sprite)
    {
        return;
    }

    const float visualScale =
        GameConfig::PresentLevel3::MoonBossVisualScale * worldScale;
    sprite->setScale({visualScale, visualScale});
    animation.setFacingRight(isFacingRight());
    sprite->setPosition(getPosition());
}

void AlienBoss::draw(sf::RenderWindow& window)
{
    if (!sprite)
    {
        return;
    }

    if (jumpHeight > 0.f)
    {
        const float shadowRadius = 60.f * worldScale;
        sf::CircleShape shadow(shadowRadius);
        shadow.setOrigin({shadowRadius, shadowRadius});
        shadow.setScale({1.8f, 0.42f});
        shadow.setPosition(groundPosition);
        shadow.setFillColor(sf::Color(25, 20, 35, 115));
        window.draw(shadow);

        const float warningRadius =
            GameConfig::PresentLevel3::MoonBossStompRadiusMap * worldScale;
        sf::CircleShape warning(warningRadius);
        warning.setOrigin({warningRadius, warningRadius});
        warning.setPosition(jumpTarget);
        warning.setFillColor(sf::Color(255, 75, 35, 35));
        warning.setOutlineColor(sf::Color(255, 125, 45, 205));
        warning.setOutlineThickness(3.f * worldScale);
        window.draw(warning);
    }

    window.draw(*sprite);
}

