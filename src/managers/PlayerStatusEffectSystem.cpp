#include "include/managers/PlayerStatusEffectSystem.hpp"
#include "include/GameConfig.hpp"
#include "include/Player.hpp"
#include <algorithm>

void PlayerStatusEffectSystem::applyBleed()
{
    bleedRemainingTimer = GameConfig::PlayerStatusEffect::BleedDuration;
    if (bleedTickTimer <= 0.f)
    {
        bleedTickTimer = GameConfig::PlayerStatusEffect::BleedTickInterval;
    }
}

void PlayerStatusEffectSystem::clearBleed()
{
    bleedRemainingTimer = 0.f;
    bleedTickTimer = 0.f;
}

void PlayerStatusEffectSystem::update(Player& player, float deltaTime)
{
    bleedDamageThisUpdate = false;
    if (bleedRemainingTimer <= 0.f || player.isDead())
    {
        return;
    }

    bleedRemainingTimer = std::max(0.f, bleedRemainingTimer - deltaTime);
    bleedTickTimer -= deltaTime;

    if (bleedTickTimer <= 0.f)
    {
        const int hpBeforeDamage = player.getHp();
        player.setHp(std::max(
            0,
            hpBeforeDamage -
                GameConfig::PlayerStatusEffect::BleedDamagePerTick));
        bleedDamageThisUpdate = player.getHp() < hpBeforeDamage;
        bleedTickTimer = GameConfig::PlayerStatusEffect::BleedTickInterval;
    }
}

bool PlayerStatusEffectSystem::isBleeding() const
{
    return bleedRemainingTimer > 0.f;
}

float PlayerStatusEffectSystem::getBleedRemainingFraction() const
{
    return std::clamp(
        bleedRemainingTimer / GameConfig::PlayerStatusEffect::BleedDuration,
        0.f,
        1.f);
}

bool PlayerStatusEffectSystem::didBleedDamageThisUpdate() const
{
    return bleedDamageThisUpdate;
}
