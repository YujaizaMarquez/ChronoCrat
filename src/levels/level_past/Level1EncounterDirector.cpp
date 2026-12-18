#include "include/levels/level_past/Level1EncounterDirector.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/era1/Soldier.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::Level1::MapImageHeight;
}

LevelEncounter createSoldierArena(
    const GameConfig::Level1::ArenaLayout& layout,
    float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::Wave,
        LevelEncounter::Trigger::AtPosition,
        layout.minimumMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    encounter.arenaBounds = LevelArenaBounds{
        layout.minimumMapX * scale,
        layout.maximumMapX * scale
    };

    const std::size_t columns = std::max<std::size_t>(
        1,
        static_cast<std::size_t>(
            std::ceil(std::sqrt(static_cast<float>(layout.soldierCount)))));
    const std::size_t rows =
        (layout.soldierCount + columns - 1) / columns;
    const float minimumSpawnX = layout.spawnMinimumMapX;
    const float maximumSpawnX = layout.spawnMaximumMapX;
    const float minimumSpawnY = layout.spawnMinimumMapY;
    const float maximumSpawnY = layout.spawnMaximumMapY;

    for (std::size_t index = 0;
         index < layout.soldierCount;
         ++index)
    {
        const std::size_t column = index % columns;
        const std::size_t row = index / columns;
        const float mapX = columns == 1
            ? (minimumSpawnX + maximumSpawnX) / 2.f
            : minimumSpawnX +
                  (maximumSpawnX - minimumSpawnX) *
                      static_cast<float>(column) /
                  static_cast<float>(columns - 1);
        const float mapY = rows == 1
            ? (minimumSpawnY + maximumSpawnY) / 2.f
            : minimumSpawnY +
                  (maximumSpawnY - minimumSpawnY) *
                      static_cast<float>(row) /
                  static_cast<float>(rows - 1);

        encounter.enemies.append({
            "soldier",
            {mapX * scale, mapY * scale}
        });
    }

    return encounter;
}
}

Designar::DynArray<LevelEncounter>
Level1EncounterDirector::createEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(
        createSoldierArena(GameConfig::Level1::FirstArena, scale));
    encounters.append(
        createSoldierArena(GameConfig::Level1::SecondArena, scale));
    encounters.append(
        createSoldierArena(GameConfig::Level1::ThirdArena, scale));

    LevelEncounter looseEnemies{
        LevelEncounter::Type::LooseEnemies,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::Level1::LooseEnemyTriggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    for (const GameConfig::MapPoint& position :
         GameConfig::Level1::LooseEnemyPositions)
    {
        looseEnemies.enemies.append({
            "soldier",
            {position.x * scale, position.y * scale}
        });
    }
    encounters.append(std::move(looseEnemies));

    LevelEncounter miniBoss{
        LevelEncounter::Type::Boss,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::Level1::MiniBossTriggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    miniBoss.arenaBounds = LevelArenaBounds{
        GameConfig::Level1::MiniBossArenaMinimumMapX * scale,
        GameConfig::Level1::MiniBossArenaMaximumMapX * scale
    };
    miniBoss.enemies.append({
        "soldier",
        {
            GameConfig::Level1::MiniBossMapX * scale,
            GameConfig::Level1::MiniBossMapY * scale
        }
    });
    encounters.append(std::move(miniBoss));
    return encounters;
}

Level1EncounterDirector::SpawnResult
Level1EncounterDirector::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter,
    EnemyEncounterManager& enemyEncounterManager,
    const WorldCollisionSystem& collisionSystem,
    const sf::RenderWindow* window)
{
    const bool isLooseEncounter =
        encounter.type == LevelEncounter::Type::LooseEnemies;
    const bool isBossEncounter =
        encounter.type == LevelEncounter::Type::Boss;
    if (!isLooseEncounter &&
        (enemyEncounterManager.getActiveEncounterIndex() >= 0 ||
         enemyEncounterManager.hasEncounterEnemies()))
    {
        throw std::logic_error(
            "No se puede iniciar otro encuentro mientras haya enemigos activos");
    }

    if (!isLooseEncounter)
    {
        enemyEncounterManager.beginEncounter(encounterIndex);
    }

    const float scale = getWorldScale(window);
    std::size_t spawnIndex = 0;
    while (spawnIndex < encounter.enemies.size())
    {
        const std::string& enemyType =
            encounter.enemies[spawnIndex].enemyType;
        std::size_t groupEnd = spawnIndex + 1;
        while (groupEnd < encounter.enemies.size() &&
               encounter.enemies[groupEnd].enemyType == enemyType)
        {
            ++groupEnd;
        }

        Designar::DynArray<std::unique_ptr<Enemy>> createdEnemies =
            enemyEncounterManager.createEnemies(
                enemyType,
                groupEnd - spawnIndex);
        for (std::size_t index = 0; index < createdEnemies.size(); ++index)
        {
            std::unique_ptr<Enemy>& enemy = createdEnemies[index];
            const sf::Vector2f targetPosition =
                encounter.enemies[spawnIndex + index].position;
            enemy->setVisualScale(
                isBossEncounter
                    ? GameConfig::Level1::MiniBossVisualScale
                    : GameConfig::Level1::EnemyVisualScale);

            if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
            {
                soldier->setCollisionGeometry(
                    collisionSystem.getProjectileAreas(),
                    collisionSystem.getWorldBounds());
                if (isBossEncounter)
                {
                    enemy->setMaxHp(GameConfig::Level1::MiniBossHealth);
                    enemy->setHp(GameConfig::Level1::MiniBossHealth);
                    enemy->setCombatStats(
                        GameConfig::Soldier::DetectionRange,
                        GameConfig::Soldier::MeleeRange,
                        GameConfig::Level1::MiniBossMeleeDamage,
                        GameConfig::Level1::MiniBossMeleeCooldown,
                        GameConfig::Level1::MiniBossExperienceReward);
                    enemy->setIsBoss(true);
                    soldier->setRangedCombatStats(
                        GameConfig::Level1::MiniBossRangedCooldown,
                        GameConfig::Level1::MiniBossRangedDamage);
                    soldier->setSquadSlot(0, 1);
                }
                else if (isLooseEncounter)
                {
                    soldier->setSquadSlot(index % 2, 2);
                }
                else
                {
                    soldier->setSquadSlot(
                        index,
                        groupEnd - spawnIndex);
                }
            }

            if (isLooseEncounter)
            {
                enemy->setPosition(targetPosition);
                enemy->addPatrolPoint({
                    targetPosition.x - 75.f * scale,
                    targetPosition.y
                });
                enemy->addPatrolPoint({
                    targetPosition.x + 75.f * scale,
                    targetPosition.y
                });
                enemyEncounterManager.addLooseEnemy(std::move(enemy));
                continue;
            }

            const float entryOffsetMapX = isBossEncounter
                ? GameConfig::Level1::EnemyEntryOffsetMapX
                : encounterIndex == 0
                    ? GameConfig::Level1::FirstWaveEntryOffsetMapX
                    : GameConfig::Level1::EnemyEntryOffsetMapX;
            float entryX = targetPosition.x + entryOffsetMapX * scale;
            if (encounter.arenaBounds.has_value())
            {
                entryX = std::min(
                    entryX,
                    encounter.arenaBounds->maximumX -
                        GameConfig::Level1::BodyHalfWidth);
            }
            enemy->setPosition({entryX, targetPosition.y});
            enemyEncounterManager.addEncounterEnemy(
                std::move(enemy),
                targetPosition,
                isBossEncounter);
        }

        spawnIndex = groupEnd;
    }

    if (isLooseEncounter)
    {
        return SpawnResult::CompletedImmediately;
    }

    if (isBossEncounter)
    {
        bossReinforcementTimer =
            GameConfig::Level1::BossReinforcementInitialDelay;
        bossReinforcementWavesRemaining =
            GameConfig::Level1::BossReinforcementWaves;
    }

    return SpawnResult::Active;
}

void Level1EncounterDirector::updateBossReinforcements(
    float deltaTime,
    EnemyEncounterManager& enemyEncounterManager,
    const WorldCollisionSystem& collisionSystem,
    const sf::RenderWindow* window)
{
    if (enemyEncounterManager.getBossEnemy() == nullptr ||
        bossReinforcementWavesRemaining == 0)
    {
        return;
    }

    bossReinforcementTimer -= std::max(0.f, deltaTime);
    if (bossReinforcementTimer <= 0.f)
    {
        spawnBossReinforcements(
            enemyEncounterManager,
            collisionSystem,
            window);
    }
}

void Level1EncounterDirector::spawnBossReinforcements(
    EnemyEncounterManager& enemyEncounterManager,
    const WorldCollisionSystem& collisionSystem,
    const sf::RenderWindow* window)
{
    Enemy* bossEnemy = enemyEncounterManager.getBossEnemy();
    if (bossEnemy == nullptr)
    {
        return;
    }

    const std::size_t reinforcementCount =
        GameConfig::Level1::BossReinforcementsPerWave;
    Designar::DynArray<std::unique_ptr<Enemy>> reinforcements =
        enemyEncounterManager.createEnemies("soldier", reinforcementCount);
    const float scale = getWorldScale(window);
    const float arenaMinimumX =
        GameConfig::Level1::MiniBossArenaMinimumMapX * scale;
    const float arenaMaximumX =
        GameConfig::Level1::MiniBossArenaMaximumMapX * scale;

    for (std::size_t index = 0; index < reinforcements.size(); ++index)
    {
        std::unique_ptr<Enemy>& enemy = reinforcements[index];
        const sf::Vector2f targetPosition{
            std::clamp(
                bossEnemy->getPosition().x +
                    static_cast<float>(index + 1) * 180.f * scale,
                arenaMinimumX + 80.f * scale,
                arenaMaximumX - 100.f * scale),
            (GameConfig::Level1::MiniBossMapY +
             static_cast<float>(index % 2) * 25.f) * scale
        };
        const float entryX = std::min(
            targetPosition.x +
                GameConfig::Level1::BossReinforcementEntryOffsetMapX * scale,
            arenaMaximumX - GameConfig::Level1::BodyHalfWidth);
        enemy->setPosition({entryX, targetPosition.y});
        enemy->setVisualScale(GameConfig::Level1::EnemyVisualScale);

        if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
        {
            soldier->setCollisionGeometry(
                collisionSystem.getProjectileAreas(),
                collisionSystem.getWorldBounds());
            soldier->setSquadSlot(index, reinforcementCount);
        }

        enemyEncounterManager.addEncounterEnemy(
            std::move(enemy),
            targetPosition);
    }

    --bossReinforcementWavesRemaining;
    bossReinforcementTimer = GameConfig::Level1::BossReinforcementInterval;
}

void Level1EncounterDirector::resetReinforcements()
{
    bossReinforcementTimer = 0.f;
    bossReinforcementWavesRemaining = 0;
}
