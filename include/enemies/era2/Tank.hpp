#pragma once

#include "include/enemies/shared/Enemy.hpp"
#include "include/managers/Animation.hpp"

#include <functional>
#include <optional>
#include <string>
#include <vector>

class Tank final : public Enemy
{
public:
    struct Data
    {
        struct Sprite
        {
            std::string primaryPath;
            std::string fallbackPath;
            int primaryFrameWidth;
            int fallbackFrameWidth;
            float visualScale;
            float animationFrameDuration;
            float hitboxWidthScale;
            float hitboxHeightScale;
        };

        struct Health
        {
            int maximum;
            int bombHitsToDestroy;
            float bulletArmorMultiplier;
            int minimumBulletDamage;
            float bulletHitFlashDuration;
            float bombHitFlashDuration;
            float rocketHitFlashDuration;
        };

        struct Movement
        {
            float speed;
            float preferredDistance;
            float minimumDistance;
            float verticalDeadZone;
            float verticalSpeedMultiplier;
            float retreatSpeedMultiplier;
        };

        struct Shell
        {
            float interval;
            float initialDelay;
            float speed;
            float arcHeight;
            float visualRadius;
            float explosionRadius;
            float explosionDuration;
            int damage;
            float minimumFlightDuration;
            float maximumFlightDuration;
            float muzzleOffsetXScale;
            float muzzleOffsetYScale;
        };

        struct Destruction
        {
            float radius;
            float duration;
        };

        Sprite sprite;
        Health health;
        Movement movement;
        Shell shell;
        Destruction destruction;

        static Data loadData(const std::string& path);
    };

    enum class Slot
    {
        First,
        Second,
        Extra
    };

    Tank(Slot slot, const Data& data);

    void loadAssets();
    void setExplosionCallback(std::function<void()> callback);
    void activate(
        const sf::Vector2f& worldPosition,
        float worldScale,
        float walkableMinY,
        float walkableMaxY,
        float playerHurtboxWidth,
        float playerHurtboxHeight);
    void setFiringEnabled(bool enabled);

    bool isAlive() const;
    bool consumeDestroyedEvent();
    Slot getSlot() const;
    bool isDead() const override;
    bool shouldResolveWorldCollision() const override;
    sf::FloatRect getHitbox() const;

    void setHp(int newHp) override;
    void applyBombDamage();
    void applyRocketDamage();

    void draw(sf::RenderWindow& window) override;
    void drawEffects(sf::RenderWindow& window, float worldScale) const;

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float deltaTime, Player& player) override;
    bool usesBaseMeleeDamage() const override;

private:
    struct TankShell
    {
        sf::Vector2f start;
        sf::Vector2f target;
        sf::Vector2f position;
        float elapsed;
        float flightDuration;
    };

    struct TankExplosion
    {
        sf::Vector2f position;
        float age;
        float radiusMap;
        float duration;
    };

    Slot slot;
    Data data;
    sf::Texture tankTexture;
    std::optional<sf::Sprite> tankSprite;
    std::optional<Animation> tankAnimation;
    int frameWidth = 128;
    int frameHeight = 64;
    float currentWorldScale = 1.f;

    bool active = false;
    bool destroyedEventPending = false;
    bool firingEnabled = true;
    float fireTimer = 0.f;
    float hitFlashTimer = 0.f;
    float walkableMinY = 0.f;
    float walkableMaxY = 0.f;
    float playerHurtboxWidth = 0.f;
    float playerHurtboxHeight = 0.f;
    std::function<void()> explosionCallback;

    std::vector<TankShell> shells;
    std::vector<TankExplosion> explosions;

    float getSpriteScale() const;
    void updateTank(float deltaTime, Player& player);
    void launchShell(const sf::Vector2f& targetFeet, float worldScale);
    void handleDestruction();
};