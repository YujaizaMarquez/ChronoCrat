#include "include/levels/level_past/PastLevel3EncounterDirector.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>
#include <utility>

Designar::DynArray<LevelEncounter>
PastLevel3EncounterDirector::createEncounters(
    float scale,
    const DragonEncounterData& dragonData)
{
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append({
        LevelEncounter::Type::Boss,
        LevelEncounter::Trigger::AtPosition,
        dragonData.triggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    });
    return encounters;
}

void PastLevel3EncounterDirector::beginEncounter()
{
    reinforcementTimer = 6.f;
}

std::vector<sf::Vector2f>
PastLevel3EncounterDirector::updateKnightSpawns(
    float deltaTime,
    const KnightData& knightData,
    std::size_t activeKnightCount,
    const sf::Vector2f& playerPosition,
    const sf::FloatRect& worldBounds,
    float worldScale,
    bool spawningEnabled,
    bool dragonAlive)
{
    std::vector<sf::Vector2f> spawnPositions;
    if (!spawningEnabled)
    {
        return spawnPositions;
    }

    while (nextKnightSpawnIndex < knightData.spawnMapPositions.size() &&
           activeKnightCount + spawnPositions.size() <
               knightData.maximumActive &&
           playerPosition.x >=
               knightData.spawnMapPositions[nextKnightSpawnIndex] *
                   worldScale)
    {
        spawnPositions.push_back(getKnightSpawnPosition(
            knightData,
            playerPosition,
            worldBounds,
            worldScale));
        ++nextKnightSpawnIndex;
    }

    if (dragonAlive &&
        nextKnightSpawnIndex < knightData.spawnMapPositions.size() &&
        activeKnightCount + spawnPositions.size() <
            knightData.maximumActive)
    {
        reinforcementTimer -= std::max(0.f, deltaTime);
        if (reinforcementTimer <= 0.f)
        {
            spawnPositions.push_back(getKnightSpawnPosition(
                knightData,
                playerPosition,
                worldBounds,
                worldScale));
            ++nextKnightSpawnIndex;
            reinforcementTimer = 7.5f;
        }
    }

    return spawnPositions;
}

sf::Vector2f PastLevel3EncounterDirector::getKnightSpawnPosition(
    const KnightData& knightData,
    const sf::Vector2f& playerPosition,
    const sf::FloatRect& worldBounds,
    float worldScale)
{
    const float minimumX =
        worldBounds.position.x +
        GameConfig::PastLevel3::BodyHalfWidth * worldScale;
    const float maximumX =
        worldBounds.position.x + worldBounds.size.x -
        GameConfig::PastLevel3::BodyHalfWidth * worldScale;
    float spawnX =
        playerPosition.x + knightData.entryOffsetMapX * worldScale;
    if (spawnX > maximumX)
    {
        spawnX =
            playerPosition.x - knightData.entryOffsetMapX * worldScale;
    }
    spawnX = std::clamp(spawnX, minimumX, maximumX);
    return {spawnX, playerPosition.y};
}
