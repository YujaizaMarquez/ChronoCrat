#pragma once

#include "include/enemies/shared/Enemy.hpp"
#include <array.hpp>
#include <cstddef>

class Caveman final : public Enemy
{
public:
    enum class Variant
    {
        Melee,
        Spear
    };

    explicit Caveman(Variant variant);

    void setCollisionGeometry(
        const Designar::DynArray<sf::FloatRect>& collisionAreas,
        const sf::FloatRect& worldBounds);
    void draw(sf::RenderWindow& window) override;

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float deltaTime, Player& player) override;

private:
    enum class LungePhase
    {
        None,
        Retreat,
        Charge
    };

    struct SpearProjectile
    {
        sf::Vector2f position;
        float direction;
        float remainingLifetime;
    };

    Variant variant;
    const Designar::DynArray<sf::FloatRect>* collisionAreas = nullptr;
    sf::FloatRect worldBounds;
    Designar::DynArray<SpearProjectile> spears;
    LungePhase lungePhase = LungePhase::None;
    sf::Vector2f retreatStartPosition;
    sf::Vector2f lungeDirection{1.f, 0.f};
    float lungePhaseTimer = 0.f;
    float lungeCooldownTimer = 0.f;
    float spearCooldownTimer = 0.f;
    float visualTimer = 0.f;
    bool frenzied = false;
    bool lungeHitApplied = false;

    NodeStatus stepMeleeChase(float deltaTime, const Player& player);
    NodeStatus stepLunge(float deltaTime, Player& player);
    NodeStatus stepSpearAttack(float deltaTime, Player& player);
    void updateSpears(float deltaTime, Player& player);
    void drawSpears(sf::RenderWindow& window) const;
};
