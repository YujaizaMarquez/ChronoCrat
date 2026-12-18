#include "include/enemies/era2/Tank.hpp"

#include "include/json.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

namespace
{
constexpr float Pi = 3.14159265359f;
}

Tank::Data Tank::Data::loadData(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        throw std::runtime_error(
            "No se pudo abrir la configuracion del tanque: " + path);
    }

    nlohmann::json json;
    file >> json;
    if (!json.is_object())
    {
        throw std::runtime_error(
            "La configuracion del tanque debe ser un objeto JSON: " + path);
    }

    const auto& sprite = json.at("sprite");
    const auto& health = json.at("health");
    const auto& armor = health.at("bulletArmor");
    const auto& movement = json.at("movement");
    const auto& shell = json.at("shell");
    const auto& destruction = json.at("destruction");

    Data data;
    data.sprite = {
        sprite.at("primaryPath").get<std::string>(),
        sprite.at("fallbackPath").get<std::string>(),
        sprite.at("primaryFrameWidth").get<int>(),
        sprite.at("fallbackFrameWidth").get<int>(),
        sprite.at("visualScale").get<float>(),
        sprite.at("animationFrameDuration").get<float>(),
        sprite.at("hitboxWidthScale").get<float>(),
        sprite.at("hitboxHeightScale").get<float>()
    };
    data.health = {
        health.at("maximum").get<int>(),
        health.at("bombHitsToDestroy").get<int>(),
        armor.at("damageMultiplier").get<float>(),
        armor.at("minimumDamage").get<int>(),
        health.at("bulletHitFlashDuration").get<float>(),
        health.at("bombHitFlashDuration").get<float>(),
        health.at("rocketHitFlashDuration").get<float>()
    };
    data.movement = {
        movement.at("speed").get<float>(),
        movement.at("preferredDistance").get<float>(),
        movement.at("minimumDistance").get<float>(),
        movement.at("verticalDeadZone").get<float>(),
        movement.at("verticalSpeedMultiplier").get<float>(),
        movement.at("retreatSpeedMultiplier").get<float>()
    };
    data.shell = {
        shell.at("interval").get<float>(),
        shell.at("initialDelay").get<float>(),
        shell.at("speed").get<float>(),
        shell.at("arcHeight").get<float>(),
        shell.at("visualRadius").get<float>(),
        shell.at("explosionRadius").get<float>(),
        shell.at("explosionDuration").get<float>(),
        shell.at("damage").get<int>(),
        shell.at("minimumFlightDuration").get<float>(),
        shell.at("maximumFlightDuration").get<float>(),
        shell.at("muzzleOffsetXScale").get<float>(),
        shell.at("muzzleOffsetYScale").get<float>()
    };
    data.destruction = {
        destruction.at("radius").get<float>(),
        destruction.at("duration").get<float>()
    };

    if (data.sprite.primaryPath.empty() ||
        data.sprite.fallbackPath.empty() ||
        data.sprite.primaryFrameWidth <= 0 ||
        data.sprite.fallbackFrameWidth <= 0 ||
        data.sprite.visualScale <= 0.f ||
        data.sprite.animationFrameDuration <= 0.f ||
        data.sprite.hitboxWidthScale <= 0.f ||
        data.sprite.hitboxHeightScale <= 0.f ||
        data.health.maximum <= 0 ||
        data.health.bombHitsToDestroy <= 0 ||
        data.health.bulletArmorMultiplier < 0.f ||
        data.health.minimumBulletDamage < 0 ||
        data.health.bulletHitFlashDuration < 0.f ||
        data.health.bombHitFlashDuration < 0.f ||
        data.health.rocketHitFlashDuration < 0.f ||
        data.movement.speed <= 0.f ||
        data.movement.minimumDistance < 0.f ||
        data.movement.preferredDistance < data.movement.minimumDistance ||
        data.movement.verticalDeadZone < 0.f ||
        data.movement.verticalSpeedMultiplier < 0.f ||
        data.movement.retreatSpeedMultiplier < 0.f ||
        data.shell.speed <= 0.f ||
        data.shell.interval <= 0.f ||
        data.shell.initialDelay < 0.f ||
        data.shell.arcHeight < 0.f ||
        data.shell.visualRadius <= 0.f ||
        data.shell.explosionRadius <= 0.f ||
        data.shell.explosionDuration <= 0.f ||
        data.shell.damage < 0 ||
        data.shell.minimumFlightDuration <= 0.f ||
        data.shell.maximumFlightDuration < data.shell.minimumFlightDuration ||
        data.shell.muzzleOffsetXScale < 0.f ||
        data.shell.muzzleOffsetYScale < 0.f ||
        data.destruction.radius <= 0.f ||
        data.destruction.duration <= 0.f)
    {
        throw std::runtime_error(
            "La configuracion del tanque contiene valores invalidos: " + path);
    }

    return data;
}

Tank::Tank(Slot tankSlot, const Data& tankData)
    : slot(tankSlot),
      data(tankData)
{
    setMaxHp(data.health.maximum);
    Entity::setHp(data.health.maximum);
}

void Tank::loadAssets()
{
    const bool hasPrimarySprite =
        std::filesystem::exists(data.sprite.primaryPath);
    const std::string& spritePath = hasPrimarySprite
        ? data.sprite.primaryPath
        : data.sprite.fallbackPath;

    if (!tankTexture.loadFromFile(spritePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la textura del tanque: " + spritePath);
    }

    tankTexture.setSmooth(false);
    const sf::Vector2u texSize = tankTexture.getSize();
    frameHeight = std::max(1, static_cast<int>(texSize.y));
    frameWidth = hasPrimarySprite
        ? data.sprite.primaryFrameWidth
        : data.sprite.fallbackFrameWidth;
    frameWidth = std::min(frameWidth, static_cast<int>(texSize.x));
    const int frameCount = std::max(1, static_cast<int>(texSize.x) / frameWidth);

    tankSprite.emplace(tankTexture);
    tankSprite->setTextureRect(sf::IntRect({0, 0}, {frameWidth, frameHeight}));
    tankSprite->setOrigin({
        static_cast<float>(frameWidth) * 0.5f,
        static_cast<float>(frameHeight)
    });

    tankAnimation.emplace(frameWidth, frameHeight);
    tankAnimation->attachSprite(*tankSprite);
    tankAnimation->addClip(
        "fire",
        0,
        frameCount,
        data.sprite.animationFrameDuration,
        true);
    tankAnimation->play("fire");
}

void Tank::setExplosionCallback(std::function<void()> callback)
{
    explosionCallback = std::move(callback);
}

void Tank::activate(
    const sf::Vector2f& worldPosition,
    float worldScale,
    float minY,
    float maxY,
    float hurtboxWidth,
    float hurtboxHeight)
{
    currentWorldScale = worldScale;
    walkableMinY = minY;
    walkableMaxY = maxY;
    playerHurtboxWidth = hurtboxWidth;
    playerHurtboxHeight = hurtboxHeight;
    setPosition(worldPosition);
    setMaxHp(data.health.maximum);
    Entity::setHp(data.health.maximum);
    active = true;
    destroyedEventPending = false;
    fireTimer = data.shell.initialDelay;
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

void Tank::setFiringEnabled(bool enabled)
{
    firingEnabled = enabled;
}

bool Tank::isAlive() const
{
    return active && getHp() > 0;
}

bool Tank::consumeDestroyedEvent()
{
    if (!destroyedEventPending)
    {
        return false;
    }
    destroyedEventPending = false;
    return true;
}

Tank::Slot Tank::getSlot() const
{
    return slot;
}

bool Tank::isDead() const
{
    return dead && shells.empty() && explosions.empty();
}

bool Tank::shouldResolveWorldCollision() const
{
    return false;
}

float Tank::getSpriteScale() const
{
    return currentWorldScale * data.sprite.visualScale;
}

sf::FloatRect Tank::getHitbox() const
{
    const float s = getSpriteScale();
    const float width =
        static_cast<float>(frameWidth) * s * data.sprite.hitboxWidthScale;
    const float height =
        static_cast<float>(frameHeight) * s * data.sprite.hitboxHeightScale;
    const sf::Vector2f pos = getPosition();
    return sf::FloatRect(
        {pos.x - width * 0.5f, pos.y - height},
        {width, height});
}

void Tank::setHp(int newHp)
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
        data.health.minimumBulletDamage,
        static_cast<int>(
            std::round(
                static_cast<float>(rawDamage) *
                data.health.bulletArmorMultiplier)));
    const int nextHp = std::max(0, current - armoredDamage);
    Entity::setHp(nextHp);
    hitFlashTimer = data.health.bulletHitFlashDuration;

    if (nextHp == 0)
    {
        handleDestruction();
    }
}

void Tank::applyBombDamage()
{
    if (!isAlive())
    {
        return;
    }

    const int bombDamage =
        data.health.maximum / data.health.bombHitsToDestroy;
    const int nextHp = std::max(0, getHp() - bombDamage);
    Entity::setHp(nextHp);
    hitFlashTimer = data.health.bombHitFlashDuration;

    if (nextHp == 0)
    {
        handleDestruction();
    }
}

void Tank::applyRocketDamage()
{
    if (!isAlive())
    {
        return;
    }

    Entity::setHp(0);
    hitFlashTimer = data.health.rocketHitFlashDuration;
    handleDestruction();
}

void Tank::handleDestruction()
{
    const sf::FloatRect box = getHitbox();
    shells.clear();
    explosions.push_back({
        {box.position.x + box.size.x * 0.5f, box.position.y + box.size.y * 0.5f},
        0.f,
        data.destruction.radius,
        data.destruction.duration
    });
    if (explosionCallback)
    {
        explosionCallback();
    }
    active = false;
    destroyedEventPending = true;
}

void Tank::launchShell(const sf::Vector2f& targetFeet, float worldScale)
{
    const sf::Vector2f pos = getPosition();
    const float direction = targetFeet.x < pos.x ? -1.f : 1.f;
    const float s = getSpriteScale();

    const sf::Vector2f start{
        pos.x + direction * static_cast<float>(frameWidth) *
            s * data.shell.muzzleOffsetXScale,
        pos.y - static_cast<float>(frameHeight) *
            s * data.shell.muzzleOffsetYScale
    };

    const sf::Vector2f diff = targetFeet - start;
    const float dist = std::hypot(diff.x, diff.y);
    const float speed = data.shell.speed * worldScale;
    const float duration = std::clamp(
        dist / std::max(1.f, speed),
        data.shell.minimumFlightDuration,
        data.shell.maximumFlightDuration);

    shells.push_back({start, targetFeet, start, 0.f, duration});
}

void Tank::buildBehaviorTree()
{
    auto root = std::make_unique<Selector>();

    auto deathSequence = std::make_unique<Sequence>();
    deathSequence->addChild(std::make_unique<ConditionNode>(
        [](BTContext& context)
        {
            return context.enemy.getHp() <= 0;
        }));
    deathSequence->addChild(std::make_unique<ActionNode>(
        [this](BTContext&)
        {
            dead = true;
            return NodeStatus::Success;
        }));
    root->addChild(std::move(deathSequence));
    root->addChild(std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            move({0.f, 0.f}, context.dt);
            return NodeStatus::Success;
        }));

    behaviorTree = std::move(root);
}

void Tank::updateAdditionalSystems(float deltaTime, Player& player)
{
    updateTank(deltaTime, player);
}

bool Tank::usesBaseMeleeDamage() const
{
    return false;
}

void Tank::updateTank(float deltaTime, Player& player)
{
    const float dt = std::max(0.f, deltaTime);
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
        const float moveStep =
            data.movement.speed * currentWorldScale * dt;

        if (absDx > data.movement.preferredDistance * currentWorldScale)
        {
            pos.x += (dx >= 0.f ? 1.f : -1.f) * moveStep;
        }
        else if (absDx < data.movement.minimumDistance * currentWorldScale)
        {
            pos.x -=
                (dx >= 0.f ? 1.f : -1.f) *
                (moveStep * data.movement.retreatSpeedMultiplier);
        }

        if (std::abs(dy) > data.movement.verticalDeadZone * currentWorldScale)
        {
            pos.y +=
                (dy >= 0.f ? 1.f : -1.f) *
                (moveStep * data.movement.verticalSpeedMultiplier);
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

        if (firingEnabled)
        {
            fireTimer -= dt;
            if (fireTimer <= 0.f)
            {
                launchShell(playerPos, currentWorldScale);
                fireTimer = data.shell.interval;
            }
        }
    }
    const float arcHeight = data.shell.arcHeight * currentWorldScale;
    const float explosionRadius = data.shell.explosionRadius * currentWorldScale;
    const sf::Vector2f playerFeet = player.getPosition();
    const sf::FloatRect playerHurtbox(
        {playerFeet.x - playerHurtboxWidth * 0.5f,
         playerFeet.y - playerHurtboxHeight},
        {playerHurtboxWidth, playerHurtboxHeight});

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
                player.takeHazardDamage(data.shell.damage);
            }

            explosions.push_back({
                shell.target,
                0.f,
                data.shell.explosionRadius,
                data.shell.explosionDuration
            });
            if (explosionCallback)
            {
                explosionCallback();
            }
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

void Tank::draw(sf::RenderWindow& window)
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
        static_cast<float>(getHp()) /
            static_cast<float>(data.health.maximum),
        0.f,
        1.f);
    sf::RectangleShape fill({barWidth * ratio, barHeight});
    fill.setPosition(barPos);
    fill.setFillColor(sf::Color(225, 72, 52));
    window.draw(fill);
}

void Tank::drawEffects(sf::RenderWindow& window, float worldScale) const
{
    const float bombRadius = data.shell.visualRadius * worldScale;

    for (const TankShell& shell : shells)
    {
        const float progress = std::clamp(shell.elapsed / shell.flightDuration, 0.f, 1.f);
        const float telegraphRadius =
            data.shell.explosionRadius * worldScale * (0.35f + 0.65f * progress);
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