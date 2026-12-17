#include "include/levels/Level_future/FutureMiniBossEncounterDirector.hpp"

#include "include/GameConfig.hpp"
#include "include/enemies/era1/Soldier.hpp"
#include "include/enemies/era3/Robot.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
const Designar::DynArray<sf::FloatRect>& getNoCollisionAreas()
{
    static const Designar::DynArray<sf::FloatRect> emptyAreas;
    return emptyAreas;
}

float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::FutureMiniBoss::MapImageHeight;
}

LevelEncounter createMixedArena(
    const GameConfig::FutureMiniBoss::MixedArenaLayout& layout,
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

    const std::size_t total = layout.soldierCount + layout.robotCount;
    const std::size_t columns = std::max<std::size_t>(
        1,
        static_cast<std::size_t>(std::ceil(std::sqrt(static_cast<float>(total)))));
    const std::size_t rows = (total + columns - 1) / columns;

    const float minimumX = layout.spawnMinimumMapX;
    const float maximumX = layout.spawnMaximumMapX;
    const float minimumY = GameConfig::FutureMiniBoss::EnemyMinimumSpawnMapY;
    const float maximumY = GameConfig::FutureMiniBoss::EnemyMaximumSpawnMapY;

    for (std::size_t index = 0; index < total; ++index)
    {
        const std::size_t column = index % columns;
        const std::size_t row = index / columns;
        const float mapX = columns == 1
            ? (minimumX + maximumX) * 0.5f
            : minimumX + (maximumX - minimumX) *
                  static_cast<float>(column) / static_cast<float>(columns - 1);
        const float mapY = rows == 1
            ? (minimumY + maximumY) * 0.5f
            : minimumY + (maximumY - minimumY) *
                  static_cast<float>(row) / static_cast<float>(rows - 1);

        encounter.enemies.append({
            index < layout.soldierCount ? "future_soldier" : "robot",
            {mapX * scale, mapY * scale}
        });
    }

    return encounter;
}

LevelEncounter createBossArena(float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::Boss,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::FutureMiniBoss::BossArenaMinimumMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    encounter.arenaBounds = LevelArenaBounds{
        GameConfig::FutureMiniBoss::BossArenaMinimumMapX * scale,
        GameConfig::FutureMiniBoss::BossArenaMaximumMapX * scale
    };
    encounter.enemies.append({
        "chavezneitor",
        {
            GameConfig::FutureMiniBoss::BossSpawnMapX * scale,
            GameConfig::FutureMiniBoss::BossSpawnMapY * scale
        }
    });
    return encounter;
}
}

Designar::DynArray<LevelEncounter>
FutureMiniBossEncounterDirector::createEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(
        createMixedArena(GameConfig::FutureMiniBoss::FirstArena, scale));
    encounters.append(
        createMixedArena(GameConfig::FutureMiniBoss::SecondArena, scale));
    encounters.append(
        createMixedArena(GameConfig::FutureMiniBoss::ThirdArena, scale));
    encounters.append(createBossArena(scale));
    return encounters;
}

std::optional<FutureMiniBossEncounterDirector::BossSpawn>
FutureMiniBossEncounterDirector::spawnEncounter(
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
    std::size_t totalSoldiers = 0;
    for (std::size_t index = 0; index < encounter.enemies.size(); ++index)
    {
        if (encounter.enemies[index].enemyType == "future_soldier")
        {
            ++totalSoldiers;
        }
    }

    std::size_t assignedSoldierSlot = 0;
    std::optional<BossSpawn> bossSpawn;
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

        auto createdEnemies =
            enemyEncounterManager.createEnemies(enemyType, groupEnd - spawnIndex);
        for (std::size_t index = 0; index < createdEnemies.size(); ++index)
        {
            std::unique_ptr<Enemy>& enemy = createdEnemies[index];
            const sf::Vector2f targetPosition =
                encounter.enemies[spawnIndex + index].position;
            const float stagger = static_cast<float>(index / 4) * 90.f * scale;
            const float entryX = targetPosition.x +
                GameConfig::FutureMiniBoss::EnemyEntryOffsetMapX * scale + stagger;
            std::optional<LevelArenaBounds> spawnArenaBounds =
                encounter.arenaBounds;
            if (spawnArenaBounds.has_value())
            {
                spawnArenaBounds->maximumX -=
                    GameConfig::FutureMiniBoss::BodyHalfWidth * scale;
            }

            enemy->setPosition({entryX, targetPosition.y});
            collisionSystem.resolveMovement(
                *enemy,
                targetPosition,
                spawnArenaBounds);

            if (Chavezneitor* boss = dynamic_cast<Chavezneitor*>(enemy.get()))
            {
                if (bossSpawn.has_value())
                {
                    throw std::logic_error(
                        "Un encuentro no puede incluir más de un Chavezneitor");
                }

                boss->setVisualScale(GameConfig::FutureMiniBoss::BossVisualScale);
                boss->setCollisionGeometry(
                    getNoCollisionAreas(),
                    collisionSystem.getWorldBounds());
                boss->setInvulnerable(true);
                bossSpawn = BossSpawn{
                    std::unique_ptr<Chavezneitor>(
                        static_cast<Chavezneitor*>(enemy.release())),
                    targetPosition
                };
                continue;
            }

            enemy->setVisualScale(GameConfig::FutureMiniBoss::EnemyVisualScale);
            if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
            {
                soldier->setCollisionGeometry(
                    getNoCollisionAreas(),
                    collisionSystem.getWorldBounds());
                soldier->setSquadSlot(
                    assignedSoldierSlot++,
                    std::max<std::size_t>(1, totalSoldiers));
            }
            else if (Robot* robot = dynamic_cast<Robot*>(enemy.get()))
            {
                robot->setCollisionGeometry(
                    getNoCollisionAreas(),
                    collisionSystem.getWorldBounds());
            }

            enemyEncounterManager.addEncounterEnemy(
                std::move(enemy),
                targetPosition);
        }

        spawnIndex = groupEnd;
    }

    return bossSpawn;
}

void FutureMiniBossEncounterDirector::spawnBossReinforcements(
    bool phaseTwo,
    const std::optional<LevelArenaBounds>& activeArenaBounds,
    EnemyEncounterManager& enemyEncounterManager,
    const WorldCollisionSystem& collisionSystem,
    const sf::RenderWindow* window) const
{
    const std::size_t activeMinions =
        enemyEncounterManager.getEncounterEnemies().size();
    if (activeMinions >= GameConfig::FutureMiniBoss::MaxActiveMinions)
    {
        return;
    }

    const std::size_t slotsAvailable =
        GameConfig::FutureMiniBoss::MaxActiveMinions - activeMinions;
    const std::size_t desiredSoldiers = 2;
    const std::size_t desiredRobots = phaseTwo ? 2 : 1;
    const std::size_t soldiersToSpawn =
        std::min(desiredSoldiers, slotsAvailable);
    const std::size_t robotsToSpawn =
        std::min(desiredRobots, slotsAvailable - soldiersToSpawn);

    const float scale = getWorldScale(window);
    const sf::FloatRect& worldBounds = collisionSystem.getWorldBounds();
    const float minimumX = activeArenaBounds.has_value()
        ? activeArenaBounds->minimumX + 48.f
        : worldBounds.position.x + 80.f;
    const float maximumX = activeArenaBounds.has_value()
        ? activeArenaBounds->maximumX - 48.f
        : worldBounds.position.x + worldBounds.size.x - 80.f;
    const float minimumY =
        GameConfig::FutureMiniBoss::EnemyMinimumSpawnMapY * scale;
    const float maximumY =
        GameConfig::FutureMiniBoss::EnemyMaximumSpawnMapY * scale;

    const auto placeReinforcement =
        [&](std::unique_ptr<Enemy> enemy, std::size_t index, bool fromLeft)
    {
        const float entryX = fromLeft ? minimumX : maximumX;
        const float targetX = fromLeft
            ? minimumX + 110.f + static_cast<float>(index) * 35.f
            : maximumX - 110.f - static_cast<float>(index) * 35.f;
        const float targetY = minimumY + (maximumY - minimumY) *
            ((index % 2 == 0) ? 0.28f : 0.76f);

        enemy->setPosition({entryX, targetY});
        enemy->setVisualScale(GameConfig::FutureMiniBoss::EnemyVisualScale);

        if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
        {
            soldier->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
            soldier->setSquadSlot(
                index,
                std::max<std::size_t>(1, soldiersToSpawn));
        }
        else if (Robot* robot = dynamic_cast<Robot*>(enemy.get()))
        {
            robot->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
        }

        enemyEncounterManager.addEncounterEnemy(
            std::move(enemy),
            {targetX, targetY});
    };

    if (soldiersToSpawn > 0)
    {
        auto soldiers = enemyEncounterManager.createEnemies(
            "future_soldier",
            soldiersToSpawn);
        for (std::size_t index = 0; index < soldiers.size(); ++index)
        {
            placeReinforcement(
                std::move(soldiers[index]),
                index,
                (index % 2) == 0);
        }
    }

    if (robotsToSpawn > 0)
    {
        auto robots = enemyEncounterManager.createEnemies("robot", robotsToSpawn);
        for (std::size_t index = 0; index < robots.size(); ++index)
        {
            placeReinforcement(
                std::move(robots[index]),
                index,
                (index % 2) == 1);
        }
    }
}
