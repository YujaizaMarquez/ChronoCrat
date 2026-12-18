#pragma once

#include "include/levels/LevelState.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/WorldCollisionSystem.hpp"

class PresentLevel1EncounterDirector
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
        const sf::RenderWindow* window) const;
};
