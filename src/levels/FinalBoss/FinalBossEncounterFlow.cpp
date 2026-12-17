#include "include/levels/FinalBossEncounterFlow.hpp"

#include "include/GameConfig.hpp"

#include <algorithm>
#include <cmath>

void FinalBossEncounterFlow::beginIntro(FinalBoss& boss)
{
    phase = Phase::Intro;
    introTimeRemaining = GameConfig::FinalBoss::IntroDuration;
    boss.setInvulnerable(true);
}

void FinalBossEncounterFlow::updateIntro(
    float deltaTime,
    FinalBoss& boss)
{
    if (!isIntroActive())
    {
        return;
    }

    introTimeRemaining = std::max(0.f, introTimeRemaining - deltaTime);
    if (introTimeRemaining <= 0.f)
    {
        phase = Phase::Fighting;
        boss.setInvulnerable(false);
    }
}

bool FinalBossEncounterFlow::isIntroActive() const
{
    return phase == Phase::Intro;
}

float FinalBossEncounterFlow::getIntroTimeRemaining() const
{
    return isIntroActive() ? introTimeRemaining : 0.f;
}

void FinalBossEncounterFlow::beginDefeatCinematic(const FinalBoss& boss)
{
    phase = Phase::DefeatCinematic;
    defeatTimeRemaining = GameConfig::FinalBoss::DefeatDuration;
    defeatExplosionTick = 0.f;
    defeatPosition = boss.getPosition();
}

bool FinalBossEncounterFlow::updateDefeatCinematic(
    float deltaTime,
    FinalBossEffects& effects)
{
    if (!isDefeatCinematicActive())
    {
        return false;
    }

    defeatTimeRemaining =
        std::max(0.f, defeatTimeRemaining - deltaTime);
    defeatExplosionTick -= deltaTime;
    if (defeatExplosionTick <= 0.f)
    {
        defeatExplosionTick =
            GameConfig::FinalBoss::DefeatExplosionInterval;
        const float seed = defeatTimeRemaining * 19.7f;
        const sf::Vector2f offset{
            std::cos(seed) * 58.f,
            -60.f + std::sin(seed * 1.7f) * 42.f
        };
        effects.addExplosion(defeatPosition + offset, 0.45f, 110.f);
        if (defeatTimeRemaining <= 0.45f)
        {
            effects.triggerScreenFlash(sf::Color(255, 250, 235), 0.45f);
        }
    }

    return defeatTimeRemaining <= 0.f;
}

bool FinalBossEncounterFlow::isDefeatCinematicActive() const
{
    return phase == Phase::DefeatCinematic;
}

bool FinalBossEncounterFlow::shouldLockPlayerControls() const
{
    return isDefeatCinematicActive() || isComplete();
}

bool FinalBossEncounterFlow::isComplete() const
{
    return phase == Phase::Complete;
}

void FinalBossEncounterFlow::markComplete()
{
    phase = Phase::Complete;
}
