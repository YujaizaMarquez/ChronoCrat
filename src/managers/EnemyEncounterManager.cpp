#include "include/managers/EnemyEncounterManager.hpp"
#include "include/Player.hpp"
#include "include/enemies/era3/Robot.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

Designar::DynArray<std::unique_ptr<Enemy>>
EnemyEncounterManager::createEnemies(
    const std::string& type,
    std::size_t count)
{
    Designar::DynArray<std::unique_ptr<Enemy>> enemies =
        enemyFactory.createEnemies(type, count);
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        configureEnemySound(*enemies[index]);
    }
    return enemies;
}

void EnemyEncounterManager::setRobotShotCallback(
    std::function<void()> callback)
{
    robotShotCallback = std::move(callback);
    for (std::size_t index = 0; index < encounterEnemies.size(); ++index)
    {
        configureEnemySound(*encounterEnemies[index]);
    }
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        configureEnemySound(*looseEnemies[index]);
    }
}

void EnemyEncounterManager::setProjectileHitCallback(
    std::function<void()> callback)
{
    projectileHitCallback = std::move(callback);
    for (std::size_t index = 0; index < encounterEnemies.size(); ++index)
    {
        configureEnemySound(*encounterEnemies[index]);
    }
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        configureEnemySound(*looseEnemies[index]);
    }
}

void EnemyEncounterManager::configureEnemySound(Enemy& enemy) const
{
    enemy.setProjectileHitCallback(projectileHitCallback);
    if (Robot* robot = dynamic_cast<Robot*>(&enemy))
    {
        robot->setLaserShotCallback(robotShotCallback);
    }
}

void EnemyEncounterManager::beginEncounter(int encounterIndex)
{
    activeEncounterIndex = encounterIndex;
}

void EnemyEncounterManager::addEncounterEnemy(
    std::unique_ptr<Enemy> enemy,
    const sf::Vector2f& entryTarget,
    bool isBoss)
{
    if (!enemy)
    {
        return;
    }

    configureEnemySound(*enemy);
    Enemy* rawEnemy = enemy.get();
    if (isBoss)
    {
        bossEnemy = rawEnemy;
    }
    enteringEnemies.append({rawEnemy, entryTarget});
    encounterEnemies.append(std::move(enemy));
}

void EnemyEncounterManager::addLooseEnemy(std::unique_ptr<Enemy> enemy)
{
    if (enemy)
    {
        configureEnemySound(*enemy);
        looseEnemies.append(std::move(enemy));
    }
}

void EnemyEncounterManager::updateEncounterEnemies(
    float deltaTime,
    Player& player,
    const WorldCollisionSystem& collisionSystem,
    const std::optional<LevelArenaBounds>& activeArenaBounds,
    const EntryBehavior& entryBehavior,
    const BeforeUpdate& beforeUpdate,
    const OnEnemyRemoved& onEnemyRemoved,
    const AfterUpdate& afterUpdate)
{
    for (std::size_t index = 0; index < encounterEnemies.size();)
    {
        Enemy& enemy = *encounterEnemies[index];
        const sf::Vector2f previousPosition = enemy.getPosition();
        bool entering = false;

        for (std::size_t entranceIndex = 0;
             entranceIndex < enteringEnemies.size();
             ++entranceIndex)
        {
            EnemyEntrance& entrance = enteringEnemies[entranceIndex];
            if (entrance.enemy != &enemy)
            {
                continue;
            }

            if (entryBehavior.processDeadEnemyBeforeEntry &&
                enemy.getHp() <= 0)
            {
                enteringEnemies.remove_pos_closing_breach(entranceIndex);
                break;
            }

            const sf::Vector2f difference =
                entrance.target - enemy.getPosition();
            const float distance =
                std::sqrt(difference.x * difference.x +
                          difference.y * difference.y);
            if (distance <= entryBehavior.arrivalDistance)
            {
                enemy.setPosition(entrance.target);
                enemy.move({0.f, 0.f}, deltaTime);
                enteringEnemies.remove_pos_closing_breach(entranceIndex);
                if (entryBehavior.updateAtTarget)
                {
                    enemy.update(deltaTime);
                }
            }
            else
            {
                if (entryBehavior.faceTarget)
                {
                    enemy.setFacingRight(difference.x >= 0.f);
                }
                enemy.move(difference / distance, deltaTime);
                if (enemy.shouldResolveWorldCollision())
                {
                    collisionSystem.resolveMovement(
                        enemy,
                        previousPosition,
                        activeArenaBounds);
                }
                enemy.update(deltaTime);
            }

            entering = true;
            break;
        }

        if (!entering)
        {
            if (beforeUpdate)
            {
                beforeUpdate(enemy, player);
            }
            enemy.updateAI(deltaTime, player);
            if (enemy.shouldResolveWorldCollision())
            {
                collisionSystem.resolveMovement(
                    enemy,
                    previousPosition,
                    activeArenaBounds);
            }
        }

        if (afterUpdate)
        {
            afterUpdate(enemy, player);
        }

        if (enemy.isDead())
        {
            if (bossEnemy == &enemy)
            {
                bossEnemy = nullptr;
            }
            if (onEnemyRemoved)
            {
                onEnemyRemoved(enemy);
            }
            encounterEnemies.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }
}

void EnemyEncounterManager::updateLooseEnemies(
    float deltaTime,
    Player& player,
    const WorldCollisionSystem& collisionSystem,
    const BeforeUpdate& beforeUpdate,
    const OnEnemyRemoved& onEnemyRemoved,
    const AfterUpdate& afterUpdate,
    const ShouldUpdate& shouldUpdate)
{
    for (std::size_t index = 0; index < looseEnemies.size();)
    {
        Enemy& enemy = *looseEnemies[index];
        if (shouldUpdate && !shouldUpdate(enemy))
        {
            ++index;
            continue;
        }

        const sf::Vector2f previousPosition = enemy.getPosition();
        if (beforeUpdate)
        {
            beforeUpdate(enemy, player);
        }
        enemy.updateAI(deltaTime, player);
        if (enemy.shouldResolveWorldCollision())
        {
            collisionSystem.resolveMovement(
                enemy,
                previousPosition,
                std::nullopt);
        }
        if (afterUpdate)
        {
            afterUpdate(enemy, player);
        }

        if (enemy.isDead())
        {
            if (onEnemyRemoved)
            {
                onEnemyRemoved(enemy);
            }
            looseEnemies.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }
}

void EnemyEncounterManager::clearLooseEnemies()
{
    looseEnemies.clear();
}

void EnemyEncounterManager::clearEncounterEnemies()
{
    encounterEnemies.clear();
    enteringEnemies.clear();
    bossEnemy = nullptr;
}

std::optional<int> EnemyEncounterManager::completeEncounterIfEmpty()
{
    if (activeEncounterIndex < 0 || !encounterEnemies.is_empty())
    {
        return std::nullopt;
    }

    const int completedEncounter = activeEncounterIndex;
    activeEncounterIndex = -1;
    bossEnemy = nullptr;
    return completedEncounter;
}

int EnemyEncounterManager::getActiveEncounterIndex() const
{
    return activeEncounterIndex;
}

bool EnemyEncounterManager::hasEncounterEnemies() const
{
    return !encounterEnemies.is_empty();
}

bool EnemyEncounterManager::hasLooseEnemies() const
{
    return !looseEnemies.is_empty();
}

Enemy* EnemyEncounterManager::getBossEnemy() const
{
    return bossEnemy;
}

const Designar::DynArray<std::unique_ptr<Enemy>>&
EnemyEncounterManager::getEncounterEnemies() const
{
    return encounterEnemies;
}

const Designar::DynArray<std::unique_ptr<Enemy>>&
EnemyEncounterManager::getLooseEnemies() const
{
    return looseEnemies;
}
