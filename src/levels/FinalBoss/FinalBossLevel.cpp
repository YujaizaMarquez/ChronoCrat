#include "include/levels/FinalBossLevel.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include "include/levels/FinalBossEffects.hpp"
#include "include/levels/FinalBossHudRenderer.hpp"
#include "include/managers/CombatHudRenderer.hpp"
#include <array.hpp>
#include <stdexcept>
#include <utility>

namespace
{
PlayerWeaponSystem::Config makePlayerWeaponSystemConfig()
{
    return {
        GameConfig::FinalBoss::PlayerBulletSpawnOffsetX,
        GameConfig::FinalBoss::PlayerBulletSpawnOffsetY,
        GameConfig::FinalBoss::PlayerBulletSpeed,
        GameConfig::FinalBoss::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        GameConfig::FinalBoss::EquippedWeaponFacingOffset,
        GameConfig::FinalBoss::EquippedWeaponHeightOffset
    };
}

float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::FinalBoss::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::FinalBoss::MapImageWidth * scale,
            GameConfig::FinalBoss::MapImageHeight * scale
        }
    };
}

}

FinalBossLevel::FinalBossLevel(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::FinalBoss::BackgroundPath,
          FinalBossEncounterDirector::createEncounters(window),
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
    effects.setExplosionCallback(
        [this]()
        {
            playSoundEffect("explosion");
        });

    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(bounds.minimum, bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    collisionSystem.configure(
        worldBounds,
        GameConfig::FinalBoss::BodyHalfWidth * scale,
        0.f,
        GameConfig::FinalBoss::WalkableMinimumMapY * scale,
        GameConfig::FinalBoss::WalkableMaximumMapY * scale);
    collisionSystem.initializeFromObstacles(nullptr, 0, scale);

    player.setPosition({
        GameConfig::FinalBoss::PlayerStartMapX * scale,
        GameConfig::FinalBoss::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::FinalBoss::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::FinalBoss::PlayerAttackDamage,
        GameConfig::FinalBoss::PlayerAttackRange,
        GameConfig::FinalBoss::PlayerAttackCooldown);
    auto starterWeapon = std::make_unique<Weapon>();
    starterWeapon->setPosition({
        player.getPosition().x + GameConfig::FinalBoss::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::FinalBoss::WeaponSpawnOffsetY
    });
    addWorldItem(std::move(starterWeapon));
    setItemPickupRadius(GameConfig::FinalBoss::WeaponPickupRadius);

    addEnemyDropRule(
        GameConfig::FinalBoss::MinionMedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FinalBoss::MinionWeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

Player& FinalBossLevel::getPlayer()
{
    return player;
}

sf::Vector2f FinalBossLevel::getPlayerPosition() const
{
    return player.getPosition();
}

void FinalBossLevel::handleLevelEvent(sf::Event&)
{
}

void FinalBossLevel::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const bool controlsLocked =
        playerDefeated || encounterFlow.shouldLockPlayerControls();
    const sf::Vector2f previousPlayerPosition = player.getPosition();
    player.update(deltaTime, !controlsLocked);
    collisionSystem.resolveMovement(
        player,
        previousPlayerPosition,
        activeArenaBounds);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        if (game != nullptr)
        {
            game->startFinalBossEnding(false);
        }
    }

    if (!encounterFlow.shouldLockPlayerControls())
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

    if (bossEnemy != nullptr)
    {
        encounterFlow.updateIntro(deltaTime, *bossEnemy);
    }

    if (encounterFlow.isDefeatCinematicActive() || encounterFlow.isComplete())
    {
        if (encounterFlow.isDefeatCinematicActive() && bossEnemy != nullptr)
        {
            bossEnemy->updateAI(deltaTime, player);
        }

        const bool defeatCinematicFinished =
            encounterFlow.isDefeatCinematicActive() &&
            encounterFlow.updateDefeatCinematic(deltaTime, effects);
        effects.update(deltaTime);

        if (defeatCinematicFinished && !levelCompleted)
        {
            bossEnemy = nullptr;
            bossStorage.reset();
            enemyEncounterManager.clearEncounterEnemies();
            if (const std::optional<int> completedEncounter =
                    enemyEncounterManager.completeEncounterIfEmpty())
            {
                completeEncounter(*completedEncounter);
            }
            encounterFlow.markComplete();
            levelCompleted = true;
            if (game != nullptr)
            {
                game->completeFinalBoss();
                game->startFinalBossEnding(true);
            }
        }
        return;
    }

    if (bossEnemy != nullptr)
    {
        const sf::Vector2f previousBossPosition = bossEnemy->getPosition();
        if (encounterFlow.isIntroActive())
        {
            bossEnemy->setFacingRight(
                player.getPosition().x >= bossEnemy->getPosition().x);
            bossEnemy->update(deltaTime);
        }
        else
        {
            bossEnemy->updateAI(deltaTime, player);
            collisionSystem.resolveMovement(
                *bossEnemy,
                previousBossPosition,
                activeArenaBounds);
        }

        if (!playerDefeated && !encounterFlow.isIntroActive())
        {
            player.attackTarget(*bossEnemy);
        }

        if (bossEnemy->consumePhaseFlash())
        {
            effects.triggerScreenFlash(sf::Color(215, 75, 255), 0.45f);
        }
        if (bossEnemy->consumeShieldBreakFlash())
        {
            effects.triggerScreenFlash(sf::Color(110, 240, 255), 0.35f);
        }
        if (bossEnemy->consumePortalRequest())
        {
            spawnTemporalPortals(activeArenaBounds);
        }
        if (bossEnemy->getHp() <= 0)
        {
            encounterFlow.beginDefeatCinematic(*bossEnemy);
            bossEnemy->clearAttacks();
            playerWeaponSystem.clearProjectiles();
            effects.clearPortals();
            enemyEncounterManager.clearEncounterEnemies();
            return;
        }
    }

    enemyEncounterManager.updateEncounterEnemies(
        deltaTime,
        player,
        collisionSystem,
        activeArenaBounds,
        EnemyEncounterManager::EntryBehavior{
            GameConfig::FinalBoss::EnemyEntryArrivalDistance,
            false,
            false,
            true
        },
        {},
        [this](Enemy& enemy)
        {
            const sf::Vector2f deathPosition = enemy.getPosition();
            if (bossEnemy != nullptr && bossEnemy->getShieldHp() > 0)
            {
                effects.addShieldDrainPulse(
                    {deathPosition.x, deathPosition.y - 48.f},
                    {bossEnemy->getPosition().x,
                     bossEnemy->getPosition().y - 72.f});
                bossEnemy->damageShield(
                    GameConfig::FinalBoss::MinionShieldDrain);
            }
            spawnEnemyDrop(deathPosition);
        },
        [this](Enemy& enemy, Player& controlledPlayer)
        {
            if (!playerDefeated)
            {
                controlledPlayer.attackTarget(enemy);
            }
        });

    Designar::DynArray<Entity*> targets;
    const auto& encounterEnemies =
        enemyEncounterManager.getEncounterEnemies();
    targets.reserve(encounterEnemies.size() + (bossEnemy != nullptr ? 1 : 0));
    for (std::size_t index = 0; index < encounterEnemies.size(); ++index)
    {
        targets.append(encounterEnemies[index].get());
    }
    if (bossEnemy != nullptr)
    {
        targets.append(bossEnemy);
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
    effects.update(deltaTime);
}

void FinalBossLevel::spawnTemporalPortals(
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    if (bossEnemy == nullptr)
    {
        return;
    }

    auto minionSpawns = encounterDirector.createTemporalMinions(
        bossEnemy->getPhase(),
        enemyEncounterManager.getEncounterEnemies(),
        bossEnemy,
        activeArenaBounds,
        worldBounds,
        window);
    for (std::size_t i = 0; i < minionSpawns.size(); ++i)
    {
        effects.addPortal(
            minionSpawns[i].portalPosition,
            minionSpawns[i].portalColor);
        enemyEncounterManager.addEncounterEnemy(
            std::move(minionSpawns[i].enemy),
            minionSpawns[i].portalPosition);
    }
}

void FinalBossLevel::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (enemyEncounterManager.getActiveEncounterIndex() >= 0 ||
        enemyEncounterManager.hasEncounterEnemies() ||
        bossEnemy != nullptr)
    {
        throw std::logic_error("El combate contra el Jefe Final ya fue iniciado");
    }

    enemyEncounterManager.beginEncounter(encounterIndex);
    std::unique_ptr<FinalBoss> boss =
        encounterDirector.createBoss(encounter, worldBounds, window);
    bossEnemy = boss.get();
    encounterFlow.beginIntro(*bossEnemy);
    bossStorage = std::move(boss);
}

void FinalBossLevel::drawWorld()
{
    effects.drawPortals(*window);

    Designar::DynArray<Entity*> renderOrder;
    const auto& encounterEnemies =
        enemyEncounterManager.getEncounterEnemies();
    renderOrder.reserve(encounterEnemies.size() + (bossEnemy != nullptr ? 1 : 0) + 1);
    renderOrder.append(&player);
    for (std::size_t i = 0; i < encounterEnemies.size(); ++i)
    {
        renderOrder.append(encounterEnemies[i].get());
    }
    if (bossEnemy != nullptr)
    {
        renderOrder.append(bossEnemy);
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

void FinalBossLevel::drawHud()
{
    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        GameConfig::Level1::HealthBarBackground,
        GameConfig::Level1::PlayerHealthBarColor);

    if (bossEnemy != nullptr)
    {
        FinalBossHudRenderer::drawBossHud(
            *window,
            *bossEnemy,
            encounterFlow.getIntroTimeRemaining());
    }

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }

    effects.drawScreenEffects(*window);
}
