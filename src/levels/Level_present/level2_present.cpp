#include "include/levels/Level_present/level2_present.hpp"

#include "include/GameConfig.hpp"
#include "include/enemies/era2/Tank.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"

#include <algorithm>
#include <filesystem>
#include <memory>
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
    enemyEncounterManager.setProjectileHitCallback(
        [this]()
        {
            playSoundEffect("damage");
        });
    tankDirector.setExplosionCallback(
        [this]()
        {
            playSoundEffect("explosion");
        });
    projectileSystem.setExplosionCallback(
        [this]()
        {
            playSoundEffect("explosion");
        });
    projectileSystem.setProjectileHitCallback(
        [this]()
        {
            playSoundEffect("damage");
        });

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

    const sf::Vector2f bossPosition{
        Level2Config::BossMapX * worldScale,
        Level2Config::BossMapY * worldScale
    };
    auto boss = std::make_unique<MaduroBoss>();
    boss->loadAssets(
        bossPosition,
        worldScale,
        Level2Config::MapImageWidth * worldScale);
    boss->setProjectileCallback(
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
    enemyEncounterManager.addEncounterEnemy(
        std::move(boss),
        bossPosition,
        true);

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

MaduroBoss* Level2Present::getMaduroBoss()
{
    return dynamic_cast<MaduroBoss*>(enemyEncounterManager.getBossEnemy());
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
    const MaduroBoss* boss = getMaduroBoss();
    if (keyPressed == nullptr || playerDefeated ||
        (boss != nullptr && boss->isEscaping()))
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
    MaduroBoss* boss = getMaduroBoss();
    if (boss != nullptr &&
        boss->isEncounterActive() &&
        !boss->isEscaping())
    {
        targets.append(boss);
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
        collisionSystem.getWorldBounds(),
        {},
        [this]()
        {
            playSoundEffect("damage");
        });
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

    MaduroBoss* boss = getMaduroBoss();
    if (boss == nullptr)
    {
        throw std::logic_error(
            "Maduro no está registrado como enemigo del Nivel 2");
    }

    const float dt = std::min(
        std::max(0.f, deltaTime),
        Level2Config::MaximumDeltaTime);
    const float scale = getWorldScale();
    const sf::Vector2f prevPos = player.getPosition();

    // Durante la cinemática de huida se bloquean los controles del jugador
    player.update(dt, !boss->isEscaping());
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
        boss->isEscaping());
    tankDirector.updateBeforeEnemies(
        dt,
        scale,
        player,
        enemyEncounterManager,
        !boss->isEscaping(),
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
        *boss,
        enemyEncounterManager,
        projectileSystem);
    const bool bossEncounterWasActive = boss->isEncounterActive();
    encounterDirector.updateMaduroEncounter(
        scale,
        player,
        enemyEncounterManager,
        collisionSystem.getWorldBounds());
    if (!bossEncounterWasActive && boss->isEncounterActive())
    {
        playSoundEffect("maduro");
    }
    if (boss->isEscaping())
    {
        projectileSystem.clearEnemyProjectiles();
        tearGasSystem.clearFallingBombs();
    }

    enemyEncounterManager.updateEncounterEnemies(
        dt,
        player,
        collisionSystem,
        std::nullopt,
        EnemyEncounterManager::EntryBehavior{8.f, false, true, true},
        {},
        [this](Enemy& enemy)
        {
            const MaduroBoss* removedBoss =
                dynamic_cast<const MaduroBoss*>(&enemy);
            if (removedBoss != nullptr)
            {
                if (!removedBoss->isEscapeFinished())
                {
                    throw std::logic_error(
                        "Maduro fue retirado antes de terminar su huida");
                }
                bossEscaped = true;
                levelCompleted = true;
            }
        });

    if (levelCompleted)
    {
        if (player.isDead())
        {
            playerDefeated = true;
            triggerDefeat();
        }
        else
        {
            triggerVictory();
        }
        return;
    }

    enemyEncounterManager.updateLooseEnemies(
        dt,
        player,
        collisionSystem,
        [this, scale, boss](Enemy& enemy, Player&)
        {
            encounterDirector.prepareGuardForUpdate(
                enemy,
                boss->getPosition(),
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
        [this, boss](Enemy& enemy, Player& controlledPlayer)
        {
            Tank* tank = dynamic_cast<Tank*>(&enemy);
            if (tank != nullptr)
            {
                if (!boss->isEscaping() &&
                    tank->getHp() > 0)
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
            else if (!boss->isEscaping() && enemy.getHp() > 0)
            {
                controlledPlayer.attackTarget(enemy);
            }
        });

    if (!boss->isEscaping())
    {
        if (boss->isEncounterActive())
        {
            player.attackTarget(*boss);
        }

        playerWeaponSystem.updateWeapon(
            player,
            dt,
            weaponSystemConfig,
            !playerDefeated && !boss->isEscaping(),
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
            },
            [this]()
            {
                playSoundEffect("shoot");
            });
        updatePlayerBullets(dt);
        projectileSystem.updateRockets(
            dt,
            scale,
            collisionSystem.getWorldBounds(),
            *boss,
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
}

void Level2Present::drawWorld()
{
    const float scale = getWorldScale();
    tearGasSystem.drawBombs(*window, scale);
    bombSystem.drawPickups(*window, tearGasSystem.getTexture(), scale);
    tearGasSystem.drawClouds(*window, scale);

    std::vector<Entity*> entities;
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    MaduroBoss* boss = getMaduroBoss();
    entities.reserve(looseEnemies.size() + (boss == nullptr ? 1 : 2));
    entities.push_back(&player);
    if (boss != nullptr)
    {
        entities.push_back(boss);
        boss->drawEffects(*window, scale);
    }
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

void Level2Present::drawHud()
{
    PresentLevel2Hud::Data data;
    data.playerHealth = player.getHp();
    data.playerMaximumHealth = player.getMaxHp();
    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        data.ammo = weapon->getAmmo();
    }
    data.carriedBombs = bombSystem.getCarriedCount();
    data.bossEscaping = bossEscaped;
    if (MaduroBoss* boss = getMaduroBoss())
    {
        data.bossEscaping = boss->isEscaping();
        data.bossShieldActive =
            boss->getActiveShieldGuardCount() > 0;
        if (boss->isEncounterActive())
        {
            data.boss = PresentLevel2Hud::Health{
                boss->getHp(),
                boss->getMaxHp()
            };
        }
    }

    Tank* primaryTank =
        tankDirector.getPrimaryTank(enemyEncounterManager);
    if (primaryTank != nullptr && primaryTank->isAlive())
    {
        data.primaryTank = PresentLevel2Hud::Health{
            primaryTank->getHp(),
            primaryTank->getMaxHp()
        };
    }

    Tank* extraTank =
        tankDirector.getTank(enemyEncounterManager, Tank::Slot::Extra);
    if (extraTank != nullptr && extraTank->isAlive())
    {
        data.extraTank = PresentLevel2Hud::Health{
            extraTank->getHp(),
            extraTank->getMaxHp()
        };
    }

    PresentLevel2Hud::draw(*window, data);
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