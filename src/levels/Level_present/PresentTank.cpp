#include "include/levels/Level_present/PresentTank.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>

namespace
{
constexpr float TankMoveSpeedMap = 95.f;
constexpr float TankPreferredDistMap = 340.f;
constexpr float TankMinDistMap = 210.f;   
constexpr float Pi = 3.14159265359f;
constexpr char PrimaryTankSprite[] = "assets/level_maduro/tanque_disparando_640x64.png";
constexpr char FallbackTankSprite[] = "assets/level_maduro/francotirador_disparando_320x64.png";

constexpr float TankVisualScaleOnReference = 2.15f;
constexpr float BulletArmorMultiplier = 0.35f;
constexpr int MinimumBulletDamage = 4;

constexpr float ShellInterval = 2.7f;
constexpr float ShellSpeedMap = 520.f;
constexpr float ShellArcHeightMap = 135.f;
constexpr float ShellVisualRadiusMap = 9.f;
constexpr float ShellExplosionRadiusMap = 105.f;
constexpr float ShellExplosionDuration = 0.5f;
constexpr int ShellDamage = 22;

constexpr float DestructionRadiusMap = 260.f;
constexpr float DestructionDuration = 1.25f;
}

PresentTank::PresentTank()
{
    setMaxHp(MaxHealth);
    Entity::setHp(MaxHealth);
}

void PresentTank::loadAssets()
{
    const std::string spritePath =
        std::filesystem::exists(PrimaryTankSprite)
            ? PrimaryTankSprite
            : FallbackTankSprite;

    if (!tankTexture.loadFromFile(spritePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la textura del tanque: " + spritePath);
    }

    tankTexture.setSmooth(false);
    const sf::Vector2u texSize = tankTexture.getSize();
    frameHeight = std::max(1, static_cast<int>(texSize.y));
    frameWidth = (texSize.x >= 640u) ? 128 : frameHeight;
    const int frameCount = std::max(1, static_cast<int>(texSize.x) / frameWidth);

    tankSprite.emplace(tankTexture);
    tankSprite->setTextureRect(sf::IntRect({0, 0}, {frameWidth, frameHeight}));
    tankSprite->setOrigin({
        static_cast<float>(frameWidth) * 0.5f,
        static_cast<float>(frameHeight)
    });

    tankAnimation.emplace(frameWidth, frameHeight);
    tankAnimation->attachSprite(*tankSprite);
    tankAnimation->addClip("fire", 0, frameCount, 0.12f, true);
    tankAnimation->play("fire");
}

void PresentTank::activate(const sf::Vector2f& worldPosition, float worldScale)
{
    currentWorldScale = worldScale;
    setPosition(worldPosition);
    setMaxHp(MaxHealth);
    Entity::setHp(MaxHealth);
    active = true;
    destroyedEventPending = false;
    fireTimer = 1.1f;
    hitFlashTimer = 0.f;
    shells.clear();

    if (tankAnimation)
    {
        tankAnimation->play("fire", true);
    }
    if (tankSprite)
    {
        const float s = getSpriteScale();
        tankSprite->setPosition(worldPosition);
        tankSprite->setScale({-s, s});
    }
}

void PresentTank::deactivate()
{
    active = false;
    shells.clear();
}

bool PresentTank::isActive() const
{
    return active;
}

bool PresentTank::isAlive() const
{
    return active && getHp() > 0;
}

bool PresentTank::consumeDestroyedEvent()
{
    if (!destroyedEventPending)
    {
        return false;
    }
    destroyedEventPending = false;
    return true;
}

float PresentTank::getSpriteScale() const
{
    return currentWorldScale * TankVisualScaleOnReference;
}

sf::FloatRect PresentTank::getHitbox() const
{
    const float s = getSpriteScale();
    const float width = static_cast<float>(frameWidth) * s * 0.85f;
    const float height = static_cast<float>(frameHeight) * s * 0.90f;
    const sf::Vector2f pos = getPosition();
    return sf::FloatRect(
        {pos.x - width * 0.5f, pos.y - height},
        {width, height});
}

void PresentTank::setHp(int newHp)
{
    if (!active)
    {
        return;
    }

    const int current = getHp();
    if (newHp >= current)
    {
        Entity::setHp(newHp);
        return;
    }

    // Balas estándar y cuerpo a cuerpo reducidos por blindaje del tanque
    const int rawDamage = current - newHp;
    const int armoredDamage = std::max(
        MinimumBulletDamage,
        static_cast<int>(std::round(static_cast<float>(rawDamage) * BulletArmorMultiplier)));
    const int nextHp = std::max(0, current - armoredDamage);
    Entity::setHp(nextHp);
    hitFlashTimer = 0.14f;

    if (nextHp == 0)
    {
        handleDestruction();
    }
}

void PresentTank::applyBombDamage()
{
    if (!isAlive())
    {
        return;
    }

    const int nextHp = std::max(0, getHp() - BombDamage);
    Entity::setHp(nextHp);
    hitFlashTimer = 0.22f;

    if (nextHp == 0)
    {
        handleDestruction();
    }
}

void PresentTank::applyRocketDamage()
{
    if (!isAlive())
    {
        return;
    }

    Entity::setHp(0);
    hitFlashTimer = 0.30f;
    handleDestruction();
}

void PresentTank::handleDestruction()
{
    const sf::FloatRect box = getHitbox();
    shells.clear();
    explosions.push_back({
        {box.position.x + box.size.x * 0.5f, box.position.y + box.size.y * 0.5f},
        0.f,
        DestructionRadiusMap,
        DestructionDuration
    });
    active = false;
    destroyedEventPending = true;
}

void PresentTank::launchShell(const sf::Vector2f& targetFeet, float worldScale)
{
    const sf::Vector2f pos = getPosition();
    const float direction = targetFeet.x < pos.x ? -1.f : 1.f;
    const float s = getSpriteScale();

    const sf::Vector2f start{
        pos.x + direction * static_cast<float>(frameWidth) * s * 0.38f,
        pos.y - static_cast<float>(frameHeight) * s * 0.62f
    };

    const sf::Vector2f diff = targetFeet - start;
    const float dist = std::hypot(diff.x, diff.y);
    const float speed = ShellSpeedMap * worldScale;
    const float duration = std::clamp(dist / std::max(1.f, speed), 0.65f, 2.3f);

    shells.push_back({start, targetFeet, start, 0.f, duration});
}

void PresentTank::updateTank(
    float deltaTime,
    float worldScale,
    Player& player,
    const sf::FloatRect& playerHurtbox,
    float walkableMinY,
    float walkableMaxY,
    bool allowFiring)
{
    const float dt = std::max(0.f, deltaTime);
    currentWorldScale = worldScale;
    hitFlashTimer = std::max(0.f, hitFlashTimer - dt);

    if (isAlive() && tankSprite)
    {
        if (tankAnimation)
        {
            tankAnimation->update(dt);
        }

        // Movimiento táctico: avanza si estás lejos, retrocede un poco si te pegas mucho
        sf::Vector2f pos = getPosition();
        const sf::Vector2f playerPos = player.getPosition();
        const float dx = playerPos.x - pos.x;
        const float dy = playerPos.y - pos.y;
        const float absDx = std::abs(dx);
        const float moveStep = TankMoveSpeedMap * worldScale * dt;

        if (absDx > TankPreferredDistMap * worldScale)
        {
            pos.x += (dx >= 0.f ? 1.f : -1.f) * moveStep;
        }
        else if (absDx < TankMinDistMap * worldScale)
        {
            pos.x -= (dx >= 0.f ? 1.f : -1.f) * (moveStep * 0.6f);
        }

        if (std::abs(dy) > 18.f * worldScale)
        {
            pos.y += (dy >= 0.f ? 1.f : -1.f) * (moveStep * 0.45f);
        }
        pos.y = std::clamp(pos.y, walkableMinY, walkableMaxY);
        setPosition(pos);

        const bool facingRight = playerPos.x >= pos.x;
        setFacingRight(facingRight);
        const float s = getSpriteScale();
        tankSprite->setScale({facingRight ? s : -s, s});
        tankSprite->setPosition(pos);
        tankSprite->setColor(
            hitFlashTimer > 0.f ? sf::Color(255, 165, 165) : sf::Color::White);

        if (allowFiring)
        {
            fireTimer -= dt;
            if (fireTimer <= 0.f)
            {
                launchShell(playerPos, worldScale);
                fireTimer = ShellInterval;
            }
        }
    }
    const float arcHeight = ShellArcHeightMap * worldScale;
    const float explosionRadius = ShellExplosionRadiusMap * worldScale;

    for (std::size_t i = 0; i < shells.size();)
    {
        TankShell& shell = shells[i];
        shell.elapsed += dt;
        const float progress = std::clamp(shell.elapsed / shell.flightDuration, 0.f, 1.f);
        shell.position = shell.start + (shell.target - shell.start) * progress;
        shell.position.y -= std::sin(progress * Pi) * arcHeight;

        if (progress >= 1.f)
        {
            const sf::Vector2f closest{
                std::clamp(
                    shell.target.x,
                    playerHurtbox.position.x,
                    playerHurtbox.position.x + playerHurtbox.size.x),
                std::clamp(
                    shell.target.y,
                    playerHurtbox.position.y,
                    playerHurtbox.position.y + playerHurtbox.size.y)
            };
            const sf::Vector2f diff = shell.target - closest;
            if (!player.isDead() &&
                diff.x * diff.x + diff.y * diff.y <= explosionRadius * explosionRadius)
            {
                player.takeHazardDamage(ShellDamage);
            }

            explosions.push_back({
                shell.target,
                0.f,
                ShellExplosionRadiusMap,
                ShellExplosionDuration
            });
            shells.erase(shells.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }

    for (std::size_t i = 0; i < explosions.size();)
    {
        explosions[i].age += dt;
        if (explosions[i].age >= explosions[i].duration)
        {
            explosions.erase(explosions.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }
}

void PresentTank::draw(sf::RenderWindow& window)
{
    if (!isAlive() || !tankSprite)
    {
        return;
    }

    window.draw(*tankSprite);

    // Barra compacta sobre el tanque para ver daño de balas y bombas al instante
    const sf::FloatRect box = getHitbox();
    const float barWidth = std::clamp(box.size.x * 0.72f, 90.f, 180.f);
    const float barHeight = 8.f;
    const sf::Vector2f barPos{
        box.position.x + (box.size.x - barWidth) * 0.5f,
        box.position.y - 16.f
    };

    sf::RectangleShape bg({barWidth, barHeight});
    bg.setPosition(barPos);
    bg.setFillColor(sf::Color(20, 22, 26, 210));
    bg.setOutlineColor(sf::Color(220, 175, 70, 220));
    bg.setOutlineThickness(1.f);
    window.draw(bg);

    const float ratio = std::clamp(
        static_cast<float>(getHp()) / static_cast<float>(MaxHealth),
        0.f,
        1.f);
    sf::RectangleShape fill({barWidth * ratio, barHeight});
    fill.setPosition(barPos);
    fill.setFillColor(sf::Color(225, 72, 52));
    window.draw(fill);
}

void PresentTank::drawEffects(sf::RenderWindow& window, float worldScale) const
{
    const float bombRadius = ShellVisualRadiusMap * worldScale;

    for (const TankShell& shell : shells)
    {
        const float progress = std::clamp(shell.elapsed / shell.flightDuration, 0.f, 1.f);
        const float telegraphRadius =
            ShellExplosionRadiusMap * worldScale * (0.35f + 0.65f * progress);
        sf::CircleShape shadow(telegraphRadius);
        shadow.setOrigin({telegraphRadius, telegraphRadius});
        shadow.setScale({1.f, 0.42f});
        shadow.setPosition(shell.target);
        shadow.setFillColor(sf::Color(220, 50, 35, 35));
        shadow.setOutlineColor(sf::Color(255, 110, 60, 120));
        shadow.setOutlineThickness(2.f * worldScale);
        window.draw(shadow);

        sf::CircleShape body(bombRadius);
        body.setOrigin({bombRadius, bombRadius});
        body.setPosition(shell.position);
        body.setFillColor(sf::Color(46, 42, 36));
        body.setOutlineColor(sf::Color(220, 165, 65));
        body.setOutlineThickness(2.f * worldScale);
        window.draw(body);
    }

    for (const TankExplosion& exp : explosions)
    {
        const float progress = std::clamp(exp.age / exp.duration, 0.f, 1.f);
        const float radius = exp.radiusMap * worldScale * (0.25f + 0.75f * progress);
        const std::uint8_t alpha = static_cast<std::uint8_t>(255.f * (1.f - progress));

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(exp.position);
        outer.setFillColor(sf::Color(230, 78, 28, alpha));
        outer.setOutlineColor(sf::Color(255, 185, 55, alpha));
        outer.setOutlineThickness(4.f * worldScale);
        window.draw(outer);

        const float innerRadius = radius * 0.55f;
        sf::CircleShape inner(innerRadius);
        inner.setOrigin({innerRadius, innerRadius});
        inner.setPosition(exp.position);
        inner.setFillColor(sf::Color(255, 220, 90, alpha));
        window.draw(inner);
    }
}