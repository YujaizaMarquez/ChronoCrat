#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/era3/Chavezneitor.hpp"
#include "include/enemies/shared/Enemy.hpp"
#include "include/enemies/shared/EnemyFactory.hpp"
#include "include/Player.hpp"
#include "include/item/Weapon.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <memory>

class FutureMiniBoss final : public LevelState
{
public:
    FutureMiniBoss(sf::RenderWindow* window, Game* game);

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

    struct OrbitalStrike
    {
        sf::Vector2f position;
        float timer = 0.f;
        float warningDuration = 1.f;
        float blastDuration = 0.38f;
        float radius = 75.f;
        int damage = 22;
        bool detonated = false;
    };

    struct ExplosionEffect
    {
        sf::Vector2f position;
        float timer = 0.f;
        float duration = 0.42f;
        float maxRadius = 90.f;
    };

    Player player;
    EnemyFactory enemyFactory;
    Designar::DynArray<std::unique_ptr<Enemy>> enemies;
    Designar::DynArray<EnemyEntrance> enteringEnemies;
    Designar::DynArray<std::unique_ptr<Weapon>> worldWeapons;
    Designar::DynArray<Bullet> playerBullets;
    Designar::DynArray<OrbitalStrike> orbitalStrikes;
    Designar::DynArray<ExplosionEffect> explosions;

    sf::FloatRect worldBounds;
    int activeEncounterIndex = -1;
    bool levelCompleted = false;
    bool playerDefeated = false;

    Chavezneitor* bossEnemy = nullptr;
    bool bossFightStarted = false;
    float bossIntroTimer = 0.f;
    bool bossDefeatCinematic = false;
    float bossDefeatTimer = 0.f;
    float bossDefeatExplosionTick = 0.f;
    sf::Vector2f bossLastPosition{0.f, 0.f};

    int previousPlayerHp = 0;
    float damageFlashTimer = 0.f;
    sf::Color damageFlashColor{220, 30, 30};
    float screenFlashTimer = 0.f;
    sf::Color screenFlashColor{255, 240, 200};

    void configureNormalDrops();
    void configureBossWaveDrops();
    void updateWorldWeapons(float deltaTime);
    void updatePlayerWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);
    void updateOrbitalStrikes(float deltaTime);
    void updateExplosions(float deltaTime);
    void spawnBossReinforcements(
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    void spawnOrbitalStrikes(
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    void clampToWalkableArea(
        Entity& entity,
        const std::optional<LevelArenaBounds>& activeArenaBounds);

    void drawOrbitalStrikes();
    void drawExplosions();
    void drawAmmoCounter(int ammo);
    void drawBossHud(const sf::Vector2u& windowSize);
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};