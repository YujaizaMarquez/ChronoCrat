#pragma once

#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include "include/levels/LevelState.hpp"
#include <cstddef>

class Level1EncounterDirector
{
public:
    enum class SpawnResult
    {
        Active,
        CompletedImmediately
    };

    static Designar::DynArray<LevelEncounter> createEncounters(
        const sf::RenderWindow* window);

    SpawnResult spawnEncounter(
        int encounterIndex,
        const LevelEncounter& encounter,
        EnemyEncounterManager& enemyEncounterManager,
        const WorldCollisionSystem& collisionSystem,
        const sf::RenderWindow* window);
    void updateBossReinforcements(
        float deltaTime,
        EnemyEncounterManager& enemyEncounterManager,
        const WorldCollisionSystem& collisionSystem,
        const sf::RenderWindow* window);
    void resetReinforcements();

private:
    float bossReinforcementTimer = 0.f;
    std::size_t bossReinforcementWavesRemaining = 0;

    void spawnBossReinforcements(
        EnemyEncounterManager& enemyEncounterManager,
        const WorldCollisionSystem& collisionSystem,
        const sf::RenderWindow* window);
};
