#pragma once

#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include "include/levels/LevelState.hpp"

class FutureLevel1EncounterDirector
{
public:
    static Designar::DynArray<LevelEncounter> createEncounters(
        const sf::RenderWindow* window);

    void spawnEncounter(
        int encounterIndex,
        const LevelEncounter& encounter,
        EnemyEncounterManager& enemyEncounterManager,
        const WorldCollisionSystem& collisionSystem,
        const sf::RenderWindow* window) const;
};
