#include "include/levels/Level_future/FutureLevel2EncounterDirector.hpp"

#include "include/GameConfig.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::FutureLevel2::MapImageHeight;
}

LevelEncounter createInfectedArena(
    const GameConfig::FutureLevel2::ArenaLayout& layout,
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

    const std::size_t totalEnemies = layout.biterCount + layout.macheteCount;
    const std::size_t columns = std::max<std::size_t>(
        1,
        static_cast<std::size_t>(
            std::ceil(std::sqrt(static_cast<float>(totalEnemies)))));
    const std::size_t rows = (totalEnemies + columns - 1) / columns;
    const float minimumSpawnX = layout.spawnMinimumMapX;
    const float maximumSpawnX = layout.spawnMaximumMapX;
    const float minimumSpawnY =
        GameConfig::FutureLevel2::EnemyMinimumSpawnMapY;
    const float maximumSpawnY =
        GameConfig::FutureLevel2::EnemyMaximumSpawnMapY;

    for (std::size_t index = 0; index < totalEnemies; ++index)
    {
        const std::size_t column = index % columns;
        const std::size_t row = index / columns;
        const float mapX = columns == 1
            ? (minimumSpawnX + maximumSpawnX) * 0.5f
            : minimumSpawnX +
                  (maximumSpawnX - minimumSpawnX) *
                      static_cast<float>(column) /
                  static_cast<float>(columns - 1);
        const float mapY = rows == 1
            ? (minimumSpawnY + maximumSpawnY) * 0.5f
            : minimumSpawnY +
                  (maximumSpawnY - minimumSpawnY) *
                      static_cast<float>(row) /
                  static_cast<float>(rows - 1);
        const std::string enemyType =
            index < layout.biterCount ? "mordedor" : "machetero";

        encounter.enemies.append({
            enemyType,
            {mapX * scale, mapY * scale}
        });
    }

    return encounter;
}
}

Designar::DynArray<LevelEncounter>
FutureLevel2EncounterDirector::createEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(
        createInfectedArena(GameConfig::FutureLevel2::FirstArena, scale));
    encounters.append(
        createInfectedArena(GameConfig::FutureLevel2::SecondArena, scale));
    encounters.append(
        createInfectedArena(GameConfig::FutureLevel2::ThirdArena, scale));
    return encounters;
}

void FutureLevel2EncounterDirector::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter,
    EnemyEncounterManager& enemyEncounterManager,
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
            float entryX = targetPosition.x +
                GameConfig::FutureLevel2::EnemyEntryOffsetMapX * scale;
            if (encounter.arenaBounds.has_value())
            {
                entryX = std::min(
                    entryX,
                    encounter.arenaBounds->maximumX -
                        GameConfig::FutureLevel2::BodyHalfWidth);
            }
            enemy->setPosition({entryX, targetPosition.y});
            enemy->setVisualScale(GameConfig::FutureLevel2::EnemyVisualScale);

            enemyEncounterManager.addEncounterEnemy(
                std::move(enemy),
                targetPosition);
        }

        spawnIndex = groupEnd;
    }
}
