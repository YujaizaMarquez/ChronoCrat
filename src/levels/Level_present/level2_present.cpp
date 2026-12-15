#include "include/levels/Level_present/level2_present.hpp"

#include "include/GameConfig.hpp"
#include "include/enemies/era2/Tank.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include "include/managers/CombatHudRenderer.hpp"

#include <algorithm>
#include <filesystem>
#include <memory>
#include <string>
#include <stdexcept>
#include <utility>

namespace
{
namespace Level2Config = GameConfig::PresentLevel2;
constexpr int InitialAmbushEncounterIndex = 0;

float getWorldScaleForWindow(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
        Level2Config::MapImageHeight;
}

LevelWorldBounds buildWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScaleForWindow(window);
    return {
        {0.f, 0.f},
        {
            Level2Config::MapImageWidth * scale,
            Level2Config::MapImageHeight * scale
        }
    };
}

Designar::DynArray<LevelEncounter> createEncounters(
    const sf::RenderWindow* window)
{
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append({
        LevelEncounter::Type::LooseEnemies,
        LevelEncounter::Trigger::AtPosition,
        Level2Config::PlayerStartMapX * getWorldScaleForWindow(window),
        Designar::DynArray<LevelEnemySpawn>()
    });
    return encounters;
}

PresentLevel2EncounterDirector::Config makeEncounterConfig()
{
    return {
        Level2Config::MapImageWidth,
        Level2Config::WalkableMinimumMapY,
        Level2Config::WalkableMaximumMapY,
        Level2Config::PlayerStartMapY,
        Level2Config::BossTriggerDistance,
        Level2Config::BossShieldRingRadiusMapX,
        Level2Config::BossShieldRingRadiusMapY,
        Level2Config::BossShieldFormationSlots
    };
}

PresentLevel2TankDirector::Config makeTankDirectorConfig()
{
    return {
        Level2Config::TankFirstActivationMapX,
        Level2Config::TankFirstSpawnMapX,
        Level2Config::TankPairActivationMapX,
        Level2Config::TankSecondSpawnMapX,
        Level2Config::TankExtraSpawnMapX,
        Level2Config::TankSpawnMapY,
        Level2Config::WalkableMinimumMapY,
        Level2Config::WalkableMaximumMapY,
        Level2Config::PlayerHurtboxWidth,
        Level2Config::PlayerHurtboxHeight,
        Level2Config::TankReinforcementDelay
    };
}

PresentLevel2TearGasSystem::Config makeTearGasConfig()
{
    return {
        Level2Config::MapImageWidth,
        Level2Config::WalkableMinimumMapY,
        Level2Config::WalkableMaximumMapY
    };
}

PlayerWeaponSystem::Config makeWeaponSystemConfig()
{
    return {
        Level2Config::PlayerProjectileSpawnOffsetX,
        Level2Config::PlayerProjectileSpawnOffsetY,
        Level2Config::PlayerProjectileSpeed,
        Level2Config::PlayerProjectileColor,
        GameConfig::Bullet::Radius,
        Level2Config::EquippedWeaponFacingOffset,
        Level2Config::EquippedWeaponHeightOffset
    };
}

std::unique_ptr<Weapon> createRocketLauncher()
{
    const bool hasCustomSprite = std::filesystem::exists(
        Level2Config::RocketLauncherSpritePath);
    return std::make_unique<Weapon>(
        hasCustomSprite
            ? Level2Config::RocketLauncherSpritePath
            : Level2Config::RocketLauncherFallbackSpritePath,
        hasCustomSprite
            ? Level2Config::RocketLauncherPrimaryFrameWidth
            : Level2Config::RocketLauncherFallbackFrameWidth,
        hasCustomSprite
            ? Level2Config::RocketLauncherPrimaryFrameHeight
            : Level2Config::RocketLauncherFallbackFrameHeight,
        hasCustomSprite
            ? Level2Config::RocketLauncherPrimaryVisualScale
            : Level2Config::RocketLauncherFallbackVisualScale,
        PresentLevel2ProjectileSystem::RocketLauncherId,
        Level2Config::RocketLauncherDamage,
        Level2Config::RocketLauncherMagazineCapacity,
        Level2Config::RocketLauncherFireInterval,
        Level2Config::RocketLauncherReloadDuration);
}
}

Level2Present::Level2Present(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          Level2Config::BackgroundPath,
          createEncounters(window),
          buildWorldBounds(window)),
      encounterDirector(makeEncounterConfig()),
      tankDirector(
          makeTankDirectorConfig(),
          Tank::Data::loadData(Level2Config::TankDataPath)),
      tearGasSystem(makeTearGasConfig())
{
    const float scale = getWorldScale();
    configureWorld(scale);
    configurePlayer(scale);
    configureEnemies(scale);
    configureInitialWorldState(scale);
}

void Level2Present::configureWorld(float worldScale)
{
    const LevelWorldBounds bounds = buildWorldBounds(window);
    const sf::FloatRect worldRect(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    const GameConfig::CollisionObstacle busObstacle{
        {
            Level2Config::BusMinimumMapX,
            Level2Config::BusMinimumMapY,
            Level2Config::BusMaximumMapX - Level2Config::BusMinimumMapX,
            Level2Config::BusMaximumMapY - Level2Config::BusMinimumMapY
        },
        Level2Config::BusBlocksMovement,
        Level2Config::BusBlocksProjectiles
    };

    collisionSystem.configure(
        worldRect,
        Level2Config::PlayerHurtboxWidth * 0.5f,
        Level2Config::PlayerHurtboxHeight,
        Level2Config::WalkableMinimumMapY * worldScale,
        Level2Config::WalkableMaximumMapY * worldScale);
    collisionSystem.initializeFromObstacles(&busObstacle, 1, worldScale);
}

void Level2Present::configurePlayer(float worldScale)
{
    player.setPosition({
        Level2Config::PlayerStartMapX * worldScale,
        Level2Config::PlayerStartMapY * worldScale
    });
    player.setVisualScale(Level2Config::PlayerVisualScale);
    player.setCombatStats(
        Level2Config::PlayerMaximumHealth,
        Level2Config::PlayerMeleeDamage,
        Level2Config::PlayerMeleeCooldown);
    weaponSystemConfig = makeWeaponSystemConfig();
}

void Level2Present::configureEnemies(float worldScale)
{
    encounterDirector.setShieldGuardProjectileCallback(
        [this](const sf::Vector2f& muzzle, int damage)
        {
            projectileSystem.spawnEnemyProjectile(
                muzzle,
                getPlayerCenter(),
                Level2Config::ShieldGuardProjectileSpeed,
                Level2Config::ShieldGuardProjectileRadius,
                damage,
                false,
                Level2Config::ShieldGuardProjectileColor,
                getWorldScale());
        });

    maduroBoss.loadAssets(
        {
            Level2Config::BossMapX * worldScale,
            Level2Config::BossMapY * worldScale
        },
        worldScale,
        Level2Config::MapImageWidth * worldScale);
    maduroBoss.setProjectileCallback(
        [this](const sf::Vector2f& muzzle, int damage)
        {
            projectileSystem.spawnEnemyProjectile(
                muzzle,
                getPlayerCenter(),
                Level2Config::BossProjectileSpeed,
                Level2Config::BossProjectileRadius,
                damage,
                false,
                Level2Config::BossProjectileColor,
                getWorldScale());
        });

    auto sniper = std::make_unique<Sniper>(
        sf::Vector2f{
            Level2Config::SniperMapX * worldScale,
            (Level2Config::SniperMapY +
             Level2Config::SniperFeetOffsetMapY) *
                worldScale
        },
        worldScale);
    sniper->setProjectileCallback(
        [this](const sf::Vector2f& muzzle, bool homesIn)
        {
            projectileSystem.spawnEnemyProjectile(
                muzzle,
                getPlayerCenter(),
                homesIn
                    ? Level2Config::SniperHomingProjectileSpeed
                    : Level2Config::SniperRegularProjectileSpeed,
                homesIn
                    ? Level2Config::SniperHomingProjectileRadius
                    : Level2Config::SniperRegularProjectileRadius,
                homesIn
                    ? Level2Config::SniperHomingProjectileDamage
                    : Level2Config::SniperRegularProjectileDamage,
                homesIn,
                homesIn
                    ? Level2Config::SniperHomingProjectileColor
                    : Level2Config::SniperRegularProjectileColor,
                getWorldScale());
        });
    enemyEncounterManager.addLooseEnemy(std::move(sniper));
}

void Level2Present::configureInitialWorldState(float worldScale)
{
    tearGasSystem.loadAssets();
    bombSystem.initialize(worldScale);
    configureDropsAndStarterGear(worldScale);
}

float Level2Present::getWorldScale() const
{
    return getWorldScaleForWindow(window);
}

sf::FloatRect Level2Present::getPlayerHurtbox() const
{
    const sf::Vector2f feet = player.getPosition();
    return sf::FloatRect(
        {
            feet.x - Level2Config::PlayerHurtboxWidth * 0.5f,
            feet.y - Level2Config::PlayerHurtboxHeight
        },
        {
            Level2Config::PlayerHurtboxWidth,
            Level2Config::PlayerHurtboxHeight
        });
}

sf::Vector2f Level2Present::getPlayerCenter() const
{
    const sf::FloatRect box = getPlayerHurtbox();
    return {box.position.x + box.size.x * 0.5f, box.position.y + box.size.y * 0.5f};
}

void Level2Present::configureDropsAndStarterGear(float scale)
{
    // Arma inicial usando el sistema nativo de worldItems de LevelState
    auto starter = std::make_unique<Weapon>();
    starter->setPosition({
        (Level2Config::PlayerStartMapX +
         Level2Config::StarterWeaponOffsetMapX) *
            scale,
        Level2Config::PlayerStartMapY * scale
    });
    addWorldItem(std::move(starter));

    addEnemyDropRule(
        Level2Config::MedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        Level2Config::WeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
    addEnemyDropRule(
        Level2Config::RocketLauncherDropChancePercent,
        []() { return createRocketLauncher(); });
}

Player& Level2Present::getPlayer()
{
    return player;
}

sf::Vector2f Level2Present::getPlayerPosition() const
{
    return player.getPosition();
}

void Level2Present::handleLevelEvent(sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr || playerDefeated || maduroBoss.isEscaping())
    {
        return;
    }

    if (keyPressed->code == sf::Keyboard::Key::E)
    {
        bombSystem.tryPickup(player, getWorldScale());
    }
    else if (keyPressed->code == sf::Keyboard::Key::G)
    {
        bombSystem.throwBomb(
            player,
            getPlayerCenter(),
            getWorldScale(),
            collisionSystem.getWorldBounds());
    }
}

void Level2Present::updatePlayerBullets(float dt)
{
    Designar::DynArray<Entity*> targets;
    if (maduroBoss.isEncounterActive() && !maduroBoss.isEscaping())
    {
        targets.append(&maduroBoss);
    }
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    for (std::size_t enemyIndex = 0;
         enemyIndex < looseEnemies.size();
         ++enemyIndex)
    {
        if (looseEnemies[enemyIndex]->getHp() > 0)
        {
            targets.append(looseEnemies[enemyIndex].get());
        }
    }

    playerWeaponSystem.updateProjectiles(
        dt,
        targets,
        collisionSystem.getProjectileAreas(),
        collisionSystem.getWorldBounds());
}

void Level2Present::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds>)
{
    if (playerDefeated || levelCompleted)
    {
        return;
    }

    const float dt = std::min(
        std::max(0.f, deltaTime),
        Level2Config::MaximumDeltaTime);
    const float scale = getWorldScale();
    const sf::Vector2f prevPos = player.getPosition();

    // Durante la cinemática de huida se bloquean los controles del jugador
    player.update(dt, !maduroBoss.isEscaping());
    collisionSystem.resolveMovement(player, prevPos, std::nullopt);
    const sf::Vector2f pos = player.getPosition();

    if (pos.x != prevPos.x || pos.y != prevPos.y)
    {
        const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
        for (std::size_t enemyIndex = 0;
             enemyIndex < looseEnemies.size();
             ++enemyIndex)
        {
            Sniper* sniper =
                dynamic_cast<Sniper*>(looseEnemies[enemyIndex].get());
            if (sniper != nullptr)
            {
                sniper->activate();
                break;
            }
        }
    }

    tearGasSystem.update(
        dt,
        scale,
        player,
        maduroBoss.isEscaping());
    tankDirector.updateBeforeEnemies(
        dt,
        scale,
        player,
        enemyEncounterManager,
        !maduroBoss.isEscaping(),
        encounterDirector);
    bombSystem.updateRespawn(
        dt,
        scale,
        player,
        tankDirector.hasActiveTanks(enemyEncounterManager),
        collisionSystem.getWorldBounds());
    bombSystem.updateThrownBombs(
        dt,
        scale,
        maduroBoss,
        enemyEncounterManager,
        projectileSystem);
    encounterDirector.updateMaduroEncounter(
        dt,
        scale,
        player,
        maduroBoss,
        enemyEncounterManager,
        collisionSystem.getWorldBounds());
    if (maduroBoss.isEscaping())
    {
        projectileSystem.clearEnemyProjectiles();
        tearGasSystem.clearFallingBombs();
    }

    enemyEncounterManager.updateLooseEnemies(
        dt,
        player,
        collisionSystem,
        [this, scale](Enemy& enemy, Player&)
        {
            encounterDirector.prepareGuardForUpdate(
                enemy,
                maduroBoss.getPosition(),
                scale,
                collisionSystem.getWorldBounds());
        },
        [this](Enemy& enemy)
        {
            if (dynamic_cast<Tank*>(&enemy) == nullptr)
            {
                spawnEnemyDrop(enemy.getPosition());
            }
        },
        [this](Enemy& enemy, Player& controlledPlayer)
        {
            Tank* tank = dynamic_cast<Tank*>(&enemy);
            if (tank != nullptr)
            {
                if (!maduroBoss.isEscaping() && tank->getHp() > 0)
                {
                    controlledPlayer.attackTarget(enemy);
                }
                tankDirector.processTankUpdate(
                    *tank,
                    enemyEncounterManager,
                    [this](const sf::Vector2f& position)
                    {
                        spawnEnemyDrop(position);
                    });
            }
            else if (!maduroBoss.isEscaping() && enemy.getHp() > 0)
            {
                controlledPlayer.attackTarget(enemy);
            }
        });

    if (!maduroBoss.isEscaping())
    {
        if (maduroBoss.isEncounterActive())
        {
            player.attackTarget(maduroBoss);
        }

        playerWeaponSystem.updateWeapon(
            player,
            dt,
            weaponSystemConfig,
            !playerDefeated && !maduroBoss.isEscaping(),
            [this](
                const Weapon& weapon,
                const sf::Vector2f& projectilePosition,
                float direction)
            {
                if (!PresentLevel2ProjectileSystem::isRocketLauncher(weapon))
                {
                    return false;
                }

                projectileSystem.spawnRocket(projectilePosition, direction);
                return true;
            });
        updatePlayerBullets(dt);
        projectileSystem.updateRockets(
            dt,
            scale,
            collisionSystem.getWorldBounds(),
            maduroBoss,
            enemyEncounterManager);
        projectileSystem.updateEnemyProjectiles(
            dt,
            player,
            getPlayerHurtbox(),
            getPlayerCenter(),
            collisionSystem.getWorldBounds());
    }

    projectileSystem.updateExplosions(dt);

    if (player.isDead())
    {
        playerDefeated = true;
        triggerDefeat();
    }
    else if (maduroBoss.isEscapeFinished())
    {
        levelCompleted = true;
        triggerVictory();
    }
}

void Level2Present::drawWorld()
{
    const float scale = getWorldScale();
    tearGasSystem.drawBombs(*window, scale);
    bombSystem.drawPickups(*window, tearGasSystem.getTexture(), scale);
    tearGasSystem.drawClouds(*window, scale);
    maduroBoss.drawEffects(*window, scale);

    std::vector<Entity*> entities;
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    entities.reserve(looseEnemies.size() + 3);
    entities.push_back(&player);
    entities.push_back(&maduroBoss);
    for (std::size_t enemyIndex = 0;
         enemyIndex < looseEnemies.size();
         ++enemyIndex)
    {
        entities.push_back(looseEnemies[enemyIndex].get());
    }

    std::sort(
        entities.begin(),
        entities.end(),
        [](const Entity* a, const Entity* b)
        {
            return a->getPosition().y < b->getPosition().y;
        });

    for (Entity* entity : entities)
    {
        entity->draw(*window);
        if (entity == &player)
        {
            playerWeaponSystem.drawEquippedWeapon(
                player,
                *window,
                weaponSystemConfig);
        }
    }

    playerWeaponSystem.drawProjectiles(*window);

    for (std::size_t enemyIndex = 0;
         enemyIndex < looseEnemies.size();
         ++enemyIndex)
    {
        Tank* tank = dynamic_cast<Tank*>(looseEnemies[enemyIndex].get());
        if (tank != nullptr)
        {
            tank->drawEffects(*window, scale);
        }
    }
    bombSystem.drawThrownBombs(
        *window,
        tearGasSystem.getTexture(),
        scale);
    projectileSystem.draw(*window, scale);
}

void Level2Present::drawAmmoAndBombsHud()
{
    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }

    const sf::Vector2f panelPosition{
        GameConfig::CombatHud::AmmoPanelX,
        GameConfig::CombatHud::AmmoPanelY +
            GameConfig::CombatHud::AmmoPanelHeight + 6.f
    };
    CombatHudRenderer::drawPanel(
        *window,
        panelPosition,
        {
            GameConfig::CombatHud::AmmoPanelWidth,
            GameConfig::CombatHud::AmmoPanelHeight
        },
        GameConfig::CombatHud::AmmoPanelColor);

    CombatHudRenderer::drawPixelText(
        *window,
        "G BOMBAS " + std::to_string(bombSystem.getCarriedCount()),
        {
            panelPosition.x + GameConfig::CombatHud::AmmoPanelWidth * 0.5f,
            panelPosition.y + GameConfig::CombatHud::AmmoPanelHeight * 0.5f
        },
        1.5f,
        GameConfig::CombatHud::AmmoDigitColor);
}

void Level2Present::drawTargetHealthHud(const sf::Vector2u& windowSize)
{
    const sf::Vector2f healthBarSize{
        GameConfig::CombatHud::PlayerHealthBarWidth,
        GameConfig::CombatHud::PlayerHealthBarHeight
    };
    const sf::Vector2f healthBarPosition{
        static_cast<float>(windowSize.x) -
            GameConfig::CombatHud::PlayerHealthBarX - healthBarSize.x,
        GameConfig::CombatHud::PlayerHealthBarY
    };
    const float centerX = static_cast<float>(windowSize.x) * 0.5f;

    if (maduroBoss.isEscaping())
    {
        CombatHudRenderer::drawPanel(
            *window,
            {centerX - 270.f, 47.f},
            {540.f, 62.f},
            sf::Color(20, 14, 18, 225),
            sf::Color(255, 195, 65),
            3.f);

        CombatHudRenderer::drawPixelText(
            *window,
            "MADURO LOGRO ESCAPAR",
            {centerX, 78.f},
            3.2f,
            sf::Color(255, 215, 95));
        return;
    }

    float nextHealthBarY = healthBarPosition.y;
    const auto drawTargetHealthBar = [this, &healthBarPosition, &healthBarSize,
                                      &nextHealthBarY](
                                         int health,
                                         int maximumHealth,
                                         const sf::Color& healthColor,
                                         const char* label,
                                         const sf::Color& labelColor)
    {
        const sf::Vector2f position{
            healthBarPosition.x,
            nextHealthBarY
        };
        CombatHudRenderer::drawHealthBar(
            *window,
            position,
            healthBarSize,
            health,
            maximumHealth,
            sf::Color(22, 24, 30, 220),
            healthColor,
            sf::Color(180, 185, 195, 180),
            2.f);
        CombatHudRenderer::drawPixelText(
            *window,
            label,
            {
                position.x + healthBarSize.x * 0.5f,
                position.y + healthBarSize.y + 11.f
            },
            2.f,
            labelColor);
        nextHealthBarY += healthBarSize.y + 22.f;
    };

    if (maduroBoss.isEncounterActive())
    {
        const bool shieldActive =
            maduroBoss.getActiveShieldGuardCount() > 0;
        drawTargetHealthBar(
            maduroBoss.getHp(),
            maduroBoss.getMaxHp(),
            shieldActive
                ? sf::Color(90, 155, 235)
                : sf::Color(225, 55, 65),
            shieldActive ? "ESCUDO ACTIVO" : "EXPUESTO",
            shieldActive
                ? sf::Color(145, 215, 255)
                : sf::Color(255, 115, 115));
    }

    Tank* primaryTank =
        tankDirector.getPrimaryTank(enemyEncounterManager);
    if (primaryTank != nullptr && primaryTank->isAlive())
    {
        drawTargetHealthBar(
            primaryTank->getHp(),
            primaryTank->getMaxHp(),
            sf::Color(230, 95, 45),
            "TANQUE",
            sf::Color(255, 185, 95));
    }

    Tank* extraTank =
        tankDirector.getTank(enemyEncounterManager, Tank::Slot::Extra);
    if (extraTank != nullptr && extraTank->isAlive())
    {
        drawTargetHealthBar(
            extraTank->getHp(),
            extraTank->getMaxHp(),
            sf::Color(230, 95, 45),
            "TANQUE 2",
            sf::Color(255, 185, 95));
    }
}

void Level2Present::drawHud()
{
    const sf::Vector2u windowSize = window->getSize();

    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        sf::Color(22, 24, 30, 220),
        sf::Color(70, 210, 110),
        sf::Color(180, 185, 195, 180),
        2.f);

    drawAmmoAndBombsHud();
    drawTargetHealthHud(windowSize);
}

void Level2Present::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (encounterIndex != InitialAmbushEncounterIndex ||
        encounter.type != LevelEncounter::Type::LooseEnemies)
    {
        throw std::logic_error(
            "Encuentro inicial inesperado en Level2Present");
    }

    encounterDirector.spawnAmbushGuards(
        enemyEncounterManager,
        getWorldScale(),
        Level2Config::PlayerStartMapX +
            Level2Config::InitialAmbushCenterOffsetMapX,
        Level2Config::InitialAmbushGuardCount);
    completeEncounter(encounterIndex);
}