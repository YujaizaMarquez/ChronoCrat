#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/shared/Enemy.hpp"
#include <cstddef>

class Scientist : public Enemy
{
public:
    Scientist();

    void setCollisionGeometry(
        const Designar::DynArray<sf::FloatRect>& projectileAreas,
        const sf::FloatRect& bounds);
    void setSquadSlot(
        std::size_t slot,
        std::size_t squadSize,
        float worldScale);
    void draw(sf::RenderWindow& window) override;

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float deltaTime, Player& player) override;
    void updateChase(
        float deltaTime,
        const Player& player) override;
    void updateAttack(float deltaTime, Player& player) override;

private:
    const Designar::DynArray<sf::FloatRect>* projectileCollisionAreas = nullptr;
    sf::FloatRect worldBounds;
    Designar::DynArray<Bullet> projectiles;
    float shotCooldown = GameConfig::Level2::ScientistShotCooldown;
    float shotTimer = 0.f;
    float preferredDistance = GameConfig::Soldier::FarthestShooterDistance;
    float minimumDistance = GameConfig::Soldier::DefaultMinimumDistance;
    float meleeRange = GameConfig::Soldier::MeleeRange;
    float laneTolerance = GameConfig::Soldier::LaneTolerance;
    float flankArrivalDistance = GameConfig::Soldier::FlankArrivalDistance;
    float flankReachedDistance = GameConfig::Soldier::FlankReachedDistance;
    sf::Vector2f flankOffset = {0.f, 0.f};
    bool isFlanker = false;
    bool shootingAnimationActive = false;

    bool hasLineOfSight(const sf::Vector2f& target) const;
    bool hasReachedFlankPosition(const Player& player) const;
    void setShootingAnimation(bool active);
};