#pragma once

#include "Bullet.hpp"
#include "EnemyFactory.hpp"
#include "Knight.hpp"
#include "Player.hpp"
#include "levels/LevelState.hpp"
#include <array.hpp>
#include <memory>
#include <optional>
#include <vector>

class PastLevel3 final : public LevelState
{
public:
    PastLevel3(sf::RenderWindow* window, Game* game);

protected:
    Player& getPlayer() override;
    sf::Vector2f getPlayerPosition() const override;
    void handleLevelEvent(sf::Event& event) override;
    void updateLevel(
        float deltaTime,
        bool playerMovementBlocked,
        std::optional<LevelArenaBounds> activeArenaBounds) override;
    void drawWorld() override;
    void drawHud() override;
    void spawnEncounter(
        int encounterIndex,
        const LevelEncounter& encounter) override;

private:
    struct FireProjectile
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float remainingTime;
        float targetY;
        float radius;
        int damage;
        bool falling;
    };

    struct FirePatch
    {
        sf::Vector2f position;
        float radius;
        float remainingTime;
        float damageTimer;
    };

    Player player;
    EnemyFactory enemyFactory;
    std::unique_ptr<Enemy> dragon;
    std::vector<std::unique_ptr<Knight>> knights;
    std::vector<FireProjectile> fireProjectiles;
    std::vector<FirePatch> firePatches;
    Designar::DynArray<Bullet> playerBullets;
    sf::FloatRect worldBounds;
    Designar::DynArray<sf::FloatRect> movementCollisionAreas;
    Designar::DynArray<sf::FloatRect> projectileCollisionAreas;
    float worldScale = 1.f;
    float fogTimer = 0.f;
    float stompCooldown = 0.f;
    float stompWindupRemaining = 0.f;
    float stompImpactRemaining = 0.f;
    sf::Vector2f stompTargetPosition;
    sf::Vector2f stompImpactPosition;
    float flightRemaining = 0.f;
    float landingRemaining = 0.f;
    float dragonFlightHeight = 0.f;
    float landingImpactRemaining = 0.f;
    sf::Vector2f landingImpactPosition;
    float fallingFireballTimer = 0.f;
    float biteTimer = 0.f;
    float biteWindupRemaining = 0.f;
    float biteImpactRemaining = 0.f;
    sf::Vector2f biteImpactPosition;
    float breathCooldown = 0.f;
    float breathWindupRemaining = 0.f;
    float breathRemaining = 0.f;
    bool breathHit = false;
    float horizontalFireballTimer = 0.f;
    float burnRemaining = 0.f;
    float burnDamageTimer = 0.f;
    float gemPulseTimer = 0.f;
    int activeEncounterIndex = -1;
    std::size_t nextKnightSpawnIndex = 0;
    int phase = 1;
    bool dragonFlying = false;
    bool playerDefeated = false;
    bool levelCompleted = false;
    bool gemAvailable = false;
    bool gemCollected = false;

    void initializeCollisionAreas();
    void resolveMovement(
        Entity& entity,
        const sf::Vector2f& previousPosition,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    bool collidesAt(const sf::Vector2f& position) const;
    void updateKnights(
        float deltaTime,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    void updateKnightSpawns();
    void spawnKnight();
    void moveDragonTowardsPlayer(float deltaTime, float preferredDistance);
    void updateDragon(float deltaTime);
    void updatePlayerAttacks();
    void updatePlayerWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);
    void updateFireEffects(float deltaTime);
    void updatePhaseThresholds();
    void beginPhase(int nextPhase);
    void updateGem();
    void startBurning();
    void damagePlayer(int damage);
    bool isDragonVulnerable() const;
    void drawFog();
    void drawDragonHealthBar();
    void drawMagicGem() const;
};
