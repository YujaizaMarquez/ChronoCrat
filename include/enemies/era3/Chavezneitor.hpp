#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/shared/Enemy.hpp"
#include "include/GameConfig.hpp"
#include <array.hpp>

class Chavezneitor final : public Enemy
{
public:
    Chavezneitor();

    void setCollisionGeometry(
        const Designar::DynArray<sf::FloatRect>& projectileAreas,
        const sf::FloatRect& bounds);

    void setHp(int newHp) override;
    void draw(sf::RenderWindow& window) override;

    void setInvulnerable(bool value);
    bool isInvulnerable() const;
    bool isPhaseTwo() const;
    bool isExposed() const;
    bool isSummoning() const;

    bool consumeSummonRequest();
    bool consumeOrbitalStrikeRequest();
    bool consumePhaseTwoFlash();
    void clearBullets();

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float deltaTime, Player& player) override;

private:
    const Designar::DynArray<sf::FloatRect>* projectileCollisionAreas = nullptr;
    sf::FloatRect worldBounds;
    Designar::DynArray<Bullet> bullets;

    bool invulnerable = false;
    bool phaseTwoActive = false;
    bool pendingPhaseTwoFlash = false;
    float phaseTwoPulseTimer = 0.f;

    bool summoning = false;
    bool exposed = false;
    float summonTimer = 0.f;
    float summonCooldownTimer = GameConfig::Chavezneitor::SummonCooldown;
    float exposedHitFlashTimer = 0.f;
    bool threshold75Triggered = false;
    bool threshold50Triggered = false;
    bool threshold25Triggered = false;
    bool pendingSummonRequest = false;
    bool pendingOrbitalRequest = false;

    bool meleeWindingUp = false;
    float meleeWindupTimer = 0.f;

    int burstShotsRemaining = 0;
    float burstShotTimer = 0.f;
    float burstCooldownTimer = 0.8f;

    void activatePhaseTwo();
    bool shouldStartSummon() const;
    float getCurrentMeleeRange() const;
    int getCurrentMeleeDamage() const;
    float getCurrentMeleeCooldown() const;
    float getCurrentMeleeWindup() const;
    float getCurrentSpeedMultiplier() const;
    bool isAlignedForBurst(const Player& player) const;

    NodeStatus stepSummonSignal(float deltaTime, const Player& player);
    NodeStatus stepBossMelee(float deltaTime, Player& player);
    NodeStatus stepBurstAttack(float deltaTime, const Player& player);
    NodeStatus stepReposition(float deltaTime, const Player& player);
};