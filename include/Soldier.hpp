#pragma once

#include "Bullet.hpp"
#include "Enemy.hpp"
#include "GameConfig.hpp"
#include <cstddef>
#include <optional>
#include <string>

class Soldier final : public Enemy
{
public:
    explicit Soldier(bool ambushGuard = false);
    explicit Soldier(const std::string& dataPath);

    void setCollisionGeometry(
        const Designar::DynArray<sf::FloatRect>& projectileAreas,
        const sf::FloatRect& worldBounds);
    void setSquadSlot(std::size_t slot, std::size_t squadSize);
    void setEncirclementSlot(
        std::size_t slot,
        std::size_t squadSize,
        float flankRadius,
        float visualScale);
    void setRangedCombatStats(
        float cooldown,
        int damage,
        float projectileSpeed = GameConfig::Soldier::ProjectileSpeed,
        float initialShotDelay = 0.f);
    void setFiringAnimation(
        sf::Texture& texture,
        int frameWidth,
        int frameHeight,
        int frameCount,
        float frameDuration,
        float visualScale);
    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) override;

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float deltaTime, Player& player) override;
    void updateChase(float deltaTime, const Player& player) override;
    void updateAttack(float deltaTime, Player& player) override;

private:
    Soldier(const std::string& dataPath, bool ambushGuard);

    const Designar::DynArray<sf::FloatRect>* projectileCollisionAreas = nullptr;
    sf::FloatRect worldBounds;
    Designar::DynArray<Bullet> bullets;
    float shotCooldown = GameConfig::Soldier::ShotCooldown;
    float shotTimer = 0.f;
    float projectileSpeed = GameConfig::Soldier::ProjectileSpeed;
    int projectileDamage = GameConfig::Soldier::ProjectileDamage;
    float laneTolerance = GameConfig::Soldier::LaneTolerance;
    float preferredDistance = GameConfig::Soldier::FarthestShooterDistance;
    float minimumDistance = GameConfig::Soldier::DefaultMinimumDistance;
    float meleeRange = GameConfig::Soldier::MeleeRange;
    sf::Vector2f flankOffset = {0.f, 0.f};
    bool isFlanker = false;
    bool isAmbushGuard = false;
    bool ambushAttackAnimationActive = false;
    float ambushVisualScale = 1.f;
    sf::Texture ambushAttackTexture;
    std::optional<sf::Sprite> ambushAttackSprite;
    std::optional<Animation> ambushAttackAnimation;
    std::optional<sf::Sprite> firingAnimationSprite;
    std::optional<Animation> firingAnimation;
    float firingVisualScale = 1.f;
    bool firingAnimationActive = false;
    bool rangedOnly = false;
    static constexpr float muzzleOffset = GameConfig::Soldier::MuzzleOffset;
    static constexpr float muzzleHeight = GameConfig::Soldier::MuzzleHeight;

    void setAmbushAttackAnimation(bool active);
    bool hasLineOfSight(const sf::Vector2f& target) const;
    bool hasReachedFlankPosition(const Player& player) const;
};
