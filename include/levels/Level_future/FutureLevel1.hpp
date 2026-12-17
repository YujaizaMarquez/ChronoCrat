#pragma once

#include "include/Player.hpp"
#include "include/levels/LevelState.hpp"
#include "include/levels/Level_future/FutureLevel1EncounterDirector.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include <array.hpp>
#include <optional>

class FutureLevel1 final : public LevelState
{
public:
    FutureLevel1(sf::RenderWindow* window, Game* game);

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
    struct SteamParticle
    {
        sf::Vector2f origin;
        sf::Vector2f offset;
        float velocityX;
        float velocityY;
        float baseRadius;
        float life;
        float maxLife;
        float phase;
    };

    Player player;
    FutureLevel1EncounterDirector encounterDirector;
    EnemyEncounterManager enemyEncounterManager;
    PlayerWeaponSystem playerWeaponSystem;
    WorldCollisionSystem collisionSystem;
    Designar::DynArray<sf::Vector2f> radioactiveVents;
    Designar::DynArray<SteamParticle> steamParticles;

    sf::FloatRect worldBounds;
    float steamAnimTime = 0.f;
    float steamDamageTimer = 0.f;
    float damageFlashTimer = 0.f;
    sf::Color damageFlashColor{220, 30, 30};
    int previousPlayerHp = 0;

    bool levelCompleted = false;
    bool playerDefeated = false;

    void updatePlayerProjectiles(float deltaTime);
    void updateRadioactiveVents(float deltaTime);
    void drawRadioactiveVents();
};