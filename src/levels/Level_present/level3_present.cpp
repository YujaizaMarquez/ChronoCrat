#include "include/levels/Level_present/level3_present.hpp"
#include "include/GameConfig.hpp"
#include "include/LightningBeamEffect.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include "include/managers/CombatHudRenderer.hpp"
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

sf::FloatRect getMoonWorldRect(const sf::RenderWindow* window)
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

PlayerWeaponSystem::Config makePlayerWeaponSystemConfig(float scale)
{
    return {
        38.f * scale,
        -44.f * scale,
        950.f * scale,
        sf::Color(255, 225, 100),
        GameConfig::Bullet::Radius * scale,
        22.f,
        -38.f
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
    enemyEncounterManager.setProjectileHitCallback(
        [this]()
        {
            playSoundEffect("damage");
        });
    const float scale = getWorldScale();
    configureCollisionSystem(scale);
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
        enemyEncounterManager.hasLooseEnemies())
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
        playerWeaponSystem.clearProjectiles();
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
    const sf::Vector2f previousPlayerPosition = player.getPosition();
    player.update(dt, true);
    collisionSystem.resolveMovement(
        player,
        previousPlayerPosition,
        std::nullopt);

    playerWeaponSystem.updateWeapon(
        player,
        dt,
        makePlayerWeaponSystemConfig(scale),
        true,
        {},
        [this]()
        {
            playSoundEffect("shoot");
        });

    const bool bossFinishedOrDying =
        hasEraGemFragment() || (moonBoss && moonBoss->isDying());

    if (phase == Phase::Earth)
    {
        updateManagedEnemies(
            dt,
            [](const Enemy& enemy)
            {
                return dynamic_cast<const PresentGuard*>(&enemy) != nullptr;
            });
        updateEnemyBeams(dt);
        updateTargetRing(dt, scale);
    }
    else if (!bossFinishedOrDying)
    {
        updateMoonHazards(dt, scale);
        updateManagedEnemies(
            dt,
            [](const Enemy& enemy)
            {
                return dynamic_cast<const PresentGuard*>(&enemy) != nullptr;
            });
        updateMoonAlienSpawning(dt, scale);
    }

    updatePlayerProjectiles(dt);
    if (phase == Phase::Moon && moonBoss)
    {
        if (!bossFinishedOrDying)
        {
            projectileSystem.updateEnemyProjectiles(
                dt,
                player,
                getPlayerHurtbox(),
                getPlayerCenter(),
                getMoonWorldRect(window));
        }
        updateManagedEnemies(
            dt,
            [](const Enemy& enemy)
            {
                return dynamic_cast<const AlienBoss*>(&enemy) != nullptr;
            });
        if (moonBoss == nullptr)
        {
            enemyEncounterManager.clearLooseEnemies();
        }
        if (moonBoss && !moonBoss->isDying())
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
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    renderOrder.reserve(looseEnemies.size() + 1);
    if (phase != Phase::RocketLaunch)
    {
        renderOrder.push_back(&player);
    }
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        renderOrder.push_back(looseEnemies[index].get());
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
        entity->draw(*window);
        if (entity == &player)
        {
            playerWeaponSystem.drawEquippedWeapon(
                player,
                *window,
                makePlayerWeaponSystemConfig(getWorldScale()));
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
    if (phase == Phase::Moon && moonBoss)
    {
        projectileSystem.drawEnemyProjectiles(*window);
    }
    playerWeaponSystem.drawProjectiles(*window);
}

void Level3Present::drawHud()
{
    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        sf::Color(22, 24, 30, 220),
        sf::Color(70, 210, 110),
        sf::Color(180, 185, 195, 180),
        2.f);

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }

    if (moonBoss && !moonBoss->isDying())
    {
        const int bossPhase = moonBoss->getPhase();
        const sf::Vector2u windowSize = window->getSize();
        const sf::Vector2f bossHealthBarSize{
            GameConfig::CombatHud::PlayerHealthBarWidth,
            GameConfig::CombatHud::PlayerHealthBarHeight
        };
        const sf::Vector2f bossHealthBarPosition{
            static_cast<float>(windowSize.x) -
                GameConfig::CombatHud::PlayerHealthBarX -
                bossHealthBarSize.x,
            GameConfig::CombatHud::PlayerHealthBarY
        };
        const sf::Color bossHealthColor = bossPhase == 1
            ? sf::Color(120, 245, 90)
            : bossPhase == 2
                ? sf::Color(255, 195, 65)
                : sf::Color(255, 75, 75);
        CombatHudRenderer::drawHealthBar(
            *window,
            bossHealthBarPosition,
            bossHealthBarSize,
            moonBoss->getHp(),
            moonBoss->getMaxHp(),
            sf::Color(22, 24, 30, 220),
            bossHealthColor,
            sf::Color(180, 185, 195, 180),
            2.f);
        CombatHudRenderer::drawPixelText(
            *window,
            "JEFE LUNAR FASE " + std::to_string(bossPhase),
            {
                bossHealthBarPosition.x + bossHealthBarSize.x * 0.5f,
                bossHealthBarPosition.y + bossHealthBarSize.y + 11.f
            },
            1.5f,
            bossHealthColor);
    }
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

void Level3Present::configureCollisionSystem(float scale)
{
    const bool moonPhase = phase == Phase::Moon;
    const float mapWidth = moonPhase
        ? GameConfig::PresentLevel3::MoonMapImageWidth
        : GameConfig::PresentLevel3::MapImageWidth;
    const float minimumWalkableY = moonPhase
        ? GameConfig::PresentLevel3::MoonWalkableMinimumMapY
        : GameConfig::PresentLevel3::WalkableMinimumMapY;
    const float maximumWalkableY = moonPhase
        ? GameConfig::PresentLevel3::MoonWalkableMaximumMapY
        : GameConfig::PresentLevel3::WalkableMaximumMapY;

    collisionSystem.configure(
        sf::FloatRect(
            {0.f, 0.f},
            {
                mapWidth * scale,
                GameConfig::PresentLevel3::MapImageHeight * scale
            }),
        GameConfig::PresentLevel3::CollisionBodyHalfWidthMap * scale,
        GameConfig::PresentLevel3::CollisionBodyHeightMap * scale,
        minimumWalkableY * scale,
        maximumWalkableY * scale);
    collisionSystem.initializeFromObstacles(nullptr, 0, scale);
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
        enemyEncounterManager.addLooseEnemy(std::move(guard));
    }
}

void Level3Present::updateManagedEnemies(
    float deltaTime,
    const EnemyEncounterManager::ShouldUpdate& shouldUpdate)
{
    enemyEncounterManager.updateLooseEnemies(
        deltaTime,
        player,
        collisionSystem,
        {},
        [this](Enemy& enemy)
        {
            handleManagedEnemyRemoved(enemy);
        },
        [](Enemy& enemy, Player& controlledPlayer)
        {
            if (dynamic_cast<PresentGuard*>(&enemy) != nullptr &&
                !controlledPlayer.isDead() &&
                enemy.getHp() > 0)
            {
                controlledPlayer.attackTarget(enemy);
            }
        },
        shouldUpdate);

}

void Level3Present::handleManagedEnemyRemoved(Enemy& enemy)
{
    if (dynamic_cast<AlienBoss*>(&enemy) != nullptr)
    {
        handleMoonBossRemoved(enemy);
        return;
    }

    if (dynamic_cast<PresentGuard*>(&enemy) == nullptr)
    {
        throw std::logic_error(
            "El gestor removio un enemigo inesperado del nivel 3 del presente");
    }

    const sf::Vector2f deathPosition = enemy.getPosition();
    addWorldCoin(deathPosition, rollPresentCoinValue());
    if (phase == Phase::Earth)
    {
        spawnEnemyDrop(deathPosition);
        return;
    }

    if (phase == Phase::Moon)
    {
        ++moonAlienKillCount;
        if (moonAlienKillCount % 3 == 0)
        {
            auto weaponDrop = std::make_unique<Weapon>();
            weaponDrop->setPosition(deathPosition);
            addWorldItem(std::move(weaponDrop));
        }
        return;
    }

    throw std::logic_error(
        "Se removio un enemigo durante el despegue del cohete");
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

void Level3Present::updatePlayerProjectiles(float deltaTime)
{
    Designar::DynArray<Entity*> targets;
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        if (looseEnemies[index]->getHp() > 0)
        {
            targets.append(looseEnemies[index].get());
        }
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

    playerWeaponSystem.updateProjectiles(
        deltaTime,
        targets,
        noCollisionAreas,
        worldBounds,
        {},
        [this]()
        {
            playSoundEffect("damage");
        });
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
    if (moonBoss != nullptr)
    {
        return;
    }

    const sf::Vector2f spawnPosition{
        GameConfig::PresentLevel3::MoonBossSpawnMapX * scale,
        GameConfig::PresentLevel3::MoonBossSpawnMapY * scale
    };
    const bool facingRight =
        player.getPosition().x >= spawnPosition.x;
    auto boss = std::make_unique<AlienBoss>(
        spawnPosition,
        scale,
        facingRight,
        [this](const sf::Vector2f& muzzle, int damage)
        {
            playSoundEffect("lasershoot");
            spawnEnemyBeam(muzzle, damage, sf::Color(120, 255, 75));
        },
        [this, scale](
            const sf::Vector2f& start,
            const sf::Vector2f& target)
        {
            playSoundEffect("lasershoot");
            projectileSystem.spawnEnemyProjectile(
                start,
                target,
                GameConfig::PresentLevel3::MoonBossShotSpeedMap,
                GameConfig::PresentLevel3::MoonBossShotRadiusMap,
                GameConfig::PresentLevel3::MoonBossShotDamage,
                false,
                sf::Color(150, 255, 85),
                scale,
                GameConfig::PresentLevel3::MoonBossShotLifetime,
                true);
        });
    moonBoss = boss.get();
    enemyEncounterManager.addLooseEnemy(std::move(boss));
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
    std::size_t activeAlienCount = getActiveMoonAlienCount();
    for (std::size_t index = 0;
         index < GameConfig::PresentLevel3::MoonAlienSpawnCount &&
         activeAlienCount <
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
        enemyEncounterManager.addLooseEnemy(std::move(alien));
        ++activeAlienCount;
        ++moonAlienSpawnIndex;
    }
}

void Level3Present::updateMoonAlienSpawning(float deltaTime, float scale)
{
    moonAlienSpawnTimer -= deltaTime;
    if (moonAlienSpawnTimer <= 0.f)
    {
        if (getActiveMoonAlienCount() <
            GameConfig::PresentLevel3::MoonAlienMaxActive)
        {
            spawnMoonAlienWave(scale);
        }
        moonAlienSpawnTimer =
            GameConfig::PresentLevel3::MoonAlienSpawnInterval;
    }
}

std::size_t Level3Present::getActiveMoonAlienCount() const
{
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    std::size_t count = 0;
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        if (dynamic_cast<const PresentGuard*>(looseEnemies[index].get()) !=
            nullptr)
        {
            ++count;
        }
    }
    return count;
}

void Level3Present::handleMoonBossRemoved(Enemy& enemy)
{
    auto* alienBoss = dynamic_cast<AlienBoss*>(&enemy);
    if (alienBoss == nullptr || alienBoss != moonBoss)
    {
        throw std::logic_error(
            "El gestor removio un enemigo inesperado del nivel 3 del presente");
    }

    const float scale = getWorldScale();
    const sf::Vector2f deathPosition = alienBoss->getPosition();
    addWorldCoin(deathPosition, rollPresentCoinValue());

    projectileSystem.clearEnemyProjectiles();
    enemyBeams.clear();
    greenBubbles.clear();
    moonBoss = nullptr;

    if (player.isDead())
    {
        return;
    }

    const sf::Vector2f gemPosition{
        std::clamp(
            deathPosition.x,
            90.f * scale,
            (GameConfig::PresentLevel3::MoonMapImageWidth - 90.f) * scale),
        std::clamp(
            deathPosition.y,
            GameConfig::PresentLevel3::MoonWalkableMinimumMapY * scale,
            GameConfig::PresentLevel3::MoonWalkableMaximumMapY * scale)
    };
    spawnEraGemFragment(
        LevelEra::Present,
        gemPosition,
        GameConfig::Gem::PickupRadius * scale,
        [this]()
        {
            levelCompleted = true;
        });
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
    playerWeaponSystem.clearProjectiles();
    setBackground(
        GameConfig::PresentLevel3::MoonBackgroundPath,
        getMoonWorldBounds(window));
    phase = Phase::Moon;
    configureCollisionSystem(scale);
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
