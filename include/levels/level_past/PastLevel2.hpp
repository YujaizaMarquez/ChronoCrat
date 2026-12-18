#pragma once

#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include "include/Player.hpp"
#include "include/levels/level_past/PastLevel2EncounterDirector.hpp"
#include "include/levels/LevelState.hpp"
#include <optional>

class PastLevel2 final : public LevelState
{
public:
    PastLevel2(sf::RenderWindow* window, Game* game);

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
    EnemyEncounterManager enemyEncounterManager;
    PastLevel2EncounterDirector encounterDirector;
    PlayerWeaponSystem playerWeaponSystem;
    PlayerWeaponSystem::Config weaponSystemConfig;
    WorldCollisionSystem collisionSystem;
    float campfireAnimationTimer = 0.f;
    float campfireDamageTimer = 0.f;
    float mistTimer = 0.f;
    bool levelCompleted = false;
    bool playerDefeated = false;

    void drawCampfire();
    void drawWalkableMist();
};
