#pragma once

#include <SFML/Graphics.hpp>
#include <array.hpp>
#include <functional>
#include <optional>
#include <string>

struct LevelEnemySpawn
{
    std::string enemyType;
    sf::Vector2f position;
};

struct LevelArenaBounds
{
    float minimumX;
    float maximumX;
};

struct LevelEncounter
{
    enum class Type
    {
        LooseEnemies,
        Wave,
        Boss
    };

    enum class Trigger
    {
        AtPosition,
        AfterPrevious
    };

    Type type;
    Trigger trigger;
    float triggerX = 0.f;
    Designar::DynArray<LevelEnemySpawn> enemies;
    std::optional<LevelArenaBounds> arenaBounds;
};

class LevelEncounterSystem
{
public:
    explicit LevelEncounterSystem(
        Designar::DynArray<LevelEncounter> encounters);

    void processTriggers(
        float playerX,
        const std::function<void(int, const LevelEncounter&)>& spawnEncounter);
    void completeEncounter(int encounterIndex);
    bool areAllEncountersCompleted() const;
    bool isPlayerMovementBlocked() const;
    std::optional<LevelArenaBounds> getActiveArenaBounds() const;

private:
    enum class Status
    {
        Pending,
        Active,
        Completed
    };

    Designar::DynArray<LevelEncounter> encounters;
    Designar::DynArray<Status> statuses;

    bool canActivateEncounter(int encounterIndex, float playerX) const;
};
