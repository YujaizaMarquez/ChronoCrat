#pragma once

#include "include/enemies/era2/Tank.hpp"

#include <functional>

class EnemyEncounterManager;
class Player;
class PresentLevel2EncounterDirector;

class PresentLevel2TankDirector
{
public:
    struct Config
    {
        float firstActivationX = 0.f;
        float firstSpawnX = 0.f;
        float pairActivationX = 0.f;
        float secondSpawnX = 0.f;
        float extraSpawnX = 0.f;
        float tankY = 0.f;
        float walkableMinimumY = 0.f;
        float walkableMaximumY = 0.f;
        float playerHurtboxWidth = 0.f;
        float playerHurtboxHeight = 0.f;
        float reinforcementDelay = 0.f;
    };

    PresentLevel2TankDirector(const Config& config, const Tank::Data& tankData);
    void setExplosionCallback(std::function<void()> callback);

    void updateBeforeEnemies(
        float deltaTime,
        float worldScale,
        const Player& player,
        EnemyEncounterManager& enemyManager,
        bool firingEnabled,
        PresentLevel2EncounterDirector& encounterDirector);
    void processTankUpdate(
        Tank& tank,
        const EnemyEncounterManager& enemyManager,
        const std::function<void(const sf::Vector2f&)>& spawnDrop);

    Tank* getTank(
        const EnemyEncounterManager& enemyManager,
        Tank::Slot slot) const;
    Tank* getPrimaryTank(const EnemyEncounterManager& enemyManager) const;
    bool hasActiveTanks(const EnemyEncounterManager& enemyManager) const;

private:
    Config config;
    Tank::Data tankData;
    int stage = 0;
    bool tankPairActivated = false;
    bool reinforcementsPending = false;
    float reinforcementsTimer = 0.f;
    std::function<void()> explosionCallback;

    void spawnTank(
        EnemyEncounterManager& enemyManager,
        Tank::Slot slot,
        float mapX,
        float worldScale);
};
