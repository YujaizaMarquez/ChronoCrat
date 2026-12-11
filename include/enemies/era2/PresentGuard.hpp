#pragma once

#include "include/managers/Animation.hpp"
#include "include/enemies/shared/Enemy.hpp"

#include <functional>
#include <optional>
#include <string>

struct GuardTextures
{
    sf::Texture walk;
    sf::Texture attack;
    sf::Texture fire;
    sf::Texture death;

    void load();
    void load(
        const char* walkPath,
        const char* attackPath,
        const char* firePath,
        const char* deathPath);
};

class PresentGuard final : public Enemy
{
public:
    enum class Role
    {
        AmbushMelee,
        ShieldFormation,
        PursuitShooter
    };

    using ProjectileCallback =
        std::function<void(const sf::Vector2f& muzzlePos, int damage)>;

    PresentGuard(
        Role role,
        const GuardTextures& textures,
        float worldScale);

    void setFormationSlot(
        std::size_t slotIndex,
        const sf::Vector2f& targetPos);
    void updateFormationTarget(const sf::Vector2f& targetPos);
    std::size_t getFormationSlot() const;
    Role getRole() const;
    void setProjectileCallback(ProjectileCallback callback);
    void setStaggerCooldown(float initialCooldown);
    void setGuardVisualScale(float scale);
    void setRangedAttackStats(float range, int damage, float cooldown);

    void setHp(int newHp) override;
    void draw(sf::RenderWindow& window) override;

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float dt, Player& player) override;

private:
    enum class VisualClip
    {
        Walk,
        Attack,
        Fire,
        Death
    };

    Role role;
    const GuardTextures& textures;
    float worldScale = 1.f;
    float visualScale = 2.3f;

    std::optional<sf::Sprite> guardSprite;
    std::optional<Animation> guardAnimation;
    VisualClip activeClip = VisualClip::Walk;

    std::size_t formationSlot = 0;
    sf::Vector2f formationTarget{0.f, 0.f};
    float moveSpeed = 195.f;
    float rangedAttackRange = 0.f;
    float shotCooldown = 2.6f;
    float shotTimer = 1.0f;
    int rangedDamage = 6;
    float hitFlashTimer = 0.f;
    float deathTimer = 0.f;
    bool dying = false;

    ProjectileCallback onFireProjectile;

    void switchVisualClip(VisualClip clip, bool loop);
    NodeStatus stepGuardDeath(float dt, Player& player);
    NodeStatus stepMarchToFormation(float dt, const Player& player);
    NodeStatus stepGuardMelee(float dt, Player& player);
    NodeStatus stepGuardRangedShot(float dt, const Player& player);
    NodeStatus stepGuardChase(float dt, const Player& player);
    NodeStatus stepGuardHold(float dt, const Player& player);
};