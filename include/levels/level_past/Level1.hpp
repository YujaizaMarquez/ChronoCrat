#pragma once

#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include "include/Player.hpp"
#include "include/GameConfig.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <optional>
#include <random>

class Level1 final : public LevelState
{
public:
    Level1(sf::RenderWindow* window, Game* game);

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
    void spawnEncounter(int encounterIndex, const LevelEncounter& encounter) override;

private:
    struct BackgroundExplosion
    {
        sf::Vector2f position;
        float age;
    };

    struct IncomingShell
    {
        sf::Vector2f target;
        float age;
    };

    struct ImpactSite
    {
        sf::Vector2f position;
        float fireRemaining;
        float scorchRemaining;
        float fireDamageTimer;
    };

    Player player;
    EnemyEncounterManager enemyEncounterManager;
    WorldCollisionSystem collisionSystem;
    PlayerWeaponSystem playerWeaponSystem;
    PlayerWeaponSystem::Config weaponSystemConfig{
        GameConfig::Level1::PlayerBulletSpawnOffsetX,
        GameConfig::Level1::PlayerBulletSpawnOffsetY,
        GameConfig::Level1::PlayerBulletSpeed,
        GameConfig::Level1::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        GameConfig::Level1::EquippedWeaponFacingOffset,
        GameConfig::Level1::EquippedWeaponHeightOffset
    };
    Designar::DynArray<BackgroundExplosion> backgroundExplosions;
    Designar::DynArray<IncomingShell> incomingShells;
    Designar::DynArray<ImpactSite> impactSites;
    sf::FloatRect worldBounds;
    std::mt19937 randomEngine{std::random_device{}()};
    float backgroundExplosionTimer = 1.5f;
    float artilleryTimer = 2.4f;
    float fogTimer = 0.f;
    float bossReinforcementTimer = 0.f;
    std::size_t bossReinforcementWavesRemaining = 0;
    bool levelCompleted = false;
    bool playerDefeated = false;

    void updateBossReinforcements(float deltaTime);
    void spawnBossReinforcements();
    void updateBattleEffects(float deltaTime);
    void drawBackgroundExplosions();
    void drawArtilleryEffects();
    void drawWarFog();
};