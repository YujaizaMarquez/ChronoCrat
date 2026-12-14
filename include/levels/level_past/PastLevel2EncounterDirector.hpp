#pragma once

#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include "include/levels/LevelState.hpp"

class PastLevel2EncounterDirector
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
};
