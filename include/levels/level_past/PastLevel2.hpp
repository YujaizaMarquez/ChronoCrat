#pragma once

#include "include/managers/EnemyEncounterManager.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include "include/Player.hpp"
#include "include/item/Item.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <memory>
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
    Designar::DynArray<std::unique_ptr<Item>> worldItems;
    sf::FloatRect worldBounds;
    WorldCollisionSystem collisionSystem;
    float campfireAnimationTimer = 0.f;
    float campfireDamageTimer = 0.f;
    float mistTimer = 0.f;
    bool levelCompleted = false;
    bool playerDefeated = false;

    void updateWorldItems(float deltaTime);
    void drawCampfire();
    void drawWalkableMist();
};
