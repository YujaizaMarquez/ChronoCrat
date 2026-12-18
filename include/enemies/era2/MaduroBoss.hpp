#pragma once

#include "include/managers/Animation.hpp"
#include "include/enemies/shared/Enemy.hpp"

#include <functional>
#include <optional>
#include <vector>

class MaduroBoss final : public Enemy
{
public:
    static constexpr int MaxHealth = 900;
    static constexpr int MaxReinforcementWaves = 2;

    using ProjectileCallback =
        std::function<void(const sf::Vector2f& muzzlePos, int damage)>;

    MaduroBoss();

    void loadAssets(const sf::Vector2f& worldPosition, float worldScale, float worldMaxX);
    void activateEncounter();
    bool isEncounterActive() const;

    void setActiveShieldGuardCount(std::size_t count);
    std::size_t getActiveShieldGuardCount() const;
    void setProjectileCallback(ProjectileCallback callback);

    bool consumeReinforcementRequest();
    bool isEscaping() const;
    bool isEscapeFinished() const;
    float getEscapeProgress() const;

    void setHp(int newHp) override;
    void draw(sf::RenderWindow& window) override;
    void drawEffects(sf::RenderWindow& window, float worldScale) const;
    bool shouldResolveWorldCollision() const override;

protected:
    void buildBehaviorTree() override;
    void updateAdditionalSystems(float dt, Player& player) override;

private:
    struct EscapeSmoke
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float age = 0.f;
        float lifetime = 1.0f;
        float baseRadius = 24.f;
    };

    sf::Texture bossTexture;
    std::optional<sf::Sprite> bossSprite;
    std::optional<Animation> bossAnimation;
    float visualScale = 2.75f;
    float currentWorldScale = 1.f;
    float escapeTargetX = 6400.f;

    bool encounterActive = false;
    std::size_t activeShieldGuards = 0;
    int reinforcementWavesCalled = 0;
    bool threshold65Called = false;
    bool threshold30Called = false;
    bool pendingReinforcementRequest = false;
    float reinforcementCooldown = 6.0f;
    float commandPulseTimer = 0.f;

    float shotTimer = 1.4f;
    float hitFlashTimer = 0.f;

    bool escaping = false;
    bool escapeFinished = false;
    float escapeTimer = 0.f;
    float smokeSpawnTimer = 0.f;
    std::vector<EscapeSmoke> escapeSmokes;

    ProjectileCallback onFireProjectile;

    void beginEscapeCinematic();
    void spawnSmokeBurst(const sf::Vector2f& center, int count);
    bool shouldCallReinforcements() const;

    NodeStatus stepEscapeCinematic(float dt, Player& player);
    NodeStatus stepCallReinforcements(float dt, const Player& player);
    NodeStatus stepFireShot(float dt, const Player& player);
    NodeStatus stepHoldCommand(float dt, const Player& player);
};