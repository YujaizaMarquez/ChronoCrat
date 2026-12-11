#include "include/levels/Level_present/level3_present.hpp"
#include "include/GameConfig.hpp"
#include "include/LightningBeamEffect.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <random>

namespace
{
float getWorldScaleForWindow(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::PresentLevel3::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScaleForWindow(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::PresentLevel3::MapImageWidth * scale,
            GameConfig::PresentLevel3::MapImageHeight * scale
        }
    };
}

LevelWorldBounds getMoonWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScaleForWindow(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::PresentLevel3::MoonMapImageWidth * scale,
            GameConfig::PresentLevel3::MapImageHeight * scale
        }
    };
}

unsigned int rollPresentCoinValue()
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<unsigned int> dist(
        GameConfig::Coin::EnemyDropMinimumValue,
        GameConfig::Coin::EnemyDropMaximumValue);
    return dist(rng);
}
}

Level3Present::Level3Present(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::PresentLevel3::BackgroundPath,
          Designar::DynArray<LevelEncounter>(),
          getWorldBounds(window))
{
    const float scale = getWorldScale();
    player.setPosition({
        GameConfig::PresentLevel3::PlayerStartMapX * scale,
        GameConfig::PresentLevel3::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::PresentLevel3::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::Player::AttackDamage,
        GameConfig::Player::AttackRange,
        GameConfig::Player::AttackCooldown);

    targetRing.position = {
        std::min(
            (GameConfig::PresentLevel3::PlayerStartMapX + 300.f) * scale,
            (GameConfig::PresentLevel3::MapImageWidth - 32.f) * scale),
        (GameConfig::PresentLevel3::PlayerStartMapY - 30.f) * scale
    };

    if (!rocketTexture.loadFromFile(
            GameConfig::PresentLevel3::RocketSpritePath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar el cohete: ") +
            GameConfig::PresentLevel3::RocketSpritePath);
    }
    rocketTexture.setSmooth(false);
    rocketSprite.emplace(rocketTexture);
    rocketSprite->setTextureRect(sf::IntRect({0, 0}, {64, 128}));
    rocketSprite->setOrigin({32.f, 128.f});
    rocketSprite->setScale({
        scale * GameConfig::PresentLevel3::RocketVisualScale,
        scale * GameConfig::PresentLevel3::RocketVisualScale
    });
    rocketPosition = {
        GameConfig::PresentLevel3::RocketMapX * scale,
        GameConfig::PresentLevel3::RocketMapY * scale
    };
    rocketSprite->setPosition(rocketPosition);

    guardTextures.load(
        GameConfig::PresentLevel3::GuardWalkSpritePath,
        GameConfig::PresentLevel3::GuardAttackSpritePath,
        GameConfig::PresentLevel3::GuardAttackSpritePath,
        GameConfig::PresentLevel3::GuardDeathSpritePath);
    spawnGuards(scale);

    for (std::size_t index = 0;
         index < GameConfig::PresentLevel3::MoonBubbleVents.size();
         ++index)
    {
        const GameConfig::MapPoint& vent =
            GameConfig::PresentLevel3::MoonBubbleVents[index];
        bubbleVents.push_back({
            {vent.x * scale, vent.y * scale},
            1.6f + static_cast<float>(index) * 0.45f
        });
    }
    auto starterWeapon = std::make_unique<Weapon>();
    if (!player.addItem(std::move(starterWeapon)))
    {
        throw std::logic_error(
            "No se pudo equipar el arma inicial del nivel 3 del presente");
    }
    setItemPickupRadius(80.f * scale);
    addEnemyDropRule(30, []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(18, []() { return std::make_unique<Weapon>(); });

    for (std::size_t index = 0;
         index < GameConfig::PresentLevel3::FirstMapWeaponDropPositions.size();
         ++index)
    {
        auto weaponDrop = std::make_unique<Weapon>();
        const GameConfig::MapPoint& position =
            GameConfig::PresentLevel3::FirstMapWeaponDropPositions[index];
        weaponDrop->setPosition({
            position.x * scale,
            position.y * scale
        });
        addWorldItem(std::move(weaponDrop));
    }

    auto rocketWeapon = std::make_unique<Weapon>();
    rocketWeapon->setPosition({
        GameConfig::PresentLevel3::RocketWeaponDropMapX * scale,
        GameConfig::PresentLevel3::RocketMapY * scale
    });
    addWorldItem(std::move(rocketWeapon));

    auto rocketMedkit = std::make_unique<Medkit>();
    rocketMedkit->setPosition({
        GameConfig::PresentLevel3::RocketMedkitDropMapX * scale,
        GameConfig::PresentLevel3::RocketMapY * scale
    });
    addWorldItem(std::move(rocketMedkit));
}

Player& Level3Present::getPlayer()
{
    return player;
}

sf::Vector2f Level3Present::getPlayerPosition() const
{
    return player.getPosition();
}

void Level3Present::handleLevelEvent(sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr ||
        keyPressed->code != sf::Keyboard::Key::E ||
        phase != Phase::Earth ||
        !guards.empty())
    {
        return;
    }

    const sf::Vector2f offset = rocketPosition - player.getPosition();
    const float distance = std::hypot(offset.x, offset.y);
    const float interactionRadius =
        GameConfig::PresentLevel3::RocketInteractionRadiusMap *
        getWorldScale();
    if (distance <= interactionRadius)
    {
        phase = Phase::RocketLaunch;
        rocketLaunchTimer = 0.f;
        playerBullets.clear();
        enemyBeams.clear();
    }
}

void Level3Present::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds>)
{
    if (playerDefeated || (levelCompleted && !isWhitePortalOpen()))
    {
        return;
    }

    const float dt = std::min(std::max(0.f, deltaTime), 0.05f);
    const float scale = getWorldScale();
    if (phase == Phase::RocketLaunch)
    {
        updateRocketLaunch(dt, scale);
        return;
    }

    visualTimer += dt;
    player.update(dt, true);

    const float minimumWalkableY = phase == Phase::Moon
        ? GameConfig::PresentLevel3::MoonWalkableMinimumMapY
        : GameConfig::PresentLevel3::WalkableMinimumMapY;
    const float maximumWalkableY = phase == Phase::Moon
        ? GameConfig::PresentLevel3::MoonWalkableMaximumMapY
        : GameConfig::PresentLevel3::WalkableMaximumMapY;
    const float mapWidth = phase == Phase::Moon
        ? GameConfig::PresentLevel3::MoonMapImageWidth
        : GameConfig::PresentLevel3::MapImageWidth;
    player.setPosition({
        std::clamp(
            player.getPosition().x,
            32.f * scale,
            (mapWidth - 32.f) * scale),
        std::clamp(
            player.getPosition().y,
            minimumWalkableY * scale,
            maximumWalkableY * scale)
    });

    updatePlayerWeapon(dt, scale);

    for (std::size_t index = 0;
         phase == Phase::Earth && index < guards.size();)
    {
        PresentGuard& guard = *guards[index];
        guard.updateAI(dt, player);

        sf::Vector2f guardPosition = guard.getPosition();
        guardPosition.x = std::clamp(
            guardPosition.x,
            32.f * scale,
            (GameConfig::PresentLevel3::MapImageWidth - 32.f) * scale);
        guardPosition.y = std::clamp(
            guardPosition.y,
            GameConfig::PresentLevel3::WalkableMinimumMapY * scale,
            GameConfig::PresentLevel3::WalkableMaximumMapY * scale);
        guard.setPosition(guardPosition);

        if (!player.isDead() && guard.getHp() > 0)
        {
            player.attackTarget(guard);
        }

        if (guard.isDead())
        {
            addWorldCoin(guard.getPosition(), rollPresentCoinValue());
            spawnEnemyDrop(guard.getPosition());
            guards.erase(guards.begin() + static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            ++index;
        }
    }

    const bool bossFinishedOrDying =
        hasEraGemFragment() || (moonBoss && moonBoss->dying);

    if (phase == Phase::Earth)
    {
        updateEnemyBeams(dt);
        updateTargetRing(dt, scale);
    }
    else if (!bossFinishedOrDying)
    {
        updateMoonHazards(dt, scale);
        updateMoonAliens(dt, scale);
    }

    updatePlayerBullets(dt);
    if (phase == Phase::Moon && moonBoss)
    {
        if (!bossFinishedOrDying)
        {
            updateAlienShots(dt, scale);
        }
        updateMoonBoss(dt, scale);
        if (moonBoss && !moonBoss->dying)
        {
            updateEnemyBeams(dt);
        }
    }

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
    }
}

void Level3Present::drawWorld()
{
    drawRocket(getWorldScale());
    if (phase == Phase::Moon)
    {
        drawMoonHazards(getWorldScale());
    }

    std::vector<Entity*> renderOrder;
    renderOrder.reserve(guards.size() + moonAliens.size() + 2);
    if (phase != Phase::RocketLaunch)
    {
        renderOrder.push_back(&player);
    }
    for (const std::unique_ptr<PresentGuard>& guard : guards)
    {
        renderOrder.push_back(guard.get());
    }
    for (const std::unique_ptr<PresentGuard>& alien : moonAliens)
    {
        renderOrder.push_back(alien.get());
    }
    if (moonBoss)
    {
        renderOrder.push_back(&moonBoss->target);
    }
    std::sort(
        renderOrder.begin(),
        renderOrder.end(),
        [](const Entity* left, const Entity* right)
        {
            return left->getPosition().y < right->getPosition().y;
        });

    for (Entity* entity : renderOrder)
    {
        if (moonBoss && entity == &moonBoss->target)
        {
            drawMoonBoss(getWorldScale());
        }
        else
        {
            entity->draw(*window);
        }
        if (entity == &player)
        {
            if (Weapon* weapon = player.getEquippedWeapon())
            {
                const float facingOffset =
                    player.isFacingRight() ? 22.f : -22.f;
                weapon->setPosition({
                    player.getPosition().x + facingOffset,
                    player.getPosition().y - 38.f
                });
                weapon->getAnimation().setFacingRight(player.isFacingRight());
                weapon->drawHeld(*window);
            }
        }
    }

    if (phase == Phase::Earth || moonBoss)
    {
        drawEnemyBeams();
    }
    if (phase == Phase::Earth)
    {
        drawTargetRing(getWorldScale());
    }
    if (phase == Phase::Moon)
    {
        drawAlienShots();
    }
    for (const Bullet& bullet : playerBullets)
    {
        bullet.draw(*window);
    }
}

void Level3Present::drawHud()
{
    constexpr sf::Vector2f HealthBarPosition{24.f, 24.f};
    constexpr sf::Vector2f HealthBarSize{220.f, 18.f};

    sf::RectangleShape background(HealthBarSize);
    background.setPosition(HealthBarPosition);
    background.setFillColor(sf::Color(45, 28, 35, 220));
    window->draw(background);

    const float healthRatio = player.getMaxHp() > 0
        ? std::clamp(
              static_cast<float>(player.getHp()) /
                  static_cast<float>(player.getMaxHp()),
              0.f,
              1.f)
        : 0.f;
    sf::RectangleShape health({
        HealthBarSize.x * healthRatio,
        HealthBarSize.y
    });
    health.setPosition(HealthBarPosition);
    health.setFillColor(sf::Color(75, 220, 110));
    window->draw(health);

}

void Level3Present::spawnEncounter(
    int,
    const LevelEncounter&)
{
}

float Level3Present::getWorldScale() const
{
    return getWorldScaleForWindow(window);
}

sf::FloatRect Level3Present::getPlayerHurtbox() const
{
    constexpr float PlayerScale = GameConfig::PresentLevel3::PlayerVisualScale;
    const float width = 64.f * PlayerScale * 0.55f;
    const float height = 64.f * PlayerScale * 0.80f;
    const sf::Vector2f feet = player.getPosition();
    return {{feet.x - width * 0.5f, feet.y - height}, {width, height}};
}

sf::Vector2f Level3Present::getPlayerCenter() const
{
    const sf::FloatRect hurtbox = getPlayerHurtbox();
    return {
        hurtbox.position.x + hurtbox.size.x * 0.5f,
        hurtbox.position.y + hurtbox.size.y * 0.5f
    };
}

void Level3Present::spawnGuards(float scale)
{
    for (std::size_t index = 0;
         index < GameConfig::PresentLevel3::GuardPositions.size();
         ++index)
    {
        const GameConfig::MapPoint& mapPosition =
            GameConfig::PresentLevel3::GuardPositions[index];
        const sf::Vector2f position{
            mapPosition.x * scale,
            mapPosition.y * scale
        };
        auto guard = std::make_unique<PresentGuard>(
            PresentGuard::Role::PursuitShooter,
            guardTextures,
            scale);
        guard->setPosition(position);
        guard->setStaggerCooldown(
            0.7f + 0.5f * static_cast<float>(index));
        guard->setProjectileCallback(
            [this](const sf::Vector2f& muzzle, int damage)
            {
                spawnEnemyBeam(muzzle, damage);
            });
        guards.push_back(std::move(guard));
    }
}

void Level3Present::spawnEnemyBeam(
    const sf::Vector2f& muzzle,
    int damage,
    sf::Color color)
{
    enemyBeams.push_back({
        muzzle,
        getPlayerCenter(),
        0.f,
        GameConfig::FinalBoss::BeamWarningDuration,
        GameConfig::FinalBoss::BeamActiveDuration,
        damage,
        false,
        color
    });
}

void Level3Present::updateEnemyBeams(float deltaTime)
{
    const sf::Vector2f playerCenter = getPlayerCenter();
    for (std::size_t index = 0; index < enemyBeams.size();)
    {
        EnemyBeam& beam = enemyBeams[index];
        beam.timer += deltaTime;
        if (beam.timer >= beam.warningDuration &&
            !beam.hitPlayer &&
            !player.isDead() &&
            LightningBeamEffect::distanceToSegment(
                playerCenter,
                beam.start,
                beam.end) <= GameConfig::FinalBoss::BeamHalfWidth + 18.f)
        {
            player.takeHazardDamage(beam.damage);
            beam.hitPlayer = true;
        }

        if (beam.timer >= beam.warningDuration + beam.activeDuration)
        {
            enemyBeams.erase(
                enemyBeams.begin() + static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            ++index;
        }
    }
}

void Level3Present::drawEnemyBeams()
{
    for (const EnemyBeam& beam : enemyBeams)
    {
        LightningBeamEffect::draw(
            *window,
            beam.start,
            beam.end,
            beam.timer,
            beam.warningDuration,
            beam.activeDuration,
            beam.color,
            visualTimer);
    }
}

void Level3Present::updateTargetRing(float deltaTime, float scale)
{
    const sf::Vector2f playerCenter = getPlayerCenter();
    if (targetRing.locked)
    {
        targetRing.timer += deltaTime;
        if (targetRing.timer >=
            GameConfig::PresentLevel3::TargetRingWarningDuration)
        {
            const sf::Vector2f offset = playerCenter - targetRing.position;
            if (std::hypot(offset.x, offset.y) <=
                GameConfig::PresentLevel3::TargetRingRadiusMap * scale)
            {
                player.takeHazardDamage(
                    GameConfig::PresentLevel3::TargetRingDamage);
            }

            targetRing.locked = false;
            targetRing.timer = 0.f;
            targetRing.cooldown =
                GameConfig::PresentLevel3::TargetRingCooldown;
            targetRing.spawnRight = !targetRing.spawnRight;
            const float spawnOffset =
                (targetRing.spawnRight ? 320.f : -320.f) * scale;
            targetRing.position = {
                std::clamp(
                    playerCenter.x + spawnOffset,
                    24.f * scale,
                    (GameConfig::PresentLevel3::MapImageWidth - 24.f) *
                        scale),
                playerCenter.y
            };
        }
        return;
    }

    targetRing.cooldown = std::max(0.f, targetRing.cooldown - deltaTime);
    if (targetRing.cooldown > 0.f)
    {
        return;
    }

    const sf::Vector2f offset = playerCenter - targetRing.position;
    const float distance = std::hypot(offset.x, offset.y);
    const float lockRadius =
        GameConfig::PresentLevel3::TargetRingRadiusMap * scale;
    const float step =
        GameConfig::PresentLevel3::TargetRingSpeedMap * scale * deltaTime;
    if (distance <= lockRadius + step)
    {
        targetRing.position = playerCenter;
        targetRing.locked = true;
        targetRing.timer = 0.f;
        return;
    }

    targetRing.position += (offset / distance) * step;
    targetRing.position.x = std::clamp(
        targetRing.position.x,
        24.f * scale,
        (GameConfig::PresentLevel3::MapImageWidth - 24.f) * scale);
    targetRing.position.y = std::clamp(
        targetRing.position.y,
        GameConfig::PresentLevel3::WalkableMinimumMapY * scale,
        GameConfig::PresentLevel3::WalkableMaximumMapY * scale);
}

void Level3Present::drawTargetRing(float scale)
{
    const bool blinkOn =
        !targetRing.locked ||
        std::fmod(targetRing.timer * 12.f, 1.f) < 0.5f;
    const sf::Color color = targetRing.locked
        ? sf::Color(255, 45, 45, blinkOn ? 255 : 90)
        : sf::Color(255, 155, 35, 230);
    const float radius =
        GameConfig::PresentLevel3::TargetRingRadiusMap * scale;

    sf::CircleShape ring(radius);
    ring.setOrigin({radius, radius});
    ring.setPosition(targetRing.position);
    ring.setFillColor(sf::Color::Transparent);
    ring.setOutlineColor(color);
    ring.setOutlineThickness(3.f * scale);
    window->draw(ring);

    const float crossLength = radius * 0.4f;
    const float crossThickness = 2.f * scale;
    sf::RectangleShape horizontal({crossLength, crossThickness});
    horizontal.setOrigin({crossLength * 0.5f, crossThickness * 0.5f});
    horizontal.setPosition(targetRing.position);
    horizontal.setFillColor(color);
    window->draw(horizontal);

    sf::RectangleShape vertical({crossThickness, crossLength});
    vertical.setOrigin({crossThickness * 0.5f, crossLength * 0.5f});
    vertical.setPosition(targetRing.position);
    vertical.setFillColor(color);
    window->draw(vertical);
}

void Level3Present::updatePlayerWeapon(float deltaTime, float scale)
{
    Weapon* weapon = player.getEquippedWeapon();
    if (weapon == nullptr)
    {
        return;
    }

    weapon->updateFireCooldown(deltaTime);
    if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
        !weapon->tryFire())
    {
        return;
    }

    const sf::Vector2f playerPosition = player.getPosition();
    const float direction = player.isFacingRight() ? 1.f : -1.f;
    playerBullets.emplace_back(
        sf::Vector2f(
            playerPosition.x + direction * 38.f * scale,
            playerPosition.y - 44.f * scale),
        direction,
        950.f * scale,
        static_cast<int>(weapon->getDamage()),
        sf::Color(255, 225, 100),
        GameConfig::Bullet::Radius * scale,
        weapon->getRangeMultiplier());

    if (weapon->getAmmo() == 0)
    {
        Inventory& inventory = player.getInventory();
        for (std::size_t index = 0; index < inventory.capacity(); ++index)
        {
            if (inventory.get(index) == weapon)
            {
                inventory.removeAt(index);
                player.selectInventorySlot(0);
                break;
            }
        }
    }
}

void Level3Present::updatePlayerBullets(float deltaTime)
{
    Designar::DynArray<Entity*> targets;
    for (const std::unique_ptr<PresentGuard>& guard : guards)
    {
        if (guard->getHp() > 0)
        {
            targets.append(guard.get());
        }
    }
    for (const std::unique_ptr<PresentGuard>& alien : moonAliens)
    {
        if (alien->getHp() > 0)
        {
            targets.append(alien.get());
        }
    }
    if (moonBoss && moonBoss->target.getHp() > 0)
    {
        targets.append(&moonBoss->target);
    }

    const float scale = getWorldScale();
    const float mapWidth = phase == Phase::Moon
        ? GameConfig::PresentLevel3::MoonMapImageWidth
        : GameConfig::PresentLevel3::MapImageWidth;
    const sf::FloatRect worldBounds(
        {0.f, 0.f},
        {
            mapWidth * scale,
            GameConfig::PresentLevel3::MapImageHeight * scale
        });
    static const Designar::DynArray<sf::FloatRect> noCollisionAreas;

    for (std::size_t index = 0; index < playerBullets.size();)
    {
        if (!playerBullets[index].update(
                deltaTime,
                targets,
                noCollisionAreas,
                worldBounds))
        {
            playerBullets.erase(playerBullets.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void Level3Present::updateMoonHazards(float deltaTime, float scale)
{
    for (BubbleVent& vent : bubbleVents)
    {
        vent.cooldown -= deltaTime;
        if (vent.cooldown <= 0.f)
        {
            greenBubbles.push_back({
                vent.position,
                vent.position,
                0.f,
                14.f + static_cast<float>(greenBubbles.size() % 3) * 3.f
            });
            vent.cooldown = GameConfig::PresentLevel3::MoonBubbleInterval;
        }
    }

    const sf::Vector2f playerCenter = getPlayerCenter();
    for (std::size_t index = 0; index < greenBubbles.size();)
    {
        GreenBubble& bubble = greenBubbles[index];
        bubble.age += deltaTime;
        bubble.position.y -=
            GameConfig::PresentLevel3::MoonBubbleRiseSpeedMap *
            scale * deltaTime;
        bubble.position.x = bubble.origin.x +
            std::sin(bubble.age * 2.8f + bubble.origin.x) * 9.f * scale;

        const sf::Vector2f offset = playerCenter - bubble.position;
        const float collisionRadius = (bubble.radius + 22.f) * scale;
        if (std::hypot(offset.x, offset.y) <= collisionRadius)
        {
            player.takeHazardDamage(
                GameConfig::PresentLevel3::MoonBubbleDamage);
            greenBubbles.erase(greenBubbles.begin() +
                               static_cast<std::ptrdiff_t>(index));
        }
        else if (bubble.age >=
                 GameConfig::PresentLevel3::MoonBubbleLifetime)
        {
            greenBubbles.erase(greenBubbles.begin() +
                               static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            ++index;
        }
    }

}

void Level3Present::drawMoonHazards(float scale)
{
    for (const GreenBubble& bubble : greenBubbles)
    {
        const float radius = bubble.radius * scale;
        sf::CircleShape shape(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition(bubble.position);
        shape.setFillColor(sf::Color(50, 255, 90, 90));
        shape.setOutlineColor(sf::Color(100, 255, 120, 230));
        shape.setOutlineThickness(2.f * scale);
        window->draw(shape);

        sf::CircleShape highlight(radius * 0.22f);
        highlight.setOrigin({radius * 0.22f, radius * 0.22f});
        highlight.setPosition({
            bubble.position.x - radius * 0.28f,
            bubble.position.y - radius * 0.3f
        });
        highlight.setFillColor(sf::Color(220, 255, 225, 210));
        window->draw(highlight);
    }

}

void Level3Present::spawnMoonBoss(float scale)
{
    if (moonBossSpawned)
    {
        return;
    }

    moonBoss = std::make_unique<MoonBoss>();
    if (!moonBoss->attackTexture.loadFromFile(
            GameConfig::PresentLevel3::MoonAlienAttackSpritePath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar el sprite del jefe lunar: ") +
            GameConfig::PresentLevel3::MoonAlienAttackSpritePath);
    }
    if (!moonBoss->deathTexture.loadFromFile(
            GameConfig::PresentLevel3::MoonAlienDeathSpritePath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar la muerte del jefe lunar: ") +
            GameConfig::PresentLevel3::MoonAlienDeathSpritePath);
    }

    moonBoss->attackTexture.setSmooth(false);
    moonBoss->deathTexture.setSmooth(false);
    moonBoss->sprite.emplace(moonBoss->attackTexture);
    moonBoss->sprite->setTextureRect(sf::IntRect({0, 0}, {64, 64}));
    moonBoss->sprite->setOrigin({32.f, 64.f});
    moonBoss->groundPosition = {
        GameConfig::PresentLevel3::MoonBossSpawnMapX * scale,
        GameConfig::PresentLevel3::MoonBossSpawnMapY * scale
    };
    moonBoss->target.setPosition(moonBoss->groundPosition);
    const bool facingRight =
        player.getPosition().x >= moonBoss->groundPosition.x;
    moonBoss->target.setFacingRight(facingRight);
    const float visualScale =
        GameConfig::PresentLevel3::MoonBossVisualScale * scale;
    moonBoss->sprite->setScale({
        facingRight ? visualScale : -visualScale,
        visualScale
    });
    moonBoss->sprite->setPosition(moonBoss->groundPosition);
    moonBoss->target.setMaxHp(GameConfig::PresentLevel3::MoonBossHealth);
    moonBoss->target.setHp(GameConfig::PresentLevel3::MoonBossHealth);
    moonBoss->shotCooldown = 0.8f;
    moonBoss->eyeRayCooldown = 1.f;
    moonBossSpawned = true;
}

void Level3Present::spawnMoonAliens(float scale)
{
    alienTextures.load(
        GameConfig::PresentLevel3::MoonAlienWalkSpritePath,
        GameConfig::PresentLevel3::MoonAlienAttackSpritePath,
        GameConfig::PresentLevel3::MoonAlienAttackSpritePath,
        GameConfig::PresentLevel3::MoonAlienDeathSpritePath);

    spawnMoonAlienWave(scale);
    moonAlienSpawnTimer =
        GameConfig::PresentLevel3::MoonAlienSpawnInterval;
}

void Level3Present::spawnMoonAlienWave(float scale)
{
    const std::size_t waveIndex =
        moonAlienSpawnIndex /
        GameConfig::PresentLevel3::MoonAlienSpawnCount;
    const float direction = waveIndex % 2 == 0 ? 1.f : -1.f;
    for (std::size_t index = 0;
         index < GameConfig::PresentLevel3::MoonAlienSpawnCount &&
         moonAliens.size() <
             GameConfig::PresentLevel3::MoonAlienMaxActive;
         ++index)
    {
        const float offset =
            GameConfig::PresentLevel3::MoonAlienSpawnDistanceMap +
            static_cast<float>(index) * 125.f;
        const float spawnX = std::clamp(
            player.getPosition().x + direction * offset * scale,
            32.f * scale,
            (GameConfig::PresentLevel3::MoonMapImageWidth - 32.f) * scale);
        auto alien = std::make_unique<PresentGuard>(
            PresentGuard::Role::AmbushMelee,
            alienTextures,
            scale);
        alien->setPosition({
            spawnX,
            player.getPosition().y
        });
        alien->setGuardVisualScale(
            GameConfig::PresentLevel3::MoonAlienVisualScale);
        alien->setMaxHp(GameConfig::PresentLevel3::MoonAlienHealth);
        alien->setHp(GameConfig::PresentLevel3::MoonAlienHealth);
        alien->setCombatStats(
            1150.f * scale,
            74.f * scale,
            10,
            1.25f,
            40);
        moonAliens.push_back(std::move(alien));
        ++moonAlienSpawnIndex;
    }
}

void Level3Present::updateMoonAliens(float deltaTime, float scale)
{
    for (std::size_t index = 0; index < moonAliens.size();)
    {
        PresentGuard& alien = *moonAliens[index];
        alien.updateAI(deltaTime, player);
        sf::Vector2f position = alien.getPosition();
        position.x = std::clamp(
            position.x,
            32.f * scale,
            (GameConfig::PresentLevel3::MoonMapImageWidth - 32.f) * scale);
        position.y = std::clamp(
            position.y,
            GameConfig::PresentLevel3::MoonWalkableMinimumMapY * scale,
            GameConfig::PresentLevel3::MoonWalkableMaximumMapY * scale);
        alien.setPosition(position);

        if (!player.isDead() && alien.getHp() > 0)
        {
            player.attackTarget(alien);
        }

        if (alien.isDead())
        {
            addWorldCoin(alien.getPosition(), rollPresentCoinValue());
            ++moonAlienKillCount;
            if (moonAlienKillCount % 3 == 0)
            {
                auto weaponDrop = std::make_unique<Weapon>();
                weaponDrop->setPosition(alien.getPosition());
                addWorldItem(std::move(weaponDrop));
            }
            moonAliens.erase(
                moonAliens.begin() + static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            ++index;
        }
    }

    moonAlienSpawnTimer -= deltaTime;
    if (moonAlienSpawnTimer <= 0.f)
    {
        if (moonAliens.size() <
            GameConfig::PresentLevel3::MoonAlienMaxActive)
        {
            spawnMoonAlienWave(scale);
        }
        moonAlienSpawnTimer =
            GameConfig::PresentLevel3::MoonAlienSpawnInterval;
    }
}

void Level3Present::updateMoonBoss(float deltaTime, float scale)
{
    if (!moonBoss)
    {
        return;
    }

    MoonBoss& boss = *moonBoss;
    if (boss.target.getHp() <= 0)
    {
        if (!boss.dying)
        {
            boss.dying = true;
            boss.deathTimer = 0.f;
            boss.jumpHeight = 0.f;
            boss.jumping = false;
            boss.animationFrame = 0;
            boss.animationTimer = 0.f;
            boss.target.setPosition(boss.groundPosition);
            if (boss.sprite)
            {
                boss.sprite->setTexture(boss.deathTexture, true);
                boss.sprite->setTextureRect(sf::IntRect({0, 0}, {64, 64}));
            }
        }

        boss.deathTimer += deltaTime;
        boss.animationTimer += deltaTime;
        if (boss.animationTimer >= 0.13f)
        {
            boss.animationTimer = 0.f;
            boss.animationFrame = std::min(
                4,
                boss.animationFrame + 1);
        }
        if (boss.sprite)
        {
            boss.sprite->setTextureRect(sf::IntRect(
                {boss.animationFrame * 64, 0},
                {64, 64}));
            boss.sprite->setPosition(boss.groundPosition);
        }

        if (boss.deathTimer >=
                GameConfig::PresentLevel3::MoonBossDeathDuration &&
            !boss.rewardGiven)
        {
            boss.rewardGiven = true;
            const sf::Vector2f deathPos = boss.groundPosition;
            addWorldCoin(deathPos, rollPresentCoinValue());

            moonAliens.clear();
            alienShots.clear();
            enemyBeams.clear();
            greenBubbles.clear();

            const sf::Vector2f gemPos{
                std::clamp(
                    deathPos.x,
                    90.f * scale,
                    (GameConfig::PresentLevel3::MoonMapImageWidth - 90.f) * scale),
                std::clamp(
                    deathPos.y,
                    GameConfig::PresentLevel3::MoonWalkableMinimumMapY * scale,
                    GameConfig::PresentLevel3::MoonWalkableMaximumMapY * scale)
            };

            moonBoss.reset();

            if (!player.isDead())
            {
                spawnEraGemFragment(
                    LevelEra::Present,
                    gemPos,
                    GameConfig::Gem::PickupRadius * scale,
                    [this]()
                    {
                        levelCompleted = true;
                    });
            }
        }
        return;
    }

    if (!player.isDead() && !boss.jumping)
    {
        player.attackTarget(boss.target);
    }

    const float healthFraction =
        static_cast<float>(boss.target.getHp()) /
        static_cast<float>(std::max(1, boss.target.getMaxHp()));
    if (boss.phase == 1 &&
        healthFraction <=
            GameConfig::PresentLevel3::MoonBossPhaseTwoHealthFraction)
    {
        boss.phase = 2;
        boss.jumpCooldown = 0.9f;
        boss.jumping = false;
        boss.jumpHeight = 0.f;
    }
    else if (boss.phase == 2 &&
             healthFraction <=
                 GameConfig::PresentLevel3::MoonBossPhaseThreeHealthFraction)
    {
        boss.phase = 3;
        boss.jumpCooldown = 0.6f;
        boss.eyeRayCooldown = 0.8f;
        boss.jumping = false;
        boss.jumpHeight = 0.f;
    }

    boss.animationTimer += deltaTime;
    if (boss.animationTimer >= 0.12f)
    {
        boss.animationTimer = 0.f;
        boss.animationFrame = (boss.animationFrame + 1) % 5;
    }

    if (boss.phase == 1)
    {
        const sf::Vector2f toPlayer =
            player.getPosition() - boss.groundPosition;
        const float distance = std::hypot(toPlayer.x, toPlayer.y);
        const float keepDistance =
            GameConfig::PresentLevel3::MoonBossKeepDistanceMap * scale;
        if (distance > keepDistance)
        {
            const float movement = std::min(
                GameConfig::PresentLevel3::MoonBossChaseSpeedMap *
                    scale * deltaTime,
                distance - keepDistance);
            boss.groundPosition +=
                (toPlayer / distance) * movement;
            boss.groundPosition.x = std::clamp(
                boss.groundPosition.x,
                100.f * scale,
                (GameConfig::PresentLevel3::MoonMapImageWidth - 100.f) *
                    scale);
            boss.groundPosition.y = std::clamp(
                boss.groundPosition.y,
                GameConfig::PresentLevel3::MoonWalkableMinimumMapY * scale,
                GameConfig::PresentLevel3::MoonWalkableMaximumMapY * scale);
        }
    }

    const bool facingRight =
        player.getPosition().x >= boss.groundPosition.x;
    boss.target.setFacingRight(facingRight);

    if (boss.phase == 1)
    {
        boss.shotCooldown -= deltaTime;
        if (boss.shotCooldown <= 0.f)
        {
            const sf::Vector2f muzzle{
                boss.groundPosition.x + (facingRight ? 35.f : -35.f) * scale,
                boss.groundPosition.y - 44.f * scale
            };
            const sf::Vector2f direction = getPlayerCenter() - muzzle;
            const float distance = std::hypot(direction.x, direction.y);
            if (distance > 0.01f)
            {
                alienShots.push_back({
                    muzzle,
                    (direction / distance) *
                        GameConfig::PresentLevel3::MoonBossShotSpeedMap *
                        scale,
                    GameConfig::PresentLevel3::MoonBossShotRadiusMap * scale,
                    4.f,
                    GameConfig::PresentLevel3::MoonBossShotDamage
                });
            }
            boss.shotCooldown =
                GameConfig::PresentLevel3::MoonBossShotInterval;
        }
    }
    else
    {
        boss.jumpCooldown -= deltaTime;
        if (!boss.jumping && boss.jumpCooldown <= 0.f)
        {
            boss.jumping = true;
            boss.jumpTimer = 0.f;
            boss.jumpStart = boss.groundPosition;
            boss.jumpTarget = player.getPosition();
            boss.jumpTarget.x = std::clamp(
                boss.jumpTarget.x,
                100.f * scale,
                (GameConfig::PresentLevel3::MoonMapImageWidth - 100.f) *
                    scale);
            boss.jumpTarget.y = std::clamp(
                boss.jumpTarget.y,
                GameConfig::PresentLevel3::MoonWalkableMinimumMapY * scale,
                GameConfig::PresentLevel3::MoonWalkableMaximumMapY * scale);
        }

        if (boss.jumping)
        {
            boss.jumpTimer += deltaTime;
            const float progress = std::clamp(
                boss.jumpTimer /
                    GameConfig::PresentLevel3::MoonBossJumpDuration,
                0.f,
                1.f);
            boss.groundPosition = {
                boss.jumpStart.x +
                    (boss.jumpTarget.x - boss.jumpStart.x) * progress,
                boss.jumpStart.y +
                    (boss.jumpTarget.y - boss.jumpStart.y) * progress
            };
            boss.jumpHeight =
                std::sin(progress * 3.14159265f) *
                GameConfig::PresentLevel3::MoonBossJumpHeightMap * scale;

            if (progress >= 1.f)
            {
                boss.groundPosition = boss.jumpTarget;
                boss.jumpHeight = 0.f;
                boss.jumping = false;
                boss.jumpCooldown = boss.phase == 2
                    ? GameConfig::PresentLevel3::MoonBossJumpCooldownPhaseTwo
                    : GameConfig::PresentLevel3::MoonBossJumpCooldownPhaseThree;
                const sf::Vector2f offset =
                    player.getPosition() - boss.groundPosition;
                if (std::hypot(offset.x, offset.y) <=
                    GameConfig::PresentLevel3::MoonBossStompRadiusMap *
                        scale)
                {
                    player.takeHazardDamage(
                        GameConfig::PresentLevel3::MoonBossStompDamage);
                }
            }
        }
    }

    if (boss.phase == 3)
    {
        boss.eyeRayCooldown -= deltaTime;
        if (boss.eyeRayCooldown <= 0.f)
        {
            const float direction = facingRight ? 1.f : -1.f;
            const sf::Vector2f eyeCenter{
                boss.groundPosition.x + direction * 19.f * scale,
                boss.groundPosition.y - boss.jumpHeight - 46.f * scale
            };
            spawnEnemyBeam(
                {eyeCenter.x, eyeCenter.y - 5.f * scale},
                GameConfig::PresentLevel3::MoonBossEyeRayDamage,
                sf::Color(120, 255, 75));
            spawnEnemyBeam(
                {eyeCenter.x + direction * 5.f * scale,
                 eyeCenter.y + 3.f * scale},
                GameConfig::PresentLevel3::MoonBossEyeRayDamage,
                sf::Color(120, 255, 75));
            boss.eyeRayCooldown =
                GameConfig::PresentLevel3::MoonBossEyeRayInterval;
        }
    }

    const sf::Vector2f visualPosition{
        boss.groundPosition.x,
        boss.groundPosition.y - boss.jumpHeight
    };
    boss.target.setPosition(visualPosition);
    if (boss.sprite)
    {
        const float visualScale =
            GameConfig::PresentLevel3::MoonBossVisualScale * scale;
        boss.sprite->setTextureRect(sf::IntRect(
            {boss.animationFrame * 64, 0},
            {64, 64}));
        boss.sprite->setScale({
            facingRight ? visualScale : -visualScale,
            visualScale
        });
        boss.sprite->setPosition(visualPosition);
    }
}

void Level3Present::drawMoonBoss(float scale)
{
    if (!moonBoss || !moonBoss->sprite)
    {
        return;
    }

    const MoonBoss& boss = *moonBoss;
    if (boss.jumpHeight > 0.f)
    {
        const float shadowRadius = 60.f * scale;
        sf::CircleShape shadow(shadowRadius);
        shadow.setOrigin({shadowRadius, shadowRadius});
        shadow.setScale({1.8f, 0.42f});
        shadow.setPosition(boss.groundPosition);
        shadow.setFillColor(sf::Color(25, 20, 35, 115));
        window->draw(shadow);

        const float warningRadius =
            GameConfig::PresentLevel3::MoonBossStompRadiusMap * scale;
        sf::CircleShape warning(warningRadius);
        warning.setOrigin({warningRadius, warningRadius});
        warning.setPosition(boss.jumpTarget);
        warning.setFillColor(sf::Color(255, 75, 35, 35));
        warning.setOutlineColor(sf::Color(255, 125, 45, 205));
        warning.setOutlineThickness(3.f * scale);
        window->draw(warning);
    }
    window->draw(*boss.sprite);

    if (boss.dying || boss.target.getHp() <= 0)
    {
        return;
    }

    const float healthRatio = std::clamp(
        static_cast<float>(boss.target.getHp()) /
            static_cast<float>(std::max(1, boss.target.getMaxHp())),
        0.f,
        1.f);
    const float barWidth = 170.f * scale;
    const float barHeight = 10.f * scale;
    const sf::Vector2f barPosition{
        boss.groundPosition.x - barWidth * 0.5f,
        boss.target.getPosition().y -
            64.f * GameConfig::PresentLevel3::MoonBossVisualScale * scale -
            14.f * scale
    };
    sf::RectangleShape background({barWidth, barHeight});
    background.setPosition(barPosition);
    background.setFillColor(sf::Color(30, 20, 35, 225));
    background.setOutlineColor(sf::Color(235, 235, 235, 200));
    background.setOutlineThickness(1.f * scale);
    window->draw(background);

    sf::RectangleShape health({barWidth * healthRatio, barHeight});
    health.setPosition(barPosition);
    health.setFillColor(
        boss.phase == 1
            ? sf::Color(120, 245, 90)
            : boss.phase == 2
                ? sf::Color(255, 195, 65)
                : sf::Color(255, 75, 75));
    window->draw(health);

    for (int segment = 1; segment < 3; ++segment)
    {
        sf::RectangleShape divider({2.f * scale, barHeight + 4.f * scale});
        divider.setPosition({
            barPosition.x + barWidth * static_cast<float>(segment) / 3.f -
                scale,
            barPosition.y - 2.f * scale
        });
        divider.setFillColor(sf::Color(245, 245, 245, 220));
        window->draw(divider);
    }
}

void Level3Present::updateAlienShots(float deltaTime, float scale)
{
    const sf::Vector2f playerCenter = getPlayerCenter();
    for (std::size_t index = 0; index < alienShots.size();)
    {
        AlienShot& shot = alienShots[index];
        shot.position += shot.velocity * deltaTime;
        shot.lifetime -= deltaTime;
        const sf::Vector2f offset = playerCenter - shot.position;
        if (std::hypot(offset.x, offset.y) <= shot.radius + 22.f * scale)
        {
            player.takeHazardDamage(shot.damage);
            alienShots.erase(
                alienShots.begin() + static_cast<std::ptrdiff_t>(index));
        }
        else if (shot.lifetime <= 0.f ||
                 shot.position.x < 0.f ||
                 shot.position.x >
                     GameConfig::PresentLevel3::MoonMapImageWidth * scale)
        {
            alienShots.erase(
                alienShots.begin() + static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            ++index;
        }
    }
}

void Level3Present::drawAlienShots() const
{
    for (const AlienShot& shot : alienShots)
    {
        const float glowRadius = shot.radius * 1.6f;
        sf::CircleShape glow(glowRadius);
        glow.setOrigin({glowRadius, glowRadius});
        glow.setPosition(shot.position);
        glow.setFillColor(sf::Color(80, 255, 70, 65));
        window->draw(glow);

        sf::CircleShape core(shot.radius);
        core.setOrigin({shot.radius, shot.radius});
        core.setPosition(shot.position);
        core.setFillColor(sf::Color(150, 255, 85));
        window->draw(core);
    }
}

void Level3Present::updateRocketLaunch(float deltaTime, float scale)
{
    visualTimer += deltaTime;
    rocketLaunchTimer += deltaTime;
    rocketPosition.y -=
        GameConfig::PresentLevel3::RocketLaunchSpeedMap * scale * deltaTime;
    if (rocketSprite)
    {
        rocketSprite->setPosition(rocketPosition);
    }

    if (rocketLaunchTimer >=
        GameConfig::PresentLevel3::RocketLaunchDuration)
    {
        beginMoonPhase(scale);
    }
}

void Level3Present::beginMoonPhase(float scale)
{
    player.setPosition({
        GameConfig::PresentLevel3::MoonPlayerStartMapX * scale,
        GameConfig::PresentLevel3::MoonPlayerStartMapY * scale
    });
    player.setFacingRight(true);
    targetRing.locked = false;
    enemyBeams.clear();
    playerBullets.clear();
    setBackground(
        GameConfig::PresentLevel3::MoonBackgroundPath,
        getMoonWorldBounds(window));
    phase = Phase::Moon;
    spawnMoonAliens(scale);
    spawnMoonBoss(scale);
}

void Level3Present::drawRocket(float scale)
{
    if (phase == Phase::Moon || !rocketSprite)
    {
        return;
    }

    rocketSprite->setPosition(rocketPosition);
    window->draw(*rocketSprite);
    if (phase != Phase::RocketLaunch)
    {
        return;
    }

    const float flicker = 0.8f + 0.2f * std::sin(visualTimer * 38.f);
    const float flameHeight = 110.f * scale * flicker;
    sf::CircleShape flame(29.f * scale, 3);
    flame.setOrigin({29.f * scale, 29.f * scale});
    flame.setPosition({
        rocketPosition.x,
        rocketPosition.y + 38.f * scale + flameHeight * 0.5f
    });
    flame.setRotation(sf::degrees(180.f));
    flame.setScale({0.7f, flameHeight / (58.f * scale)});
    flame.setFillColor(sf::Color(255, 115, 25, 230));
    window->draw(flame);

    sf::CircleShape core(17.f * scale, 3);
    core.setOrigin({17.f * scale, 17.f * scale});
    core.setPosition({
        rocketPosition.x,
        rocketPosition.y + 42.f * scale + flameHeight * 0.32f
    });
    core.setRotation(sf::degrees(180.f));
    core.setScale({0.7f, 1.1f});
    core.setFillColor(sf::Color(255, 235, 130, 245));
    window->draw(core);
}
