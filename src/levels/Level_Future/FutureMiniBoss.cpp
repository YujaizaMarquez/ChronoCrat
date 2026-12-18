#include "include/levels/Level_future/FutureMiniBoss.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/shared/Enemy.hpp"
#include "include/enemies/era3/Robot.hpp"
#include "include/managers/CombatHudRenderer.hpp"
#include "include/levels/Level_future/FutureMiniBossHudRenderer.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include <utility>

namespace
{
PlayerWeaponSystem::Config makePlayerWeaponSystemConfig()
{
    return {
        GameConfig::FutureMiniBoss::PlayerBulletSpawnOffsetX,
        GameConfig::FutureMiniBoss::PlayerBulletSpawnOffsetY,
        GameConfig::FutureMiniBoss::PlayerBulletSpeed,
        GameConfig::FutureMiniBoss::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        GameConfig::FutureMiniBoss::EquippedWeaponFacingOffset,
        GameConfig::FutureMiniBoss::EquippedWeaponHeightOffset
    };
}

float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::FutureMiniBoss::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::FutureMiniBoss::MapImageWidth * scale,
            GameConfig::FutureMiniBoss::MapImageHeight * scale
        }
    };
}

}

FutureMiniBoss::FutureMiniBoss(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::FutureMiniBoss::BackgroundPath,
          FutureMiniBossEncounterDirector::createEncounters(window),
          getWorldBounds(window))
{
    enemyEncounterManager.setProjectileHitCallback(
        [this]()
        {
            playSoundEffect("damage");
        });
    enemyEncounterManager.setRobotShotCallback(
        [this]()
        {
            playSoundEffect("lasershoot");
        });

    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(bounds.minimum, bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    collisionSystem.configure(
        worldBounds,
        GameConfig::FutureMiniBoss::BodyHalfWidth * scale,
        0.f,
        GameConfig::FutureMiniBoss::WalkableMinimumMapY * scale,
        GameConfig::FutureMiniBoss::WalkableMaximumMapY * scale);
    collisionSystem.initializeFromObstacles(nullptr, 0, scale);

    for (const GameConfig::MapPoint& coin : GameConfig::FutureMiniBoss::CoinPositions)
    {
        addWorldCoin({coin.x * scale, coin.y * scale});
    }

    player.setPosition({
        GameConfig::FutureMiniBoss::PlayerStartMapX * scale,
        GameConfig::FutureMiniBoss::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::FutureMiniBoss::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::FutureMiniBoss::PlayerAttackDamage,
        GameConfig::FutureMiniBoss::PlayerAttackRange,
        GameConfig::FutureMiniBoss::PlayerAttackCooldown);
    auto starterWeapon = std::make_unique<Weapon>();
    starterWeapon->setPosition({
        player.getPosition().x + GameConfig::FutureMiniBoss::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::FutureMiniBoss::WeaponSpawnOffsetY
    });
    addWorldItem(std::move(starterWeapon));
    setItemPickupRadius(GameConfig::FutureMiniBoss::WeaponPickupRadius);
    configureNormalDrops();
}

void FutureMiniBoss::configureNormalDrops()
{
    clearEnemyDropRules();
    addEnemyDropRule(
        GameConfig::FutureMiniBoss::NormalMedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FutureMiniBoss::NormalWeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

void FutureMiniBoss::configureBossWaveDrops()
{
    clearEnemyDropRules();
    addEnemyDropRule(
        GameConfig::FutureMiniBoss::BossWaveMedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FutureMiniBoss::BossWaveWeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

Player& FutureMiniBoss::getPlayer()
{
    return player;
}

sf::Vector2f FutureMiniBoss::getPlayerPosition() const
{
    return player.getPosition();
}

void FutureMiniBoss::handleLevelEvent(sf::Event&)
{
}

void FutureMiniBoss::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const bool controlsLocked =
        playerDefeated || chavezneitorReinforcement.isDefeatCinematicActive();
    const sf::Vector2f previousPlayerPosition = player.getPosition();
    player.update(deltaTime, !controlsLocked);
    collisionSystem.resolveMovement(
        player,
        previousPlayerPosition,
        activeArenaBounds);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
    }

    if (!chavezneitorReinforcement.isDefeatCinematicActive())
    {
        playerWeaponSystem.updateWeapon(
            player,
            deltaTime,
            makePlayerWeaponSystemConfig(),
            !playerDefeated,
            {},
            [this]()
            {
                playSoundEffect("shoot");
            });
    }

    if (chavezneitorReinforcement.isDefeatCinematicActive())
    {
        const ChavezneitorReinforcement::Events events =
            chavezneitorReinforcement.updateDefeatCinematic(
                deltaTime,
                !hasEraGemFragment());
        if (events.defeatExplosionRequested)
        {
            playSoundEffect("explosion");
            effects.addExplosion(events.effectPosition, 0.42f, 92.f);
        }
        if (events.defeatFinishingFlash)
        {
            effects.triggerScreenFlash(sf::Color(255, 250, 230), 0.35f);
        }

        effects.update(deltaTime);

        if (events.defeatFinished)
        {
            const sf::Vector2f bossPosition =
                chavezneitorReinforcement.getLastPosition();
            chavezneitorReinforcement.finishDefeatCinematic();
            enemyEncounterManager.clearEncounterEnemies();
            if (const std::optional<int> completedEncounter =
                    enemyEncounterManager.completeEncounterIfEmpty())
            {
                completeEncounter(*completedEncounter);
            }
            spawnEraGemFragment(
                LevelEra::Future,
                bossPosition,
                GameConfig::Gem::PickupRadius * getWorldScale(window),
                [this]()
                {
                    levelCompleted = true;
                });
        }
        return;
    }

    const ChavezneitorReinforcement::Events bossEvents =
        chavezneitorReinforcement.update(
            deltaTime,
            player,
            playerDefeated,
            collisionSystem,
            activeArenaBounds);
    if (bossEvents.phaseTwoFlash)
    {
        effects.triggerScreenFlash(
            sf::Color(255, 70, 45),
            GameConfig::Chavezneitor::Phase2FlashDuration);
    }
    if (bossEvents.orbitalStrikeRequested)
    {
        orbitalStrikeSystem.spawn(
            bossEvents.phaseTwo,
            player.getPosition(),
            getWorldScale(window),
            worldBounds,
            activeArenaBounds);
    }
    if (bossEvents.summonRequested)
    {
        encounterDirector.spawnBossReinforcements(
            bossEvents.phaseTwo,
            activeArenaBounds,
            enemyEncounterManager,
            collisionSystem,
            window);
    }
    if (bossEvents.defeatStarted)
    {
        orbitalStrikeSystem.clear();
        playerWeaponSystem.clearProjectiles();
        enemyEncounterManager.clearEncounterEnemies();
        return;
    }

    enemyEncounterManager.updateEncounterEnemies(
        deltaTime,
        player,
        collisionSystem,
        activeArenaBounds,
        EnemyEncounterManager::EntryBehavior{
            GameConfig::FutureMiniBoss::EnemyEntryArrivalDistance,
            false,
            false,
            true
        },
        {},
        [this](Enemy& enemy)
        {
            const int reward = dynamic_cast<Robot*>(&enemy) != nullptr
                ? GameConfig::Robot::ExperienceReward
                : GameConfig::FutureSoldier::ExperienceReward;
            player.addExp(reward);
            spawnEnemyDrop(enemy.getPosition());
        },
        [this](Enemy& enemy, Player& controlledPlayer)
        {
            if (!playerDefeated)
            {
                controlledPlayer.attackTarget(enemy);
            }
        });

    updatePlayerProjectiles(deltaTime);
    orbitalStrikeSystem.update(deltaTime, player, playerDefeated);
    effects.update(deltaTime);

    if (!chavezneitorReinforcement.hasStarted())
    {
        if (const std::optional<int> completedEncounter =
                enemyEncounterManager.completeEncounterIfEmpty())
        {
            completeEncounter(*completedEncounter);
            if (areAllEncountersCompleted() && !levelCompleted && !hasEraGemFragment())
            {
                levelCompleted = true;
                triggerVictory();
            }
        }
    }
}

void FutureMiniBoss::updatePlayerProjectiles(float deltaTime)
{
    Designar::DynArray<Entity*> targets;
    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    Chavezneitor* boss = chavezneitorReinforcement.getBoss();
    targets.reserve(enemies.size() + (boss != nullptr ? 1 : 0));
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        targets.append(enemies[index].get());
    }
    if (boss != nullptr)
    {
        targets.append(boss);
    }

    playerWeaponSystem.updateProjectiles(
        deltaTime,
        targets,
        collisionSystem.getProjectileAreas(),
        worldBounds,
        {},
        [this]()
        {
            playSoundEffect("damage");
        });
}

void FutureMiniBoss::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    std::optional<FutureMiniBossEncounterDirector::BossSpawn> bossSpawn =
        encounterDirector.spawnEncounter(
            encounterIndex,
            encounter,
            enemyEncounterManager,
            collisionSystem,
            window);
    if (!bossSpawn.has_value())
    {
        return;
    }

    bossSpawn->enemy->setProjectileHitCallback(
        [this]()
        {
            playSoundEffect("damage");
        });
    chavezneitorReinforcement.beginEncounter(std::move(*bossSpawn));
    configureBossWaveDrops();
}

void FutureMiniBoss::drawWorld()
{
    orbitalStrikeSystem.draw(*window);

    Designar::DynArray<Entity*> renderOrder;
    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    Chavezneitor* boss = chavezneitorReinforcement.getBoss();
    renderOrder.reserve(enemies.size() + (boss != nullptr ? 1 : 0) + 1);
    renderOrder.append(&player);
    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        renderOrder.append(enemies[i].get());
    }
    if (boss != nullptr)
    {
        renderOrder.append(boss);
    }

    for (std::size_t i = 1; i < renderOrder.size(); ++i)
    {
        Entity* key = renderOrder[i];
        std::size_t j = i;
        while (j > 0 && renderOrder[j - 1]->getPosition().y > key->getPosition().y)
        {
            renderOrder[j] = renderOrder[j - 1];
            --j;
        }
        renderOrder[j] = key;
    }

    for (std::size_t i = 0; i < renderOrder.size(); ++i)
    {
        renderOrder[i]->draw(*window);
        if (renderOrder[i] == &player)
        {
            playerWeaponSystem.drawEquippedWeapon(
                player,
                *window,
                makePlayerWeaponSystemConfig());
        }
    }

    playerWeaponSystem.drawProjectiles(*window);

    effects.drawWorldEffects(*window);
}

void FutureMiniBoss::drawHud()
{
    const sf::Vector2u windowSize = window->getSize();

    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        GameConfig::Level1::HealthBarBackground,
        GameConfig::Level1::PlayerHealthBarColor);

    if (chavezneitorReinforcement.hasStarted() &&
        chavezneitorReinforcement.getBoss() != nullptr)
    {
        FutureMiniBossHudRenderer::drawBossHud(
            *window,
            *chavezneitorReinforcement.getBoss(),
            chavezneitorReinforcement.getIntroTimeRemaining());
    }
    else if (enemyEncounterManager.hasEncounterEnemies())
    {
        const auto& enemies = enemyEncounterManager.getEncounterEnemies();
        CombatHudRenderer::drawHealthBar(
            *window,
            {static_cast<float>(windowSize.x) -
                 GameConfig::Level1::EnemyHealthBarRightOffset,
             GameConfig::Level1::HealthBarMargin},
            {
                GameConfig::Level1::HealthBarWidth,
                GameConfig::Level1::HealthBarHeight
            },
            enemies[0]->getHp(),
            enemies[0]->getMaxHp(),
            GameConfig::Level1::HealthBarBackground,
            GameConfig::Level1::EnemyHealthBarColor);
    }

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }

    effects.drawScreenEffects(*window);
}