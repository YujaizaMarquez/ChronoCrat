#include "include/levels/Level_present/level2_present/PresentLevel2TankDirector.hpp"

#include "include/Player.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2EncounterDirector.hpp"
#include "include/managers/EnemyEncounterManager.hpp"

#include <cstddef>
#include <memory>
#include <utility>

PresentLevel2TankDirector::PresentLevel2TankDirector(
    const Config& tankConfig,
    const Tank::Data& tankConfiguration)
    : config(tankConfig),
      tankData(tankConfiguration)
{
}

void PresentLevel2TankDirector::setExplosionCallback(
    std::function<void()> callback)
{
    explosionCallback = std::move(callback);
}

void PresentLevel2TankDirector::updateBeforeEnemies(
    float deltaTime,
    float worldScale,
    const Player& player,
    EnemyEncounterManager& enemyManager,
    bool firingEnabled,
    PresentLevel2EncounterDirector& encounterDirector)
{
    const float playerX = player.getPosition().x;
    if (stage == 0 &&
        getTank(enemyManager, Tank::Slot::First) == nullptr &&
        playerX >= config.firstActivationX * worldScale)
    {
        spawnTank(
            enemyManager,
            Tank::Slot::First,
            config.firstSpawnX,
            worldScale);
    }
    else if (stage == 1 &&
             !tankPairActivated &&
             playerX >= config.pairActivationX * worldScale)
    {
        spawnTank(
            enemyManager,
            Tank::Slot::Second,
            config.secondSpawnX,
            worldScale);
        spawnTank(
            enemyManager,
            Tank::Slot::Extra,
            config.extraSpawnX,
            worldScale);
        tankPairActivated = true;
    }

    const auto& enemies = enemyManager.getLooseEnemies();
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        Tank* tank = dynamic_cast<Tank*>(enemies[index].get());
        if (tank != nullptr)
        {
            tank->setFiringEnabled(firingEnabled);
        }
    }

    if (reinforcementsPending)
    {
        reinforcementsTimer -= deltaTime;
        if (reinforcementsTimer <= 0.f)
        {
            reinforcementsPending = false;
            encounterDirector.spawnAmbushGuards(
                enemyManager,
                worldScale,
                playerX / worldScale + 420.f,
                5);
        }
    }
}

void PresentLevel2TankDirector::processTankUpdate(
    Tank& tank,
    const EnemyEncounterManager& enemyManager,
    const std::function<void(const sf::Vector2f&)>& spawnDrop)
{
    if (!tank.consumeDestroyedEvent())
    {
        return;
    }

    spawnDrop(tank.getPosition());
    if (tank.getSlot() == Tank::Slot::First && stage == 0)
    {
        stage = 1;
        reinforcementsPending = true;
        reinforcementsTimer = config.reinforcementDelay;
    }

    Tank* secondTank = getTank(enemyManager, Tank::Slot::Second);
    Tank* extraTank = getTank(enemyManager, Tank::Slot::Extra);
    if (tankPairActivated &&
        (secondTank == nullptr || !secondTank->isAlive()) &&
        (extraTank == nullptr || !extraTank->isAlive()))
    {
        stage = 2;
    }
}

Tank* PresentLevel2TankDirector::getTank(
    const EnemyEncounterManager& enemyManager,
    Tank::Slot slot) const
{
    const auto& enemies = enemyManager.getLooseEnemies();
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        Tank* tank = dynamic_cast<Tank*>(enemies[index].get());
        if (tank != nullptr && tank->getSlot() == slot)
        {
            return tank;
        }
    }
    return nullptr;
}

Tank* PresentLevel2TankDirector::getPrimaryTank(
    const EnemyEncounterManager& enemyManager) const
{
    return getTank(
        enemyManager,
        tankPairActivated ? Tank::Slot::Second : Tank::Slot::First);
}

bool PresentLevel2TankDirector::hasActiveTanks(
    const EnemyEncounterManager& enemyManager) const
{
    const auto& enemies = enemyManager.getLooseEnemies();
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        const Tank* tank = dynamic_cast<const Tank*>(enemies[index].get());
        if (tank != nullptr && tank->isAlive())
        {
            return true;
        }
    }
    return false;
}

void PresentLevel2TankDirector::spawnTank(
    EnemyEncounterManager& enemyManager,
    Tank::Slot slot,
    float mapX,
    float worldScale)
{
    auto tank = std::make_unique<Tank>(slot, tankData);
    tank->setExplosionCallback(explosionCallback);
    tank->loadAssets();
    tank->activate(
        {mapX * worldScale, config.tankY * worldScale},
        worldScale,
        config.walkableMinimumY * worldScale,
        config.walkableMaximumY * worldScale,
        config.playerHurtboxWidth,
        config.playerHurtboxHeight);
    enemyManager.addLooseEnemy(std::move(tank));
}
