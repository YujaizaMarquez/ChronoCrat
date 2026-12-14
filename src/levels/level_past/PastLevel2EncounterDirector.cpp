#include "include/levels/level_past/PastLevel2EncounterDirector.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/era1/Caveman.hpp"
#include "include/enemies/era1/Dinosaur.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::PastLevel2::MapImageHeight;
}

LevelEncounter createCavemanArena(
    const GameConfig::PastLevel2::ArenaLayout& layout,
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

    const std::size_t totalCount = layout.meleeCount + layout.spearCount;
    const std::size_t columns = std::max<std::size_t>(
        1,
        static_cast<std::size_t>(
            std::ceil(std::sqrt(static_cast<float>(totalCount)))));
    const std::size_t rows = (totalCount + columns - 1) / columns;

    for (std::size_t index = 0; index < totalCount; ++index)
    {
        const std::size_t column = index % columns;
        const std::size_t row = index / columns;
        const float mapX = columns == 1
            ? (layout.spawnMinimumMapX + layout.spawnMaximumMapX) * 0.5f
            : layout.spawnMinimumMapX +
                  (layout.spawnMaximumMapX - layout.spawnMinimumMapX) *
                      static_cast<float>(column) /
                      static_cast<float>(columns - 1);
        const float mapY = rows == 1
            ? (GameConfig::PastLevel2::EnemyMinimumSpawnMapY +
               GameConfig::PastLevel2::EnemyMaximumSpawnMapY) * 0.5f
            : GameConfig::PastLevel2::EnemyMinimumSpawnMapY +
                  (GameConfig::PastLevel2::EnemyMaximumSpawnMapY -
                   GameConfig::PastLevel2::EnemyMinimumSpawnMapY) *
                      static_cast<float>(row) /
                      static_cast<float>(rows - 1);

        encounter.enemies.append({
            index < layout.meleeCount ? "caveman_melee" : "caveman_spear",
            {mapX * scale, mapY * scale}
        });
    }

    return encounter;
}

LevelEncounter createShelterEncounter(
    float triggerMapX,
    const std::array<GameConfig::MapPoint, 2>& spawnPositions,
    float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::LooseEnemies,
        LevelEncounter::Trigger::AtPosition,
        triggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };

    for (std::size_t index = 0; index < spawnPositions.size(); ++index)
    {
        const GameConfig::MapPoint& position = spawnPositions[index];
        encounter.enemies.append({
            index == 0 ? "caveman_melee" : "caveman_spear",
            {position.x * scale, position.y * scale}
        });
    }

    return encounter;
}

LevelEncounter createDinosaurEggEncounter(float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::Wave,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::PastLevel2::DinosaurEncounterTriggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    encounter.arenaBounds = LevelArenaBounds{
        GameConfig::PastLevel2::DinosaurArenaMinimumMapX * scale,
        GameConfig::PastLevel2::DinosaurArenaMaximumMapX * scale
    };

    for (const GameConfig::MapPoint& position :
         GameConfig::PastLevel2::DinosaurPositions)
    {
        encounter.enemies.append({
            "dinosaur",
            {position.x * scale, position.y * scale}
        });
    }

    return encounter;
}
}

Designar::DynArray<LevelEncounter>
PastLevel2EncounterDirector::createEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(
        createCavemanArena(GameConfig::PastLevel2::FirstArena, scale));
    encounters.append(
        createCavemanArena(GameConfig::PastLevel2::SecondArena, scale));
    encounters.append(
        createCavemanArena(GameConfig::PastLevel2::ThirdArena, scale));
    encounters.append(createShelterEncounter(
        GameConfig::PastLevel2::WestCaveSpawnTriggerMapX,
        GameConfig::PastLevel2::WestCaveEnemyPositions,
        scale));
    encounters.append(createShelterEncounter(
        GameConfig::PastLevel2::TentCampSpawnTriggerMapX,
        GameConfig::PastLevel2::TentCampEnemyPositions,
        scale));
    encounters.append(createShelterEncounter(
        GameConfig::PastLevel2::EastCaveSpawnTriggerMapX,
        GameConfig::PastLevel2::EastCaveEnemyPositions,
        scale));
    encounters.append(createDinosaurEggEncounter(scale));
    return encounters;
}

PastLevel2EncounterDirector::SpawnResult
PastLevel2EncounterDirector::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter,
    EnemyEncounterManager& enemyEncounterManager,
    const WorldCollisionSystem& collisionSystem,
    const sf::RenderWindow* window)
{
    const bool isLooseEncounter =
        encounter.type == LevelEncounter::Type::LooseEnemies;
    if (!isLooseEncounter &&
        (enemyEncounterManager.getActiveEncounterIndex() >= 0 ||
         enemyEncounterManager.hasEncounterEnemies()))
    {
        throw std::logic_error(
            "No se puede iniciar otro encuentro mientras haya cavernicolas activos");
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
            const sf::Vector2f target =
                encounter.enemies[spawnIndex + index].position;
            const bool isDinosaur =
                dynamic_cast<Dinosaur*>(enemy.get()) != nullptr;
            enemy->setVisualScale(
                isDinosaur
                    ? GameConfig::PastLevel2::DinosaurVisualScale
                    : GameConfig::PastLevel2::EnemyVisualScale);

            if (Caveman* caveman = dynamic_cast<Caveman*>(enemy.get()))
            {
                caveman->setCollisionGeometry(
                    collisionSystem.getMovementAreas(),
                    collisionSystem.getWorldBounds());
            }

            if (isLooseEncounter)
            {
                enemy->setPosition(target);
                enemyEncounterManager.addLooseEnemy(std::move(enemy));
                continue;
            }

            float entryX =
                target.x + GameConfig::PastLevel2::EnemyEntryOffsetMapX * scale;
            if (encounter.arenaBounds.has_value())
            {
                entryX = std::min(
                    entryX,
                    encounter.arenaBounds->maximumX -
                        GameConfig::PastLevel2::BodyHalfWidth);
            }
            enemy->setPosition({entryX, target.y});

            enemyEncounterManager.addEncounterEnemy(
                std::move(enemy),
                target);
        }

        spawnIndex = groupEnd;
    }

    return isLooseEncounter
        ? SpawnResult::CompletedImmediately
        : SpawnResult::Active;
}
