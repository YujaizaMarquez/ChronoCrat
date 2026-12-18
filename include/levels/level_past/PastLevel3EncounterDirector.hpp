#pragma once

#include "include/enemies/era1/Dragon.hpp"
#include "include/enemies/era1/Knight.hpp"
#include "include/levels/LevelState.hpp"
#include <vector>

class PastLevel3EncounterDirector
{
public:
    static Designar::DynArray<LevelEncounter> createEncounters(
        float scale,
        const DragonEncounterData& dragonData);

    void beginEncounter();

    std::vector<sf::Vector2f> updateKnightSpawns(
        float deltaTime,
        const KnightData& knightData,
        std::size_t activeKnightCount,
        const sf::Vector2f& playerPosition,
        const sf::FloatRect& worldBounds,
        float worldScale,
        bool spawningEnabled,
        bool dragonAlive);

private:
    std::size_t nextKnightSpawnIndex = 0;
    float reinforcementTimer = 0.f;

    static sf::Vector2f getKnightSpawnPosition(
        const KnightData& knightData,
        const sf::Vector2f& playerPosition,
        const sf::FloatRect& worldBounds,
        float worldScale);
};
