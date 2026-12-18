#pragma once

#include "include/enemies/shared/Enemy.hpp"
#include "include/GameConfig.hpp"
#include <array.hpp>

class FinalBoss final : public Enemy
{
public:
    FinalBoss();

    void setArenaBounds(const sf::FloatRect& bounds);
    void setHp(int newHp) override;
    void draw(sf::RenderWindow& window) override;

    void setInvulnerable(bool value);
    bool isInvulnerable() const;
    void damageShield(int amount);

    int getShieldHp() const;
    int getMaxShieldHp() const;
    int getPhase() const;
    bool isStunned() const;
    bool isTeleporting() const;

    bool consumePortalRequest();
    bool consumePhaseFlash();
    bool consumeShieldBreakFlash();
    void clearAttacks();

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float deltaTime, Player& player) override;

private:
    struct EnergyOrb
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float radius;
        float remainingLifetime;
        int damage;
        sf::Color color;
    };

    struct LightningBeam
    {
        sf::Vector2f start;
        sf::Vector2f end;
        float timer = 0.f;
        float warningDuration = GameConfig::FinalBoss::BeamWarningDuration;
        float activeDuration = GameConfig::FinalBoss::BeamActiveDuration;
        int damage = GameConfig::FinalBoss::Phase1BeamDamage;
        bool hitPlayer = false;
        sf::Color color;
    };

    sf::FloatRect arenaBounds{
        {120.f, 520.f},
        {1600.f, 160.f}
    };

    Designar::DynArray<EnergyOrb> orbs;
    Designar::DynArray<LightningBeam> beams;

    bool invulnerable = false;
    int phase = 1;
    int shieldHp = GameConfig::FinalBoss::MaxShieldHealth;
    float stunTimer = 0.f;
    float hitFlashTimer = 0.f;
    float visualTimer = 0.f;

    bool teleporting = false;
    float teleportTimer = 0.f;
    float teleportBurstTimer = 0.f;
    float teleportCooldownTimer = 3.5f;
    sf::Vector2f teleportTarget{0.f, 0.f};

    float orbCooldownTimer = 1.4f;
    float beamCooldownTimer = 3.0f;
    float portalCooldownTimer = 6.0f;

    bool pendingPortalRequest = false;
    bool pendingPhaseFlash = false;
    bool pendingShieldBreakFlash = false;

    void onShieldBroken();
    void enterPhase(int nextPhase);
    sf::Color getPhaseColor() const;
    float getTeleportCooldown() const;
    float getOrbCooldown() const;
    float getBeamCooldown() const;

    void updateOrbs(float deltaTime, Player& player);
    void updateBeams(float deltaTime, Player& player);
    void spawnOrbFan(const Player& player);
    void spawnBeamAttack(const Player& player);

    NodeStatus stepStunned(float deltaTime);
    NodeStatus stepTeleport(float deltaTime, const Player& player);
    NodeStatus stepBeamCast(float deltaTime, const Player& player);
    NodeStatus stepOrbVolley(float deltaTime, const Player& player);
    NodeStatus stepHover(float deltaTime, const Player& player);

    void drawBeams(sf::RenderWindow& window) const;
    void drawOrbs(sf::RenderWindow& window) const;
};