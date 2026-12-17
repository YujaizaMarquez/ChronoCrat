#pragma once

#include "include/Player.hpp"
#include "include/levels/Level_future/FutureMiniBossEncounterDirector.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include <memory>
#include <optional>

class ChavezneitorReinforcement
{
public:
    struct Events
    {
        bool phaseTwoFlash = false;
        bool orbitalStrikeRequested = false;
        bool summonRequested = false;
        bool phaseTwo = false;
        bool defeatStarted = false;
        bool defeatExplosionRequested = false;
        bool defeatFinishingFlash = false;
        bool defeatFinished = false;
        sf::Vector2f effectPosition{0.f, 0.f};
    };

    void beginEncounter(
        FutureMiniBossEncounterDirector::BossSpawn bossSpawn);
    Events update(
        float deltaTime,
        Player& player,
        bool playerDefeated,
        const WorldCollisionSystem& collisionSystem,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    Events updateDefeatCinematic(float deltaTime, bool canFinish);
    void finishDefeatCinematic();

    Chavezneitor* getBoss() const;
    sf::Vector2f getLastPosition() const;
    float getIntroTimeRemaining() const;
    bool hasStarted() const;
    bool isDefeatCinematicActive() const;

private:
    std::unique_ptr<Chavezneitor> boss;
    bool entering = false;
    sf::Vector2f entranceTarget{0.f, 0.f};
    bool started = false;
    float introTimer = 0.f;
    bool defeatCinematic = false;
    float defeatTimer = 0.f;
    float defeatExplosionTick = 0.f;
    sf::Vector2f lastPosition{0.f, 0.f};
};
