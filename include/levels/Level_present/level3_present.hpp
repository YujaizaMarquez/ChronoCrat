#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/Player.hpp"
#include "include/enemies/era2/PresentGuard.hpp"
#include "include/levels/LevelState.hpp"

#include <optional>
#include <vector>

class Level3Present final : public LevelState
{
public:
    Level3Present(sf::RenderWindow* window, Game* game);

protected:
    Player& getPlayer() override;
    sf::Vector2f getPlayerPosition() const override;
    void handleLevelEvent(sf::Event& event) override;
    void updateLevel(
        float deltaTime,
        bool movementBlocked,
        std::optional<LevelArenaBounds> activeArenaBounds) override;
    void drawWorld() override;
    void drawHud() override;
    void spawnEncounter(
        int encounterIndex,
        const LevelEncounter& encounter) override;

private:
    enum class Phase
    {
        Earth,
        RocketLaunch,
        Moon
    };

    struct EnemyBeam
    {
        sf::Vector2f start;
        sf::Vector2f end;
        float timer = 0.f;
        float warningDuration = 0.f;
        float activeDuration = 0.f;
        int damage = 0;
        bool hitPlayer = false;
        sf::Color color;
    };

    struct TargetRing
    {
        sf::Vector2f position;
        float timer = 0.f;
        float cooldown = 0.f;
        bool locked = false;
        bool spawnRight = true;
    };

    struct BubbleVent
    {
        sf::Vector2f position;
        float cooldown = 0.f;
    };

    struct GreenBubble
    {
        sf::Vector2f position;
        sf::Vector2f origin;
        float age = 0.f;
        float radius = 16.f;
    };

    struct AlienShot
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float radius = 0.f;
        float lifetime = 0.f;
        int damage = 0;
    };

    struct MoonBoss
    {
        Entity target;
        sf::Texture attackTexture;
        sf::Texture deathTexture;
        std::optional<sf::Sprite> sprite;
        sf::Vector2f groundPosition;
        sf::Vector2f jumpStart;
        sf::Vector2f jumpTarget;
        int phase = 1;
        int animationFrame = 0;
        float animationTimer = 0.f;
        float shotCooldown = 0.f;
        float eyeRayCooldown = 0.f;
        float jumpCooldown = 0.f;
        float jumpTimer = 0.f;
        float jumpHeight = 0.f;
        float deathTimer = 0.f;
        bool jumping = false;
        bool dying = false;
        bool rewardGiven = false;
    };

    Player player;
    GuardTextures guardTextures;
    GuardTextures alienTextures;
    sf::Texture rocketTexture;
    std::optional<sf::Sprite> rocketSprite;
    std::vector<std::unique_ptr<PresentGuard>> guards;
    std::vector<std::unique_ptr<PresentGuard>> moonAliens;
    std::unique_ptr<MoonBoss> moonBoss;
    std::vector<EnemyBeam> enemyBeams;
    std::vector<Bullet> playerBullets;
    std::vector<AlienShot> alienShots;
    std::vector<BubbleVent> bubbleVents;
    std::vector<GreenBubble> greenBubbles;
    TargetRing targetRing;
    Phase phase = Phase::Earth;
    float rocketLaunchTimer = 0.f;
    sf::Vector2f rocketPosition{0.f, 0.f};
    bool playerDefeated = false;
    bool levelCompleted = false;
    bool moonBossSpawned = false;
    float moonAlienSpawnTimer = 0.f;
    std::size_t moonAlienSpawnIndex = 0;
    std::size_t moonAlienKillCount = 0;
    float visualTimer = 0.f;

    float getWorldScale() const;
    sf::FloatRect getPlayerHurtbox() const;
    sf::Vector2f getPlayerCenter() const;
    void spawnGuards(float scale);
    void spawnEnemyBeam(
        const sf::Vector2f& muzzle,
        int damage,
        sf::Color color = sf::Color(80, 235, 255));
    void updateEnemyBeams(float deltaTime);
    void drawEnemyBeams();
    void updateMoonHazards(float deltaTime, float scale);
    void drawMoonHazards(float scale);
    void spawnMoonAliens(float scale);
    void spawnMoonAlienWave(float scale);
    void updateMoonAliens(float deltaTime, float scale);
    void spawnMoonBoss(float scale);
    void updateMoonBoss(float deltaTime, float scale);
    void drawMoonBoss(float scale);
    void updateAlienShots(float deltaTime, float scale);
    void drawAlienShots() const;
    void updateTargetRing(float deltaTime, float scale);
    void drawTargetRing(float scale);
    void updatePlayerWeapon(float deltaTime, float scale);
    void updatePlayerBullets(float deltaTime);
    void updateRocketLaunch(float deltaTime, float scale);
    void beginMoonPhase(float scale);
    void drawRocket(float scale);
};
