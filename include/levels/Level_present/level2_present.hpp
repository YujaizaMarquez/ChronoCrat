#pragma once

#include "include/Bullet.hpp"
#include "include/Player.hpp"
#include "include/item/Weapon.hpp"
#include "include/levels/LevelState.hpp"
#include "include/levels/Level_present/MaduroBoss.hpp"
#include "include/levels/Level_present/PresentGuard.hpp"
#include "include/levels/Level_present/PresentTank.hpp"

#include <memory>
#include <optional>
#include <string>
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
    struct EnemyProjectile
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float remainingLifetime = 2.5f;
        float radius = 6.f;
        int damage = 8;
        bool homesIn = false;
        sf::Color color = sf::Color(255, 220, 90);
    };

    struct TearGasBomb
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float targetY = 0.f;
        float animationTimer = 0.f;
        int frame = 0;
    };

    struct TearGasCloud
    {
        sf::Vector2f position;
        float age = 0.f;
    };

    struct BombPickup
    {
        sf::Vector2f position;
    };

    struct ThrownBomb
    {
        sf::Vector2f start;
        sf::Vector2f target;
        sf::Vector2f position;
        float elapsed = 0.f;
        float flightDuration = 0.8f;
    };

    struct RocketProjectile
    {
        sf::Vector2f position;
        float velocityX = 0.f;
        float remainingLifetime = 1.6f;
    };

    struct ExplosionFx
    {
        sf::Vector2f position;
        float age = 0.f;
        float duration = 0.45f;
        float radiusMap = 120.f;
    };

    Player player;
    GuardTextures guardTextures;
    std::vector<std::unique_ptr<PresentGuard>> guards;

    Entity sniperTarget;
    sf::Texture sniperTexture;
    std::optional<sf::Sprite> sniperSprite;
    float sniperAnimTimer = 0.f;
    float sniperShotTimer = 1.2f;
    int sniperFrame = 0;
    int sniperShotsFired = 0;
    bool sniperActivated = false;
    bool sniperDropSpawned = false;

    PresentTank tank;
    PresentTank extraTank;
    int tankStage = 0;
    bool tankPairActivated = false;
    bool tankReinforcementsPending = false;
    float tankReinforcementsTimer = 0.f;

    MaduroBoss maduroBoss;
    bool maduroDefendersSpawned = false;

    sf::Texture tearGasTexture;
    std::optional<sf::Sprite> tearGasSprite;
    std::vector<TearGasBomb> tearGasBombs;
    std::vector<TearGasCloud> tearGasClouds;
    float tearGasSpawnTimer = 2.4f;
    float tearGasDamageCooldown = 0.f;

    std::vector<BombPickup> bombPickups;
    std::vector<ThrownBomb> thrownBombs;
    int carriedExplosiveBombs = 0;
    float bombRespawnTimer = 0.f;

    Designar::DynArray<Bullet> playerBullets;
    std::vector<RocketProjectile> rockets;
    std::vector<EnemyProjectile> enemyProjectiles;
    std::vector<ExplosionFx> explosions;

    bool playerDefeated = false;
    bool levelCompleted = false;

    float getWorldScale() const;
    sf::FloatRect getPlayerHurtbox() const;
    sf::Vector2f getPlayerCenter() const;
    bool isInsideBusObstacle(const sf::Vector2f& worldPos) const;

    void configureDropsAndStarterGear(float scale);
    void spawnAmbushGuards(float scale, float centerMapX, std::size_t count);
    sf::Vector2f getMaduroFormationPos(std::size_t slot, float scale) const;
    void spawnMaduroShieldRing(float scale, bool fillEmptyOnly);

    bool tryPickupExplosiveBomb(float scale);
    void throwExplosiveBomb(float scale);

    void updateSniper(float dt, float scale);
    void updateTearGas(float dt, float scale);
    void updateThrownBombs(float dt, float scale);
    void updatePlayerWeapon(float dt);
    void updatePlayerBullets(float dt);
    void updateRockets(float dt, float scale);
    void updateEnemyProjectiles(float dt, float scale);
    void updateExplosions(float dt);
    void updateTankProgression(float dt, float scale);
    void updateMaduroEncounter(float dt, float scale);

    void spawnEnemyProjectile(
        const sf::Vector2f& start,
        float speedMap,
        float radiusMap,
        int damage,
        bool homesIn,
        const sf::Color& color,
        float scale);

    void drawSniperAndGas(float scale);
    void drawBombsAndRockets(float scale);
    void drawHealthBar(
        const sf::Vector2f& pos,
        const sf::Vector2f& size,
        int hp,
        int maxHp,
        const sf::Color& fillColor);
    void drawAmmoAndBombsHud(const sf::Vector2u& windowSize);
    void drawMaduroHud(const sf::Vector2u& windowSize);
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
    void drawAmmoCounter(int ammo);
};