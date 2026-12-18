#pragma once

#include "include/enemies/shared/Enemy.hpp"

#include <functional>
#include <optional>

class Sniper final : public Enemy
{
public:
    using ProjectileCallback = std::function<void(
        const sf::Vector2f& muzzlePosition,
        bool homesIn)>;

    Sniper(const sf::Vector2f& position, float worldScale);

    void activate();
    void setProjectileCallback(ProjectileCallback callback);
    void draw(sf::RenderWindow& window) override;
    bool shouldResolveWorldCollision() const override;

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float deltaTime, Player& player) override;

private:
    sf::Texture texture;
    std::optional<sf::Sprite> sprite;
    ProjectileCallback onFireProjectile;
    float worldScale;
    float animationTimer = 0.f;
    float shotTimer;
    int frame = 0;
    int shotsFired = 0;
    bool activated = false;
};
