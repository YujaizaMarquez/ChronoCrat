#pragma once

#include "Animation.hpp"
#include "Bullet.hpp"
#include "EnemyFactory.hpp"
#include "Player.hpp"
#include "Soldier.hpp"
#include "item/Weapon.hpp"
#include "levels/LevelState.hpp"

#include <memory>
#include <optional>
#include <vector>

class Level2Present final : public LevelState
{
public:
    Level2Present(sf::RenderWindow* window, Game* game);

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
    struct SniperProjectile
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float remainingLifetime;
        bool homesIn;
    };

    struct TearGasBomb
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float targetY;
        float animationTimer = 0.f;
        int frame = 0;
    };

    struct TearGasCloud
    {
        sf::Vector2f position;
        float age = 0.f;
    };

    struct SecurityProjectile
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float remainingLifetime;
        float radius;
        int damage;
        bool firedByMaduro;
    };

    struct TankBomb
    {
        sf::Vector2f start;
        sf::Vector2f target;
        sf::Vector2f position;
        float elapsed = 0.f;
        float flightDuration;
    };

    struct TankExplosion
    {
        sf::Vector2f position;
        float age = 0.f;
        float radiusMap = GameConfig::PresentLevel2::TankBombExplosionRadiusMap;
        float duration = GameConfig::PresentLevel2::TankBombExplosionDuration;
    };

    struct ExplosiveBombPickup
    {
        sf::Vector2f position;
    };

    struct PlayerBomb
    {
        sf::Vector2f start;
        sf::Vector2f target;
        sf::Vector2f position;
        float elapsed = 0.f;
        float flightDuration;
    };

    Player player;
    EnemyFactory enemyFactory;
    Designar::DynArray<std::unique_ptr<Enemy>> ambushGuards;
    Entity sniperTarget;
    sf::Texture sniperTexture;
    std::optional<sf::Sprite> sniperSprite;
    sf::Texture tankTexture;
    std::optional<sf::Sprite> tankSprite;
    std::optional<Animation> tankAnimation;
    sf::Vector2f tankWorldPosition;
    std::vector<TankBomb> tankBombs;
    std::vector<TankExplosion> tankExplosions;
    std::vector<ExplosiveBombPickup> explosiveBombPickups;
    std::vector<PlayerBomb> playerBombs;
    int tankHp = GameConfig::PresentLevel2::TankHealth;
    std::size_t tankStage = 0;
    sf::Texture maduroTexture;
    std::optional<sf::Sprite> maduroSprite;
    std::optional<Animation> maduroAnimation;
    sf::Texture firingGuardTexture;
    std::vector<std::unique_ptr<Soldier>> firingGuards;
    std::vector<SecurityProjectile> securityProjectiles;
    std::vector<SniperProjectile> sniperProjectiles;
    sf::Texture tearGasBombTexture;
    std::optional<sf::Sprite> tearGasBombSprite;
    std::vector<TearGasBomb> tearGasBombs;
    std::vector<TearGasCloud> tearGasClouds;
    Designar::DynArray<Bullet> playerBullets;
    float sniperAnimationTimer = 0.f;
    float sniperShotTimer = 0.f;
    float maduroShotTimer = 0.f;
    float tankBombTimer = 1.f;
    float tankReinforcementTimer = 0.f;
    float tearGasBombTimer = 2.f;
    int sniperFrame = 0;
    int sniperShotsFired = 0;
    bool sniperActivated = false;
    bool sniperDropSpawned = false;
    bool tankActivated = false;
    bool tankReinforcementWavePending = false;
    bool tankReinforcementsSpawned = false;
    bool maduroEncounterActivated = false;
    bool maduroDefendersSpawned = false;
    bool playerDefeated = false;
    bool levelCompleted = false;

    void printMapCoordinates(const sf::Vector2i& pixelPosition) const;
    bool isInsideBusCollisionArea(const sf::Vector2f& position) const;
    void updateSniper(float deltaTime);
    void fireSniperProjectile(float scale);
    void updateSniperProjectiles(float deltaTime);
    void drawSniperProjectiles();
    void updateTank(float deltaTime, float scale);
    void updateTankBombs(float deltaTime, float scale);
    void launchTankBomb(float scale);
    void drawTankBombs(float scale);
    void activateTank(float mapX, float scale);
    bool tryPickupExplosiveBomb();
    void launchExplosiveBomb(float scale);
    void updatePlayerBombs(float deltaTime, float scale);
    void drawExplosiveBombPickups(float scale);
    void drawPlayerBombs(float scale);
    void spawnTankReinforcements(float scale);
    void spawnMaduroDefenders(float scale);
    void spawnFiringGuard(
        float scale,
        const sf::Vector2f& mapPosition,
        std::size_t staggerIndex,
        std::size_t totalGuardCount);
    void fireSecurityProjectile(
        const sf::Vector2f& position,
        float scale,
        int damage,
        bool firedByMaduro);
    void updateSecurityEncounter(float deltaTime, float scale);
    void updateSecurityProjectiles(float deltaTime);
    void drawSecurityProjectiles();
    void updateTearGasBombs(float deltaTime);
    void drawTearGasBombs();
    void updatePlayerWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);
    void drawAmmoCounter(int ammo);
};
