#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/shared/EnemyFactory.hpp"
#include "include/Player.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <memory>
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
    struct EnemyEntrance
    {
        Enemy* enemy;
        sf::Vector2f target;
    };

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
    EnemyFactory enemyFactory;
    Designar::DynArray<std::unique_ptr<Enemy>> enemies;
    Designar::DynArray<std::unique_ptr<Enemy>> looseEnemies;
    Designar::DynArray<EnemyEntrance> enteringEnemies;
    Designar::DynArray<std::unique_ptr<Item>> worldWeapons;
    Designar::DynArray<sf::FloatRect> movementCollisionAreas;
    Designar::DynArray<sf::FloatRect> projectileCollisionAreas;
    Designar::DynArray<Bullet> playerBullets;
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
    Enemy* bossEnemy = nullptr;
    int activeEncounterIndex = -1;
    bool levelCompleted = false;
    bool playerDefeated = false;

    void initializeCollisionAreas();
    bool collidesAt(const sf::Vector2f& position) const;
    void resolveMovement(
        Entity& entity,
        const sf::Vector2f& previousPosition,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    void updateWorldWeapon(float deltaTime);
    void updatePlayerWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);
    void updateLooseEnemies(float deltaTime);
    void updateBossReinforcements(float deltaTime);
    void spawnBossReinforcements();
    void updateBattleEffects(float deltaTime);
    void drawBackgroundExplosions();
    void drawArtilleryEffects();
    void drawWarFog();
    void drawAmmoCounter(int ammo);
};