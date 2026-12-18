#pragma once

#include "include/enemies/shared/Enemy.hpp"
#include "include/managers/Animation.hpp"

#include <functional>
#include <optional>

class AlienBoss final : public Enemy
{
public:
    using BeamCallback =
        std::function<void(const sf::Vector2f& muzzle, int damage)>;
    using ProjectileCallback =
        std::function<void(const sf::Vector2f& start, const sf::Vector2f& target)>;

    AlienBoss(
        const sf::Vector2f& worldPosition,
        float worldScale,
        bool facingRight,
        BeamCallback beamCallback,
        ProjectileCallback projectileCallback);

    bool isDying() const;
    int getPhase() const;
    void draw(sf::RenderWindow& window) override;
    bool shouldResolveWorldCollision() const override;

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float dt, Player& player) override;
    bool usesBaseMeleeDamage() const override;

private:
    sf::Texture attackTexture;
    sf::Texture deathTexture;
    std::optional<sf::Sprite> sprite;
    Animation animation{64, 64};
    BeamCallback onFireBeam;
    ProjectileCallback onFireProjectile;
    sf::Vector2f groundPosition;
    sf::Vector2f jumpStart;
    sf::Vector2f jumpTarget;
    float worldScale = 1.f;
    int phase = 1;
    float shotCooldown = 0.8f;
    float eyeRayCooldown = 1.f;
    float jumpCooldown = 0.f;
    float jumpTimer = 0.f;
    float jumpHeight = 0.f;
    float deathTimer = 0.f;
    bool jumping = false;
    bool dying = false;

    NodeStatus stepBoss(float dt, Player& player);
    NodeStatus stepDeath(float dt, Player& player);
    void updateSprite();
};
