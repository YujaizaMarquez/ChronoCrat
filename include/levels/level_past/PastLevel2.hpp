#pragma once

#include "include/enemies/shared/EnemyFactory.hpp"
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
    struct EnemyEntrance
    {
        Enemy* enemy;
        sf::Vector2f target;
    };

    Player player;
    EnemyFactory enemyFactory;
    Designar::DynArray<std::unique_ptr<Enemy>> enemies;
    Designar::DynArray<std::unique_ptr<Enemy>> looseEnemies;
    Designar::DynArray<EnemyEntrance> enteringEnemies;
    Designar::DynArray<std::unique_ptr<Item>> worldItems;
    sf::FloatRect worldBounds;
    Designar::DynArray<sf::FloatRect> movementCollisionAreas;
    float campfireAnimationTimer = 0.f;
    float campfireDamageTimer = 0.f;
    float mistTimer = 0.f;
    int activeEncounterIndex = -1;
    bool levelCompleted = false;
    bool playerDefeated = false;

    void initializeCollisionAreas();
    void updateWorldItems(float deltaTime);
    void updateLooseEnemies(float deltaTime);
    void drawCampfire();
    void drawWalkableMist();
    bool collidesAt(const sf::Vector2f& position) const;
    void resolveMovement(
        Entity& entity,
        const sf::Vector2f& previousPosition,
        const std::optional<LevelArenaBounds>& activeArenaBounds);
};
