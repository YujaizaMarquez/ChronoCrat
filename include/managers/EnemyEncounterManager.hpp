#pragma once

#include "include/enemies/shared/EnemyFactory.hpp"
#include "include/levels/LevelState.hpp"
#include "include/managers/WorldCollisionSystem.hpp"
#include <array.hpp>
#include <functional>
#include <memory>
#include <optional>

class Player;

class EnemyEncounterManager
{
public:
    struct EntryBehavior
    {
        float arrivalDistance = 8.f;
        bool faceTarget = false;
        bool updateAtTarget = false;
        bool processDeadEnemyBeforeEntry = true;
    };

    using BeforeUpdate = std::function<void(Enemy&, Player&)>;
    using OnEnemyRemoved = std::function<void(Enemy&)>;
    using AfterUpdate = std::function<void(Enemy&, Player&)>;
    using ShouldUpdate = std::function<bool(const Enemy&)>;

    Designar::DynArray<std::unique_ptr<Enemy>> createEnemies(
        const std::string& type,
        std::size_t count);
    void setRobotShotCallback(std::function<void()> callback);
    void setProjectileHitCallback(std::function<void()> callback);

    void beginEncounter(int encounterIndex);
    void addEncounterEnemy(
        std::unique_ptr<Enemy> enemy,
        const sf::Vector2f& entryTarget,
        bool isBoss = false);
    void addLooseEnemy(std::unique_ptr<Enemy> enemy);

    void updateEncounterEnemies(
        float deltaTime,
        Player& player,
        const WorldCollisionSystem& collisionSystem,
        const std::optional<LevelArenaBounds>& activeArenaBounds,
        const EntryBehavior& entryBehavior,
        const BeforeUpdate& beforeUpdate = {},
        const OnEnemyRemoved& onEnemyRemoved = {},
        const AfterUpdate& afterUpdate = {});
    void updateLooseEnemies(
        float deltaTime,
        Player& player,
        const WorldCollisionSystem& collisionSystem,
        const BeforeUpdate& beforeUpdate = {},
        const OnEnemyRemoved& onEnemyRemoved = {},
        const AfterUpdate& afterUpdate = {},
        const ShouldUpdate& shouldUpdate = {});
    void clearEncounterEnemies();
    void clearLooseEnemies();

    std::optional<int> completeEncounterIfEmpty();
    int getActiveEncounterIndex() const;
    bool hasEncounterEnemies() const;
    bool hasLooseEnemies() const;
    Enemy* getBossEnemy() const;

    const Designar::DynArray<std::unique_ptr<Enemy>>&
    getEncounterEnemies() const;
    const Designar::DynArray<std::unique_ptr<Enemy>>&
    getLooseEnemies() const;

private:
    struct EnemyEntrance
    {
        Enemy* enemy;
        sf::Vector2f target;
    };

    EnemyFactory enemyFactory;
    Designar::DynArray<std::unique_ptr<Enemy>> encounterEnemies;
    Designar::DynArray<std::unique_ptr<Enemy>> looseEnemies;
    Designar::DynArray<EnemyEntrance> enteringEnemies;
    int activeEncounterIndex = -1;
    Enemy* bossEnemy = nullptr;
    std::function<void()> robotShotCallback;
    std::function<void()> projectileHitCallback;

    void configureEnemySound(Enemy& enemy) const;
};
