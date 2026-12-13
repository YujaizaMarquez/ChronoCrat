#pragma once

#include "include/enemies/shared/Enemy.hpp"
#include "include/Player.hpp"
#include <SFML/Graphics.hpp>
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

class Dragon final : public Enemy
{
public:
    static DragonEncounterData loadData(const std::string& jsonPath);

    Dragon(
        const DragonEncounterData& data,
        float worldScale,
        const sf::FloatRect& worldBounds);

    void update(float deltaTime, Player& player);
    void draw(sf::RenderWindow& window) override;
    void drawEffects(
        sf::RenderWindow& window,
        const Player& player);
    void drawWorldHealthBar(sf::RenderWindow& window) const;
    void drawHud(
        sf::RenderWindow& window,
        const sf::Vector2u& windowSize) const;

    bool isVulnerable() const;
    bool isDefeatCinematicActive() const;
    bool consumeDefeatFinished();
    const sf::Vector2f& getDefeatPosition() const;
    unsigned int getRewardCoins() const;
    float getGemPickupRadius() const;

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

    struct DeathBurst
    {
        sf::Vector2f position;
        float timer = 0.f;
        float duration = 0.45f;
        float maxRadius = 85.f;
        sf::Color outerColor{185, 65, 235};
        sf::Color coreColor{255, 235, 190};
    };

    DragonEncounterData data;
    float worldScale = 1.f;
    sf::FloatRect worldBounds;
    float groundY = 0.f;
    float visualTimer = 0.f;

    float stompCooldown = 0.f;
    float stompWindupRemaining = 0.f;
    float stompImpactRemaining = 0.f;
    sf::Vector2f stompTargetPosition;
    sf::Vector2f stompImpactPosition;

    float flightRemaining = 0.f;
    float landingRemaining = 0.f;
    float flightHeight = 0.f;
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

    int phase = 1;
    bool flying = false;
    bool defeatCinematic = false;
    bool defeatFinished = false;
    bool gemAvailable = false;
    float defeatTimer = 0.f;
    float defeatBurstTick = 0.f;
    float deathFlashAlpha = 0.f;
    sf::Vector2f defeatPosition{0.f, 0.f};

    std::vector<FireProjectile> fireProjectiles;
    std::vector<FirePatch> firePatches;
    std::vector<DeathBurst> deathBursts;

    void moveTowardsPlayer(
        float deltaTime,
        float preferredDistance,
        const Player& player);
    void updatePhaseThresholds();
    void beginPhase(int nextPhase);
    void updateFireEffects(float deltaTime, Player& player);
    void updateDefeatCinematic(float deltaTime);
    void updateDeathEffects(float deltaTime);
    void startDefeatCinematic();
    void startBurning();
    void damagePlayer(Player& player, int damage);

    void drawFirePatches(sf::RenderWindow& window);
    void drawFireProjectiles(sf::RenderWindow& window);
    void drawShadow(sf::RenderWindow& window);
    void drawLandingImpact(sf::RenderWindow& window);
    void drawDeathEffects(sf::RenderWindow& window);
    void drawTelegraphs(sf::RenderWindow& window);
    void drawBreath(sf::RenderWindow& window);
    void drawBurn(sf::RenderWindow& window, const Player& player);
    static void drawFlameTongue(
        sf::RenderWindow& window,
        const sf::Vector2f& base,
        float width,
        float height,
        float sway,
        const sf::Color& color);
};
