#include "include/levels/Level_future/FutureLevel1EncounterDirector.hpp"

#include "include/GameConfig.hpp"
#include "include/enemies/era3/Robot.hpp"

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
           GameConfig::FutureLevel1::MapImageHeight;
}

LevelEncounter createRobotArena(
    const GameConfig::FutureLevel1::ArenaLayout& layout,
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
            std::ceil(std::sqrt(static_cast<float>(layout.robotCount)))));
    const std::size_t rows =
        (layout.robotCount + columns - 1) / columns;
    const float minimumSpawnX = layout.spawnMinimumMapX;
    const float maximumSpawnX = layout.spawnMaximumMapX;
    const float minimumSpawnY = GameConfig::FutureLevel1::EnemyMinimumSpawnMapY;
    const float maximumSpawnY = GameConfig::FutureLevel1::EnemyMaximumSpawnMapY;

    for (std::size_t index = 0; index < layout.robotCount; ++index)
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
            "robot",
            {mapX * scale, mapY * scale}
        });
    }

    return encounter;
}
}

Designar::DynArray<LevelEncounter>
FutureLevel1EncounterDirector::createEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(
        createRobotArena(GameConfig::FutureLevel1::FirstArena, scale));
    encounters.append(
        createRobotArena(GameConfig::FutureLevel1::SecondArena, scale));
    encounters.append(
        createRobotArena(GameConfig::FutureLevel1::ThirdArena, scale));
    return encounters;
}

void FutureLevel1EncounterDirector::spawnEncounter(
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
        const float scale = getWorldScale(window);
        for (std::size_t index = 0; index < createdEnemies.size(); ++index)
        {
            std::unique_ptr<Enemy>& enemy = createdEnemies[index];
            const sf::Vector2f targetPosition =
                encounter.enemies[spawnIndex + index].position;
            float entryX = targetPosition.x +
                GameConfig::FutureLevel1::EnemyEntryOffsetMapX * scale;
            if (encounter.arenaBounds.has_value())
            {
                entryX = std::min(
                    entryX,
                    encounter.arenaBounds->maximumX -
                        GameConfig::FutureLevel1::BodyHalfWidth);
            }
            enemy->setPosition({entryX, targetPosition.y});
            enemy->setVisualScale(GameConfig::FutureLevel1::EnemyVisualScale);

            if (Robot* robot = dynamic_cast<Robot*>(enemy.get()))
            {
                robot->setCollisionGeometry(
                    collisionSystem.getProjectileAreas(),
                    collisionSystem.getWorldBounds());
            }

            enemyEncounterManager.addEncounterEnemy(
                std::move(enemy),
                targetPosition);
        }

        spawnIndex = groupEnd;
    }
}
