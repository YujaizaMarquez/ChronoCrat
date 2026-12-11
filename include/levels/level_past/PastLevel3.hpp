#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/era1/Knight.hpp"
#include "include/Player.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <memory>
#include <optional>
#include <string>
#include <vector>

struct DragonEncounterData
{
    std::string jsonPath;
    float triggerMapX = 0.f;
    float spawnMapX = 0.f;
    float spawnMapY = 0.f;
    int health = 0;
    float visualScale = 1.f;
    float chaseSpeed = 0.f;
    float followDistance = 0.f;
    float phaseTwoHealthFraction = 0.f;
    float phaseThreeHealthFraction = 0.f;
    float stompCooldown = 0.f;
    float stompWindup = 0.f;
    float stompImpactDuration = 0.f;
    float stompRadius = 0.f;
    float stompApproachDistance = 0.f;
    int stompDamage = 0;
    float flightDuration = 0.f;
    float flightAltitudeMapY = 0.f;
    float flightTransitionDuration = 0.f;
    float landingDuration = 0.f;
    float landingImpactDuration = 0.f;
    float landingImpactRadius = 0.f;
    float fallingFireballInterval = 0.f;
    float fallingFireballSpeed = 0.f;
    float fallingFireballLifetime = 0.f;
    float fallingFireballRadius = 0.f;
    float fallingFireballSpawnOffsetY = 0.f;
    int fallingFireballDamage = 0;
    float fireballImpactRadius = 0.f;
    float firePatchDuration = 0.f;
    float firePatchDamageInterval = 0.f;
    float biteRange = 0.f;
    float biteCooldown = 0.f;
    float biteAfterLandingDelay = 0.f;
    float biteWindup = 0.f;
    float biteImpactDuration = 0.f;
    float biteImpactRadius = 0.f;
    float biteVerticalRange = 0.f;
    float biteTelegraphHeight = 0.f;
    float biteTelegraphOffsetY = 0.f;
    int biteDamage = 0;
    float breathCooldown = 0.f;
    float breathWindup = 0.f;
    float breathDuration = 0.f;
    float breathVerticalRange = 0.f;
    int breathDamage = 0;
    float horizontalFireballInterval = 0.f;
    float horizontalFireballSpeed = 0.f;
    float horizontalFireballLifetime = 0.f;
    float horizontalFireballRadius = 0.f;
    float horizontalFireballSpawnOffsetX = 0.f;
    int horizontalFireballDamage = 0;
    float burnDuration = 0.f;
    float burnDamageInterval = 0.f;
    int burnDamage = 0;
    float gemPickupRadius = 0.f;
    unsigned int rewardCoins = 0;
};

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
    PastLevel3(
        sf::RenderWindow* window,
        Game* game,
        DragonEncounterData dragonData,
        KnightData knightData);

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

    struct DragonDeathBurst
    {
        sf::Vector2f position;
        float timer = 0.f;
        float duration = 0.45f;
        float maxRadius = 85.f;
        sf::Color outerColor{185, 65, 235};
        sf::Color coreColor{255, 235, 190};
    };

    Player player;
    std::unique_ptr<Enemy> dragon;
    std::vector<std::unique_ptr<Knight>> knights;
    std::vector<FireProjectile> fireProjectiles;
    std::vector<FirePatch> firePatches;
    Designar::DynArray<Bullet> playerBullets;
    sf::FloatRect worldBounds;
    Designar::DynArray<sf::FloatRect> movementCollisionAreas;
    Designar::DynArray<sf::FloatRect> projectileCollisionAreas;
    float worldScale = 1.f;
    DragonEncounterData dragonData;
    KnightData knightData;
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
    Designar::DynArray<DragonDeathBurst> dragonDeathBursts;
    sf::Vector2f dragonDeathPosition{0.f, 0.f};
    float dragonDefeatTimer = 0.f;
    float dragonDefeatBurstTick = 0.f;
    float deathFlashAlpha = 0.f;
    bool dragonDefeatCinematic = false;
    float dragonGroundY = 0.f;
    float knightReinforcementTimer = 0.f;

    void initializeCollisionAreas();
    void resolveMovement(
        Entity& entity,
        const sf::Vector2f& previousPosition,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    bool collidesAt(const sf::Vector2f& position) const;
    void updateKnights(
        float deltaTime,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    void updateKnightSpawns(float deltaTime);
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
    void startDragonDefeatCinematic();
    void updateDragonDefeatCinematic(float deltaTime);
    void updateDragonDeathEffects(float deltaTime);
    void drawDragonDeathEffects();
};
