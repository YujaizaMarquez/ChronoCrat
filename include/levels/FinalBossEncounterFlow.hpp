#pragma once

#include "include/enemies/shared/FinalBoss.hpp"
#include "include/levels/FinalBossEffects.hpp"

class FinalBossEncounterFlow
{
public:
    void beginIntro(FinalBoss& boss);
    void updateIntro(float deltaTime, FinalBoss& boss);
    bool isIntroActive() const;
    float getIntroTimeRemaining() const;

    void beginDefeatCinematic(const FinalBoss& boss);
    bool updateDefeatCinematic(
        float deltaTime,
        FinalBossEffects& effects);
    bool isDefeatCinematicActive() const;
    bool shouldLockPlayerControls() const;
    bool isComplete() const;
    void markComplete();

private:
    enum class Phase
    {
        NotStarted,
        Intro,
        Fighting,
        DefeatCinematic,
        Complete
    };

    Phase phase = Phase::NotStarted;
    float introTimeRemaining = 0.f;
    float defeatTimeRemaining = 0.f;
    float defeatExplosionTick = 0.f;
    sf::Vector2f defeatPosition{0.f, 0.f};
};
