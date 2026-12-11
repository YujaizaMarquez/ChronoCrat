#pragma once

#include "include/managers/Animation.hpp"
#include "include/Entity.hpp"
#include "include/Player.hpp"

#include <optional>
#include <vector>

class PresentTank final : public Entity
{
public:
    static constexpr int MaxHealth = 400;
    static constexpr int BombHitsToDestroy = 4;
    static constexpr int BombDamage = MaxHealth / BombHitsToDestroy;

    PresentTank();

    void loadAssets();
    void activate(const sf::Vector2f& worldPosition, float worldScale);
    void deactivate();

    bool isActive() const;
    bool isAlive() const;
    bool consumeDestroyedEvent();
    sf::FloatRect getHitbox() const;

    void setHp(int newHp) override;
    void applyBombDamage();
    void applyRocketDamage();

void updateTank(
    float deltaTime,
    float worldScale,
    Player& player,
    const sf::FloatRect& playerHurtbox,
    float walkableMinY,
    float walkableMaxY,
    bool allowFiring);

    void draw(sf::RenderWindow& window) override;
    void drawEffects(sf::RenderWindow& window, float worldScale) const;

private:
    struct TankShell
    {
        sf::Vector2f start;
        sf::Vector2f target;
        sf::Vector2f position;
        float elapsed = 0.f;
        float flightDuration = 1.f;
    };

    struct TankExplosion
    {
        sf::Vector2f position;
        float age = 0.f;
        float radiusMap = 110.f;
        float duration = 0.5f;
    };

    sf::Texture tankTexture;
    std::optional<sf::Sprite> tankSprite;
    std::optional<Animation> tankAnimation;
    int frameWidth = 128;
    int frameHeight = 64;
    float currentWorldScale = 1.f;

    bool active = false;
    bool destroyedEventPending = false;
    float fireTimer = 1.2f;
    float hitFlashTimer = 0.f;

    std::vector<TankShell> shells;
    std::vector<TankExplosion> explosions;

    float getSpriteScale() const;
    void launchShell(const sf::Vector2f& targetFeet, float worldScale);
    void handleDestruction();
};