#pragma once

#include "include/Player.hpp"
#include "include/levels/LevelState.hpp"
#include "include/enemies/era2/MaduroBoss.hpp"
#include "include/enemies/era2/Tank.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2BombSystem.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2EncounterDirector.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2Hud.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2ProjectileSystem.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2TankDirector.hpp"
#include "include/levels/Level_present/level2_present/PresentLevel2TearGasSystem.hpp"
#include "include/levels/Level_present/level2_present/Sniper.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"

#include <optional>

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
    Player player;
    PresentLevel2EncounterDirector encounterDirector;
    EnemyEncounterManager enemyEncounterManager;
    PresentLevel2TankDirector tankDirector;
    PresentLevel2TearGasSystem tearGasSystem;

    PresentLevel2BombSystem bombSystem;
    PlayerWeaponSystem playerWeaponSystem;
    PlayerWeaponSystem::Config weaponSystemConfig;
    PresentLevel2ProjectileSystem projectileSystem;

    WorldCollisionSystem collisionSystem;

    bool playerDefeated = false;
    bool levelCompleted = false;
    bool bossEscaped = false;

    float getWorldScale() const;
    MaduroBoss* getMaduroBoss();
    sf::FloatRect getPlayerHurtbox() const;
    sf::Vector2f getPlayerCenter() const;

    void configureWorld(float worldScale);
    void configurePlayer(float worldScale);
    void configureEnemies(float worldScale);
    void configureInitialWorldState(float worldScale);
    void configureDropsAndStarterGear(float scale);

    void updatePlayerBullets(float dt);

};