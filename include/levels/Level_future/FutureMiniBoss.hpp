#pragma once

#include "include/Player.hpp"
#include "include/levels/Level_future/ChavezneitorReinforcement.hpp"
#include "include/levels/Level_future/FutureMiniBossEncounterDirector.hpp"
#include "include/levels/Level_future/FutureMiniBossEffects.hpp"
#include "include/levels/Level_future/FutureMiniBossOrbitalStrikeSystem.hpp"
#include "include/levels/LevelState.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"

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
    Player player;
    EnemyEncounterManager enemyEncounterManager;
    FutureMiniBossEncounterDirector encounterDirector;
    ChavezneitorReinforcement chavezneitorReinforcement;
    FutureMiniBossOrbitalStrikeSystem orbitalStrikeSystem;
    FutureMiniBossEffects effects;
    PlayerWeaponSystem playerWeaponSystem;

    sf::FloatRect worldBounds;
    WorldCollisionSystem collisionSystem;
    bool levelCompleted = false;
    bool playerDefeated = false;

    void configureNormalDrops();
    void configureBossWaveDrops();
    void updatePlayerProjectiles(float deltaTime);
};