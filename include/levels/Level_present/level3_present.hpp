#pragma once

#include "include/Player.hpp"
#include "include/enemies/era2/AlienBoss.hpp"
#include "include/enemies/era2/PresentGuard.hpp"
#include "include/levels/LevelState.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2ProjectileSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"

#include <cstddef>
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

    Player player;
    GuardTextures guardTextures;
    GuardTextures alienTextures;
    sf::Texture rocketTexture;
    std::optional<sf::Sprite> rocketSprite;
    EnemyEncounterManager enemyEncounterManager;
    PresentLevel2ProjectileSystem projectileSystem;
    WorldCollisionSystem collisionSystem;
    PlayerWeaponSystem playerWeaponSystem;
    AlienBoss* moonBoss = nullptr;
    std::vector<EnemyBeam> enemyBeams;
    std::vector<BubbleVent> bubbleVents;
    std::vector<GreenBubble> greenBubbles;
    TargetRing targetRing;
    Phase phase = Phase::Earth;
    float rocketLaunchTimer = 0.f;
    sf::Vector2f rocketPosition{0.f, 0.f};
    bool playerDefeated = false;
    bool levelCompleted = false;
    float moonAlienSpawnTimer = 0.f;
    std::size_t moonAlienSpawnIndex = 0;
    std::size_t moonAlienKillCount = 0;
    float visualTimer = 0.f;

    float getWorldScale() const;
    void configureCollisionSystem(float scale);
    sf::FloatRect getPlayerHurtbox() const;
    sf::Vector2f getPlayerCenter() const;
    void spawnGuards(float scale);
    void updateManagedEnemies(
        float deltaTime,
        const EnemyEncounterManager::ShouldUpdate& shouldUpdate);
    void handleManagedEnemyRemoved(Enemy& enemy);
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
    void updateMoonAlienSpawning(float deltaTime, float scale);
    std::size_t getActiveMoonAlienCount() const;
    void spawnMoonBoss(float scale);
    void handleMoonBossRemoved(Enemy& enemy);
    void updateTargetRing(float deltaTime, float scale);
    void drawTargetRing(float scale);
    void updatePlayerProjectiles(float deltaTime);
    void updateRocketLaunch(float deltaTime, float scale);
    void beginMoonPhase(float scale);
    void drawRocket(float scale);
};
