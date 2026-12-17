#include "include/levels/Level_future/ChavezneitorReinforcement.hpp"

#include "include/GameConfig.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

void ChavezneitorReinforcement::beginEncounter(
    FutureMiniBossEncounterDirector::BossSpawn bossSpawn)
{
    boss = std::move(bossSpawn.enemy);
    entranceTarget = bossSpawn.targetPosition;
    entering = true;
    started = true;
    introTimer = GameConfig::FutureMiniBoss::BossIntroDuration;
    lastPosition = entranceTarget;
}

ChavezneitorReinforcement::Events ChavezneitorReinforcement::update(
    float deltaTime,
    Player& player,
    bool playerDefeated,
    const WorldCollisionSystem& collisionSystem,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    Events events;
    if (introTimer > 0.f)
    {
        introTimer = std::max(0.f, introTimer - deltaTime);
        if (introTimer <= 0.f && boss != nullptr)
        {
            boss->setInvulnerable(false);
        }
    }

    if (boss == nullptr)
    {
        return events;
    }

    const sf::Vector2f previousPosition = boss->getPosition();
    const bool wasEntering = entering;
    if (entering)
    {
        const sf::Vector2f difference = entranceTarget - boss->getPosition();
        const float distance =
            std::sqrt(difference.x * difference.x + difference.y * difference.y);
        if (distance <= GameConfig::FutureMiniBoss::EnemyEntryArrivalDistance)
        {
            boss->setPosition(entranceTarget);
            boss->move({0.f, 0.f}, deltaTime);
            entering = false;
        }
        else
        {
            boss->move(difference / distance, deltaTime);
            collisionSystem.resolveMovement(
                *boss,
                previousPosition,
                activeArenaBounds);
            boss->update(deltaTime);
        }
    }

    if (!wasEntering)
    {
        if (introTimer > 0.f)
        {
            boss->setFacingRight(
                player.getPosition().x >= boss->getPosition().x);
            boss->update(deltaTime);
        }
        else
        {
            boss->updateAI(deltaTime, player);
            collisionSystem.resolveMovement(
                *boss,
                previousPosition,
                activeArenaBounds);
        }
    }

    if (!playerDefeated && introTimer <= 0.f)
    {
        player.attackTarget(*boss);
    }

    lastPosition = boss->getPosition();
    events.phaseTwoFlash = boss->consumePhaseTwoFlash();
    events.orbitalStrikeRequested = boss->consumeOrbitalStrikeRequest();
    events.summonRequested = boss->consumeSummonRequest();
    events.phaseTwo = boss->isPhaseTwo();

    if (boss->getHp() <= 0)
    {
        defeatCinematic = true;
        defeatTimer = GameConfig::FutureMiniBoss::BossDefeatDuration;
        defeatExplosionTick = 0.f;
        boss->clearBullets();
        entering = false;
        events.defeatStarted = true;
    }

    return events;
}

ChavezneitorReinforcement::Events
ChavezneitorReinforcement::updateDefeatCinematic(
    float deltaTime,
    bool canFinish)
{
    Events events;
    if (!defeatCinematic)
    {
        return events;
    }

    defeatTimer = std::max(0.f, defeatTimer - deltaTime);
    defeatExplosionTick -= deltaTime;
    if (defeatExplosionTick <= 0.f)
    {
        defeatExplosionTick =
            GameConfig::FutureMiniBoss::BossDefeatExplosionInterval;
        const float seed = defeatTimer * 17.3f;
        const sf::Vector2f offset{
            std::cos(seed) * 48.f,
            -52.f + std::sin(seed * 1.9f) * 34.f
        };
        events.defeatExplosionRequested = true;
        events.effectPosition = lastPosition + offset;
        events.defeatFinishingFlash = defeatTimer <= 0.40f;
    }

    events.defeatFinished = defeatTimer <= 0.f && canFinish;
    return events;
}

void ChavezneitorReinforcement::finishDefeatCinematic()
{
    defeatCinematic = false;
    boss.reset();
    entering = false;
}

Chavezneitor* ChavezneitorReinforcement::getBoss() const
{
    return boss.get();
}

sf::Vector2f ChavezneitorReinforcement::getLastPosition() const
{
    return lastPosition;
}

float ChavezneitorReinforcement::getIntroTimeRemaining() const
{
    return introTimer;
}

bool ChavezneitorReinforcement::hasStarted() const
{
    return started;
}

bool ChavezneitorReinforcement::isDefeatCinematicActive() const
{
    return defeatCinematic;
}
