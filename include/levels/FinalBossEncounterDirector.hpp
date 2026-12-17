#pragma once

#include "include/enemies/shared/EnemyFactory.hpp"
#include "include/enemies/shared/FinalBoss.hpp"
#include "include/levels/LevelState.hpp"
#include <array.hpp>
#include <memory>

class FinalBossEncounterDirector
{
public:
    struct MinionSpawn
    {
        std::unique_ptr<Enemy> enemy;
        sf::Vector2f portalPosition;
        sf::Color portalColor;
    };

    static Designar::DynArray<LevelEncounter> createEncounters(
        const sf::RenderWindow* window);

    std::unique_ptr<FinalBoss> createBoss(
        const LevelEncounter& encounter,
        const sf::FloatRect& worldBounds,
        const sf::RenderWindow* window) const;

    Designar::DynArray<MinionSpawn> createTemporalMinions(
        int phase,
        const Designar::DynArray<std::unique_ptr<Enemy>>& activeEnemies,
        const Enemy* boss,
        const std::optional<LevelArenaBounds>& activeArenaBounds,
        const sf::FloatRect& worldBounds,
        const sf::RenderWindow* window) const;

private:
    EnemyFactory enemyFactory;
};
