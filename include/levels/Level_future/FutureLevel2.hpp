#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/Player.hpp"
#include "include/levels/LevelState.hpp"
#include "include/levels/Level_future/FutureLevel2EncounterDirector.hpp"
#include "include/levels/Level_future/ExplosiveBarrel.hpp"
#include "include/levels/Level_future/GiantWorm.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include <array.hpp>
#include <optional>

class FutureLevel2 final : public LevelState
{
public:
    FutureLevel2(sf::RenderWindow* window, Game* game);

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
    Player player;
    FutureLevel2EncounterDirector encounterDirector;
    EnemyEncounterManager enemyEncounterManager;
    PlayerWeaponSystem playerWeaponSystem;
    WorldCollisionSystem collisionSystem;
    Designar::DynArray<ExplosiveBarrel> explosiveBarrels;
    Designar::DynArray<GiantWorm> giantWorms;

    sf::FloatRect worldBounds;
    float damageFlashTimer = 0.f;
    sf::Color damageFlashColor{220, 30, 30};
    int previousPlayerHp = 0;

    bool levelCompleted = false;
    bool playerDefeated = false;

    void updatePlayerProjectiles(float deltaTime);
    bool handleBarrelProjectileCollision(const Bullet& bullet, float deltaTime);
    void updateExplosiveBarrels(float deltaTime);
};