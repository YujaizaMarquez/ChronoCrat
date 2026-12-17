#pragma once

#include "include/enemies/era3/Chavezneitor.hpp"
#include "include/levels/LevelState.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include <memory>
#include <optional>

class FutureMiniBossEncounterDirector
{
public:
    struct BossSpawn
    {
        std::unique_ptr<Chavezneitor> enemy;
        sf::Vector2f targetPosition;
    };

    static Designar::DynArray<LevelEncounter> createEncounters(
        const sf::RenderWindow* window);

    std::optional<BossSpawn> spawnEncounter(
        int encounterIndex,
        const LevelEncounter& encounter,
        EnemyEncounterManager& enemyEncounterManager,
        const WorldCollisionSystem& collisionSystem,
        const sf::RenderWindow* window) const;

    void spawnBossReinforcements(
        bool phaseTwo,
        const std::optional<LevelArenaBounds>& activeArenaBounds,
        EnemyEncounterManager& enemyEncounterManager,
        const WorldCollisionSystem& collisionSystem,
        const sf::RenderWindow* window) const;
};
