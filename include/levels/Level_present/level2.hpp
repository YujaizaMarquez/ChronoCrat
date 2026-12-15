#pragma once

#include "include/Player.hpp"
#include "include/levels/Level_present/mask/PresentLevel1MaskPickup.hpp"
#include "include/levels/Level_present/potions/FirePotionProjectileSystem.hpp"
#include "include/levels/Level_present/potions/PresentLevel1PotionSystem.hpp"
#include "include/levels/Level_present/VirusTubeHazard.hpp"
#include "include/levels/LevelState.hpp"
#include "include/levels/Level_present/PresentLevel1EncounterDirector.hpp"
#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/PlayerWeaponSystem.hpp"
#include "include/managers/WorldCollisionSystem.hpp"

#include <SFML/Graphics.hpp>
#include <optional>

class Game;

class Level2 : public LevelState
{
public:
    Level2(sf::RenderWindow* window, Game* game);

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


    PresentLevel1MaskPickup maskPickup;
    VirusTubeHazard virusTubeHazard;

    EnemyEncounterManager enemyEncounterManager;
    PresentLevel1EncounterDirector encounterDirector;
    PlayerWeaponSystem playerWeaponSystem;
    PlayerWeaponSystem::Config weaponSystemConfig;
    PresentLevel1PotionSystem potionSystem;
    FirePotionProjectileSystem firePotionProjectileSystem;

    WorldCollisionSystem collisionSystem;

    bool levelCompleted = false;
    bool playerDefeated = false;

    void updateProjectiles(float deltaTime);
};