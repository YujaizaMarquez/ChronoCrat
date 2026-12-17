#pragma once

#include "include/enemies/shared/Enemy.hpp"
#include "include/enemies/shared/FinalBoss.hpp"
#include "include/Player.hpp"
#include "include/levels/FinalBossEncounterDirector.hpp"
#include "include/levels/FinalBossEncounterFlow.hpp"
#include "include/levels/FinalBossEffects.hpp"
#include "include/levels/LevelState.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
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
    Player player;
    FinalBossEncounterDirector encounterDirector;
    FinalBossEncounterFlow encounterFlow;
    FinalBossEffects effects;
    PlayerWeaponSystem playerWeaponSystem;
    EnemyEncounterManager enemyEncounterManager;

    sf::FloatRect worldBounds;
    WorldCollisionSystem collisionSystem;
    bool levelCompleted = false;
    bool playerDefeated = false;

    std::unique_ptr<FinalBoss> bossStorage;
    FinalBoss* bossEnemy = nullptr;

    void spawnTemporalPortals(
        const std::optional<LevelArenaBounds>& activeArenaBounds);
};