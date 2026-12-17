#include "include/levels/Level_future/FutureLevel2.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/era3/Infected.hpp"
#include "include/managers/CombatHudRenderer.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <random>
#include <utility>

namespace
{
PlayerWeaponSystem::Config makePlayerWeaponSystemConfig()
{
    return {
        GameConfig::FutureLevel2::PlayerBulletSpawnOffsetX,
        GameConfig::FutureLevel2::PlayerBulletSpawnOffsetY,
        GameConfig::FutureLevel2::PlayerBulletSpeed,
        GameConfig::FutureLevel2::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        GameConfig::FutureLevel2::EquippedWeaponFacingOffset,
        GameConfig::FutureLevel2::EquippedWeaponHeightOffset
    };
}

float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::FutureLevel2::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::FutureLevel2::MapImageWidth * scale,
            GameConfig::FutureLevel2::MapImageHeight * scale
        }
    };
}

}

FutureLevel2::FutureLevel2(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::FutureLevel2::BackgroundPath,
          FutureLevel2EncounterDirector::createEncounters(window),
          getWorldBounds(window))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(
        bounds.minimum,
        bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    constexpr float footHalfHeight = GameConfig::FutureLevel2::FootHalfHeightMap;
    std::array<
        GameConfig::CollisionObstacle,
        GameConfig::FutureLevel2::VehicleCollisionAreas.size()> collisionObstacles{};
    for (std::size_t index = 0;
         index < GameConfig::FutureLevel2::VehicleCollisionAreas.size();
         ++index)
    {
        GameConfig::Rect obstacle =
            GameConfig::FutureLevel2::VehicleCollisionAreas[index];
        obstacle.y -= footHalfHeight;
        collisionObstacles[index] = {obstacle, true, false};
    }

    collisionSystem.configure(
        worldBounds,
        GameConfig::FutureLevel2::BodyHalfWidth * scale,
        footHalfHeight * 2.f * scale,
        GameConfig::FutureLevel2::WalkableMinimumMapY * scale,
        GameConfig::FutureLevel2::WalkableMaximumMapY * scale);
    collisionSystem.initializeFromObstacles(
        collisionObstacles.data(),
        collisionObstacles.size(),
        scale);

    for (const GameConfig::MapPoint& coin :
         GameConfig::FutureLevel2::CoinPositions)
    {
        addWorldCoin({coin.x * scale, coin.y * scale});
    }
    player.setPosition({
        GameConfig::FutureLevel2::PlayerStartMapX * scale,
        GameConfig::FutureLevel2::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::FutureLevel2::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::FutureLevel2::PlayerAttackDamage,
        GameConfig::FutureLevel2::PlayerAttackRange,
        GameConfig::FutureLevel2::PlayerAttackCooldown);

    for (const auto& barrelPos : GameConfig::FutureLevel2::ExplosiveBarrelPositions)
    {
        explosiveBarrels.append(ExplosiveBarrel(
            {barrelPos.mapX * scale, barrelPos.mapY * scale},
            scale));
    }

    for (std::size_t i = 0; i < GameConfig::FutureLevel2::SandWormPositions.size(); ++i)
    {
        const auto& wormPos = GameConfig::FutureLevel2::SandWormPositions[i];
        giantWorms.append(GiantWorm(
            {wormPos.mapX * scale, wormPos.mapY * scale},
            static_cast<float>(i) * GameConfig::FutureLevel2::WormPhaseStagger,
            scale));
    }

    previousPlayerHp = player.getHp();

    auto starterWeapon = std::make_unique<Weapon>();
    starterWeapon->setPosition({
        player.getPosition().x + GameConfig::FutureLevel2::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::FutureLevel2::WeaponSpawnOffsetY
    });
    addWorldItem(std::move(starterWeapon));
    setItemPickupRadius(GameConfig::FutureLevel2::WeaponPickupRadius);
    addEnemyDropRule(
        GameConfig::FutureLevel2::MedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FutureLevel2::WeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

Player& FutureLevel2::getPlayer()
{
    return player;
}

sf::Vector2f FutureLevel2::getPlayerPosition() const
{
    return player.getPosition();
}

void FutureLevel2::handleLevelEvent(sf::Event&)
{
}

void FutureLevel2::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const sf::Vector2f previousPlayerPosition = player.getPosition();
    player.update(deltaTime, !playerDefeated);
    collisionSystem.resolveMovement(
        player,
        previousPlayerPosition,
        activeArenaBounds);

    playerWeaponSystem.updateWeapon(
        player,
        deltaTime,
        makePlayerWeaponSystemConfig(),
        !playerDefeated);

    enemyEncounterManager.updateEncounterEnemies(
        deltaTime,
        player,
        collisionSystem,
        activeArenaBounds,
        EnemyEncounterManager::EntryBehavior{
            GameConfig::FutureLevel2::EnemyEntryArrivalDistance,
            false,
            false,
            true
        },
        {},
        [this](Enemy& enemy)
        {
            int reward = GameConfig::Infected::BiterExperienceReward;
            if (const auto* infected = dynamic_cast<const Infected*>(&enemy))
            {
                reward = infected->getExperienceReward();
            }
            player.addExp(reward);
            spawnEnemyDrop(enemy.getPosition());
        },
        [this](Enemy& enemy, Player& controlledPlayer)
        {
            if (auto* infected = dynamic_cast<Infected*>(&enemy))
            {
                if (infected->consumeBleedInflicted())
                {
                    controlledPlayer.applyBleedEffect();
                }
            }

            if (!playerDefeated)
            {
                controlledPlayer.attackTarget(enemy);
            }
        });

    updatePlayerProjectiles(deltaTime);
    updateExplosiveBarrels(deltaTime);

    bool damagedByWorm = false;
    for (std::size_t i = 0; i < giantWorms.size(); ++i)
    {
        if (giantWorms[i].update(deltaTime, player, !playerDefeated))
        {
            damagedByWorm = true;
        }
    }

    const bool damagedByBleed = player.didBleedDamageThisUpdate();

    if (player.getHp() < previousPlayerHp)
    {
        if (damagedByWorm)
        {
            damageFlashColor = sf::Color(150, 75, 35);
        }
        else if (damagedByBleed)
        {
            damageFlashColor = sf::Color(185, 35, 130);
        }
        else
        {
            damageFlashColor = sf::Color(220, 30, 30);
        }
        damageFlashTimer = 0.22f;
    }

    previousPlayerHp = player.getHp();
    damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
    }

    if (const std::optional<int> completedEncounter =
            enemyEncounterManager.completeEncounterIfEmpty())
    {
        completeEncounter(*completedEncounter);
        if (areAllEncountersCompleted() && !levelCompleted)
        {
            levelCompleted = true;
            triggerVictory();
        }
    }
}

void FutureLevel2::drawWorld()
{
    for (std::size_t i = 0; i < giantWorms.size(); ++i)
    {
        giantWorms[i].drawBurrow(*window);
    }
    for (std::size_t i = 0; i < explosiveBarrels.size(); ++i)
    {
        explosiveBarrels[i].drawBarrel(*window);
    }
    for (std::size_t i = 0; i < explosiveBarrels.size(); ++i)
    {
        explosiveBarrels[i].drawExplosion(*window);
    }

    struct RenderItem
    {
        float sortY;
        Entity* entity;
        const GiantWorm* worm;
    };

    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    Designar::DynArray<RenderItem> renderOrder;
    renderOrder.reserve(enemies.size() + giantWorms.size() + 1);
    renderOrder.append({player.getPosition().y, &player, nullptr});
    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        renderOrder.append({enemies[i]->getPosition().y, enemies[i].get(), nullptr});
    }
    for (std::size_t i = 0; i < giantWorms.size(); ++i)
    {
        renderOrder.append({
            giantWorms[i].getPosition().y,
            nullptr,
            &giantWorms[i]
        });
    }

    for (std::size_t i = 1; i < renderOrder.size(); ++i)
    {
        const RenderItem key = renderOrder[i];
        std::size_t j = i;
        while (j > 0 && renderOrder[j - 1].sortY > key.sortY)
        {
            renderOrder[j] = renderOrder[j - 1];
            --j;
        }
        renderOrder[j] = key;
    }

    for (std::size_t i = 0; i < renderOrder.size(); ++i)
    {
        if (renderOrder[i].worm != nullptr)
        {
            renderOrder[i].worm->draw(*window);
            continue;
        }

        renderOrder[i].entity->draw(*window);
        if (renderOrder[i].entity == &player)
        {
            playerWeaponSystem.drawEquippedWeapon(
                player,
                *window,
                makePlayerWeaponSystemConfig());
        }
    }

    playerWeaponSystem.drawProjectiles(*window);
}

void FutureLevel2::drawHud()
{
    const sf::Vector2u windowSize = window->getSize();
    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        sf::Color(30, 30, 30, 220),
        sf::Color(55, 190, 85));

    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    if (!enemies.is_empty())
    {
        const sf::Vector2f healthBarSize{
            GameConfig::CombatHud::PlayerHealthBarWidth,
            GameConfig::CombatHud::PlayerHealthBarHeight
        };
        const sf::Vector2f healthBarPosition{
            static_cast<float>(windowSize.x) -
                GameConfig::CombatHud::PlayerHealthBarX -
                healthBarSize.x,
            GameConfig::CombatHud::PlayerHealthBarY
        };
        CombatHudRenderer::drawHealthBar(
            *window,
            healthBarPosition,
            healthBarSize,
            enemies[0]->getHp(),
            enemies[0]->getMaxHp(),
            sf::Color(30, 30, 30, 220),
            sf::Color(200, 55, 45));
    }

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }

    if (player.hasBleedEffect())
    {
        CombatHudRenderer::drawBleedIndicator(
            *window,
            player.getBleedEffectRemainingFraction());
    }

    if (damageFlashTimer > 0.f)
    {
        const auto alpha = static_cast<std::uint8_t>((damageFlashTimer / 0.22f) * 110.f);
        sf::RectangleShape flash({
            static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y)
        });
        flash.setFillColor(sf::Color(
            damageFlashColor.r,
            damageFlashColor.g,
            damageFlashColor.b,
            alpha));
        window->draw(flash);
    }
}

void FutureLevel2::updatePlayerProjectiles(float deltaTime)
{
    Designar::DynArray<Entity*> targets;
    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    targets.reserve(enemies.size());
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        targets.append(enemies[index].get());
    }

    playerWeaponSystem.updateProjectiles(
        deltaTime,
        targets,
        collisionSystem.getProjectileAreas(),
        worldBounds,
        [this](const Bullet& bullet, float projectileDeltaTime)
        {
            return handleBarrelProjectileCollision(
                bullet,
                projectileDeltaTime);
        });
}

bool FutureLevel2::handleBarrelProjectileCollision(
    const Bullet& bullet,
    float deltaTime)
{
    for (std::size_t barrelIdx = 0;
         barrelIdx < explosiveBarrels.size();
         ++barrelIdx)
    {
        ExplosiveBarrel& barrel = explosiveBarrels[barrelIdx];
        if (!barrel.receiveProjectileHit(bullet, deltaTime))
        {
            continue;
        }

        if (barrel.isDestroyed())
        {
            barrel.detonate(
                player,
                enemyEncounterManager.getEncounterEnemies(),
                explosiveBarrels,
                !playerDefeated);
        }
        return true;
    }

    return false;
}

void FutureLevel2::updateExplosiveBarrels(float deltaTime)
{
    for (std::size_t i = 0; i < explosiveBarrels.size(); ++i)
    {
        explosiveBarrels[i].update(deltaTime);
    }
}

void FutureLevel2::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    encounterDirector.spawnEncounter(
        encounterIndex,
        encounter,
        enemyEncounterManager,
        window);
}
