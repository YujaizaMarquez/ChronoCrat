#pragma once

#include "include/enemies/shared/Bullet.hpp"
#include "include/enemies/era1/Dragon.hpp"
#include "include/enemies/era1/Knight.hpp"
#include "include/Player.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class PastLevel3 final : public LevelState
{
public:
    PastLevel3(sf::RenderWindow* window, Game* game);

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
    void spawnEncounter(
        int encounterIndex,
        const LevelEncounter& encounter) override;

private:
    PastLevel3(
        sf::RenderWindow* window,
        Game* game,
        DragonEncounterData dragonData,
        KnightData knightData);

    Player player;
    std::unique_ptr<Dragon> dragon;
    std::vector<std::unique_ptr<Knight>> knights;
    Designar::DynArray<Bullet> playerBullets;
    sf::FloatRect worldBounds;
    Designar::DynArray<sf::FloatRect> movementCollisionAreas;
    Designar::DynArray<sf::FloatRect> projectileCollisionAreas;
    float worldScale = 1.f;
    DragonEncounterData dragonData;
    KnightData knightData;
    float fogTimer = 0.f;
    int activeEncounterIndex = -1;
    std::size_t nextKnightSpawnIndex = 0;
    bool playerDefeated = false;
    bool levelCompleted = false;
    bool gemAvailable = false;
    bool gemCollected = false;
    float knightReinforcementTimer = 0.f;

    void initializeCollisionAreas();
    void resolveMovement(
        Entity& entity,
        const sf::Vector2f& previousPosition,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    bool collidesAt(const sf::Vector2f& position) const;
    void updateKnights(
        float deltaTime,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
    void updateKnightSpawns(float deltaTime);
    void spawnKnight();
    void updatePlayerAttacks();
    void updatePlayerWeapon(float deltaTime);
    void updatePlayerBullets(float deltaTime);
    void handleDragonDefeat();
    void drawFog();
};
