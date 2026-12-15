#include "include/levels/Level_present/PresentLevel1EncounterDirector.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/era1/Soldier.hpp"
#include "include/enemies/era2/Scientist.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::Level2::MapImageHeight;
}

float getMinWalkableY(const sf::RenderWindow* window)
{
    return GameConfig::Level2::WalkableMinimumMapY * getWorldScale(window);
}

float getMaxWalkableY(const sf::RenderWindow* window)
{
    return GameConfig::Level2::WalkableMaximumMapY * getWorldScale(window);
}

void appendScientistSpawns(
    LevelEncounter& encounter,
    const GameConfig::MapPoint* positions,
    std::size_t positionCount,
    float scale,
    float minY,
    float maxY)
{
    for (std::size_t index = 0; index < positionCount; ++index)
    {
        encounter.enemies.append({
            "cientifico1",
            {
                positions[index].x * scale,
                std::clamp(positions[index].y * scale, minY, maxY)
            }
        });
    }
}
}

Designar::DynArray<LevelEncounter>
PresentLevel1EncounterDirector::createEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    const float minY = getMinWalkableY(window);
    const float maxY = getMaxWalkableY(window);

    LevelEncounter firstWave{
        LevelEncounter::Type::Wave,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::Level2::FirstWaveTriggerX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    firstWave.arenaBounds = LevelArenaBounds{
        GameConfig::Level2::FirstWaveMinX * scale,
        GameConfig::Level2::FirstWaveMaxX * scale
    };
    appendScientistSpawns(
        firstWave,
        GameConfig::Level2::FirstWaveScientistPositions.data(),
        GameConfig::Level2::FirstWaveScientistPositions.size(),
        scale,
        minY,
        maxY);

    LevelEncounter secondWave{
        LevelEncounter::Type::Wave,
        LevelEncounter::Trigger::AfterPrevious,
        0.f,
        Designar::DynArray<LevelEnemySpawn>()
    };
    secondWave.arenaBounds = LevelArenaBounds{
        GameConfig::Level2::SecondWaveMinX * scale,
        GameConfig::Level2::SecondWaveMaxX * scale
    };
    appendScientistSpawns(
        secondWave,
        GameConfig::Level2::SecondWaveScientistPositions.data(),
        GameConfig::Level2::SecondWaveScientistPositions.size(),
        scale,
        minY,
        maxY);

    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(std::move(firstWave));
    encounters.append(std::move(secondWave));
    return encounters;
}

PresentLevel1EncounterDirector::SpawnResult
PresentLevel1EncounterDirector::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter,
    EnemyEncounterManager& enemyEncounterManager,
    const WorldCollisionSystem& collisionSystem,
    const sf::RenderWindow* window) const
{
    if (enemyEncounterManager.getActiveEncounterIndex() >= 0 ||
        enemyEncounterManager.hasEncounterEnemies())
    {
        throw std::logic_error(
            "No se puede iniciar otra oleada mientras haya enemigos activos");
    }

    enemyEncounterManager.beginEncounter(encounterIndex);
    const float scale = getWorldScale(window);
    const float minY = getMinWalkableY(window);
    const float maxY = getMaxWalkableY(window);

    for (std::size_t index = 0; index < encounter.enemies.size(); ++index)
    {
        const LevelEnemySpawn& spawn = encounter.enemies[index];
        auto created = enemyEncounterManager.createEnemies(
            spawn.enemyType,
            1);
        if (created.is_empty())
        {
            continue;
        }

        std::unique_ptr<Enemy> enemy = std::move(created[0]);
        const sf::Vector2f targetPosition{
            spawn.position.x,
            std::clamp(spawn.position.y, minY, maxY)
        };
        float entryX =
            targetPosition.x +
            GameConfig::Level2::EnemyEntryOffsetMapX * scale;
        if (encounter.arenaBounds.has_value())
        {
            entryX = std::min(
                entryX,
                encounter.arenaBounds->maximumX -
                    GameConfig::Level2::BodyHalfWidth);
        }

        enemy->setPosition({entryX, targetPosition.y});
        enemy->setVisualScale(GameConfig::Level2::PlayerVisualScale);

        if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
        {
            soldier->setCollisionGeometry(
                collisionSystem.getProjectileAreas(),
                collisionSystem.getWorldBounds());
        }

        if (Scientist* scientist = dynamic_cast<Scientist*>(enemy.get()))
        {
            scientist->setCombatStats(
                GameConfig::Level2::ScientistDetectionRange * scale,
                GameConfig::Level2::ScientistAttackRange * scale,
                GameConfig::Level2::ScientistProjectileDamage,
                GameConfig::Level2::ScientistShotCooldown,
                GameConfig::Enemy::ExperienceReward);
            scientist->setSquadSlot(
                index,
                encounter.enemies.size(),
                scale);
            scientist->setCollisionGeometry(
                collisionSystem.getProjectileAreas(),
                collisionSystem.getWorldBounds());
        }

        enemyEncounterManager.addEncounterEnemy(
            std::move(enemy),
            targetPosition);
    }

    if (!enemyEncounterManager.hasEncounterEnemies())
    {
        enemyEncounterManager.completeEncounterIfEmpty();
        return SpawnResult::CompletedImmediately;
    }

    return SpawnResult::Active;
}
