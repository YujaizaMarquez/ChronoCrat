#include "include/levels/LevelState/LevelEncounterSystem.hpp"

#include <utility>

LevelEncounterSystem::LevelEncounterSystem(
    Designar::DynArray<LevelEncounter> encounterList)
    : encounters(std::move(encounterList)),
      statuses(static_cast<int>(encounters.size()), Status::Pending)
{
}

void LevelEncounterSystem::processTriggers(
    float playerX,
    const std::function<void(int, const LevelEncounter&)>& spawnEncounter)
{
    for (int index = 0; index < static_cast<int>(encounters.size()); ++index)
    {
        if (statuses[index] != Status::Pending ||
            !canActivateEncounter(index, playerX))
        {
            continue;
        }

        statuses[index] = Status::Active;
        spawnEncounter(index, encounters[index]);
    }
}

void LevelEncounterSystem::completeEncounter(int encounterIndex)
{
    if (encounterIndex < 0 ||
        encounterIndex >= static_cast<int>(statuses.size()) ||
        statuses[encounterIndex] != Status::Active)
    {
        return;
    }

    statuses[encounterIndex] = Status::Completed;
}

bool LevelEncounterSystem::areAllEncountersCompleted() const
{
    for (std::size_t index = 0; index < statuses.size(); ++index)
    {
        if (statuses[index] != Status::Completed)
        {
            return false;
        }
    }

    return true;
}

bool LevelEncounterSystem::isPlayerMovementBlocked() const
{
    for (std::size_t index = 0; index < encounters.size(); ++index)
    {
        if (encounters[index].type == LevelEncounter::Type::Wave &&
            statuses[index] == Status::Active)
        {
            return true;
        }
    }

    return false;
}

std::optional<LevelArenaBounds>
LevelEncounterSystem::getActiveArenaBounds() const
{
    for (std::size_t index = 0; index < encounters.size(); ++index)
    {
        if (statuses[index] == Status::Active &&
            encounters[index].arenaBounds.has_value())
        {
            return encounters[index].arenaBounds;
        }
    }

    return std::nullopt;
}

bool LevelEncounterSystem::canActivateEncounter(
    int encounterIndex,
    float playerX) const
{
    const LevelEncounter& encounter = encounters[encounterIndex];
    if (encounter.type == LevelEncounter::Type::Wave)
    {
        for (std::size_t index = 0; index < statuses.size(); ++index)
        {
            if (statuses[index] == Status::Active &&
                encounters[index].type == LevelEncounter::Type::Wave)
            {
                return false;
            }
        }
    }

    if (encounter.trigger == LevelEncounter::Trigger::AtPosition)
    {
        return playerX >= encounter.triggerX;
    }

    return encounterIndex > 0 &&
           statuses[encounterIndex - 1] == Status::Completed;
}
