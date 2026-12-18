#pragma once

#include "include/levels/LevelState.hpp"
#include "include/managers/EnemyEncounterManager.hpp"

class FutureLevel2EncounterDirector
{
public:
    static Designar::DynArray<LevelEncounter> createEncounters(
        const sf::RenderWindow* window);

    void spawnEncounter(
        int encounterIndex,
        const LevelEncounter& encounter,
        EnemyEncounterManager& enemyEncounterManager,
        const sf::RenderWindow* window) const;
};
