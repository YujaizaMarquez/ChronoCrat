#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/shared/Enemy.hpp"
#include "include/enemies/shared/EnemyFactory.hpp"
#include "include/enemies/shared/FinalBoss.hpp"
#include "include/Player.hpp"
#include "include/item/Weapon.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <memory>

class FinalBossLevel final : public LevelState
{
public:
    FinalBossLevel(sf::RenderWindow* window, Game* game);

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
    struct TemporalPortal
    {
        sf::Vector2f position;
        float timer = 0.f;
        float duration = GameConfig::FinalBoss::PortalVisualDuration;
        sf::Color color;
    };

    struct ShieldDrainPulse
    {
        sf::Vector2f start;
        sf::Vector2f end;
        float timer = 0.f;
        float duration = 0.35f;
    };

    struct ExplosionEffect
    {
        sf::Vector2f position;
        float timer = 0.f;
        float duration = 0.45f;
        float maxRadius = 105.f;
    };

    Player player;
    EnemyFactory enemyFactory;
    Designar::DynArray<std::unique_ptr<Enemy>> enemies;
    Designar::DynArray<std::unique_ptr<Weapon>> worldWeapons;
    Designar::DynArray<Bullet> playerBullets;
    Designar::DynArray<TemporalPortal> portals;
    Designar::DynArray<ShieldDrainPulse> shieldPulses;
    Designar::DynArray<ExplosionEffect> explosions;

    sf::FloatRect worldBounds;
    int activeEncounterIndex = -1;
    bool levelCompleted = false;
    bool playerDefeated = false;

    FinalBoss* bossEnemy = nullptr;
    float bossIntroTimer = 0.f;
    bool bossDefeatCinematic = false;
    float bossDefeatTimer = 0.f;
    float bossDefeatExplosionTick = 0.f;
    sf::Vector2f bossLastPosition{0.f, 0.f};

    int previousPlayerHp = 0;
    float damageFlashTimer = 0.f;
    float screenFlashTimer = 0.f;
    sf::Color screenFlashColor{120, 235, 255};

    void updateWorldWeapons(float deltaTime);
    void updatePlayerWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);
    void updatePortals(float deltaTime);
    void updateShieldPulses(float deltaTime);
    void updateExplosions(float deltaTime);
    void spawnTemporalPortals(
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    void clampToWalkableArea(
        Entity& entity,
        const std::optional<LevelArenaBounds>& activeArenaBounds);

    void drawPortals();
    void drawShieldPulses();
    void drawExplosions();
    void drawAmmoCounter(int ammo);
    void drawBossHud(const sf::Vector2u& windowSize);
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};