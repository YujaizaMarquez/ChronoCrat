#include "include/levels/FinalBossEncounterDirector.hpp"

#include "include/GameConfig.hpp"
#include "include/enemies/era1/Caveman.hpp"
#include "include/enemies/era1/Soldier.hpp"
#include "include/enemies/era2/Scientist.hpp"
#include "include/enemies/era3/Robot.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{
const Designar::DynArray<sf::FloatRect>& getNoCollisionAreas()
{
    static const Designar::DynArray<sf::FloatRect> emptyAreas;
    return emptyAreas;
}

float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::FinalBoss::MapImageHeight;
}
}

Designar::DynArray<LevelEncounter>
FinalBossEncounterDirector::createEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    LevelEncounter bossEncounter{
        LevelEncounter::Type::Boss,
        LevelEncounter::Trigger::AtPosition,
        0.f,
        Designar::DynArray<LevelEnemySpawn>()
    };
    bossEncounter.arenaBounds = LevelArenaBounds{
        GameConfig::FinalBoss::ArenaMinimumMapX * scale,
        GameConfig::FinalBoss::ArenaMaximumMapX * scale
    };
    bossEncounter.enemies.append({
        "final_boss",
        {
            GameConfig::FinalBoss::BossSpawnMapX * scale,
            GameConfig::FinalBoss::BossSpawnMapY * scale
        }
    });

    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(std::move(bossEncounter));
    return encounters;
}

std::unique_ptr<FinalBoss> FinalBossEncounterDirector::createBoss(
    const LevelEncounter& encounter,
    const sf::FloatRect& worldBounds,
    const sf::RenderWindow* window) const
{
    if (encounter.enemies.is_empty())
    {
        throw std::logic_error("El encuentro del jefe final requiere un punto de aparición");
    }

    auto createdBosses = enemyFactory.createEnemies("final_boss", 1);
    std::unique_ptr<Enemy>& enemy = createdBosses[0];
    FinalBoss* boss = dynamic_cast<FinalBoss*>(enemy.get());
    if (boss == nullptr)
    {
        throw std::logic_error("La fábrica no creó un enemigo FinalBoss");
    }

    const float scale = getWorldScale(window);
    const float minimumY = GameConfig::FinalBoss::WalkableMinimumMapY * scale;
    const float maximumY = GameConfig::FinalBoss::WalkableMaximumMapY * scale;
    const float minimumX = encounter.arenaBounds.has_value()
        ? encounter.arenaBounds->minimumX
        : worldBounds.position.x;
    const float maximumX = encounter.arenaBounds.has_value()
        ? encounter.arenaBounds->maximumX
        : worldBounds.position.x + worldBounds.size.x;

    boss->setPosition(encounter.enemies[0].position);
    boss->setVisualScale(GameConfig::FinalBoss::BossVisualScale);
    boss->setArenaBounds(sf::FloatRect(
        {minimumX, minimumY},
        {maximumX - minimumX, maximumY - minimumY}));

    enemy.release();
    return std::unique_ptr<FinalBoss>(boss);
}

Designar::DynArray<FinalBossEncounterDirector::MinionSpawn>
FinalBossEncounterDirector::createTemporalMinions(
    int phase,
    const Designar::DynArray<std::unique_ptr<Enemy>>& activeEnemies,
    const Enemy* boss,
    const std::optional<LevelArenaBounds>& activeArenaBounds,
    const sf::FloatRect& worldBounds,
    const sf::RenderWindow* window) const
{
    Designar::DynArray<MinionSpawn> spawns;
    std::size_t activeMinionCount = 0;
    for (std::size_t index = 0; index < activeEnemies.size(); ++index)
    {
        if (activeEnemies[index].get() != boss)
        {
            ++activeMinionCount;
        }
    }

    if (activeMinionCount >= GameConfig::FinalBoss::MaxActiveMinions)
    {
        return spawns;
    }

    const std::size_t availableSlots =
        GameConfig::FinalBoss::MaxActiveMinions - activeMinionCount;
    std::vector<std::string> enemyTypes;
    sf::Color portalColor;
    if (phase == 1)
    {
        enemyTypes = {"caveman_melee", "caveman_spear", "soldier"};
        portalColor = sf::Color(245, 175, 55);
    }
    else if (phase == 2)
    {
        enemyTypes = {"cientifico1", "serpiente_murcielago"};
        portalColor = sf::Color(70, 230, 125);
    }
    else
    {
        enemyTypes = {"future_soldier", "robot", "machetero"};
        portalColor = sf::Color(195, 85, 255);
    }

    const std::size_t spawnCount = std::min<std::size_t>(
        availableSlots,
        phase >= 3 ? 3 : 2);
    const float scale = getWorldScale(window);
    const float minimumX = activeArenaBounds.has_value()
        ? activeArenaBounds->minimumX + 95.f
        : worldBounds.position.x + 120.f;
    const float maximumX = activeArenaBounds.has_value()
        ? activeArenaBounds->maximumX - 95.f
        : worldBounds.position.x + worldBounds.size.x - 120.f;
    const float minimumY = GameConfig::FinalBoss::EnemyMinimumSpawnMapY * scale;
    const float maximumY = GameConfig::FinalBoss::EnemyMaximumSpawnMapY * scale;

    for (std::size_t index = 0; index < spawnCount; ++index)
    {
        const bool leftSide = (index % 2) == 0;
        const sf::Vector2f portalPosition{
            leftSide ? minimumX : maximumX,
            minimumY + (maximumY - minimumY) *
                (leftSide ? 0.30f : 0.76f)
        };
        auto created = enemyFactory.createEnemies(
            enemyTypes[index % enemyTypes.size()],
            1);
        std::unique_ptr<Enemy>& minion = created[0];
        minion->setPosition(portalPosition);
        minion->setVisualScale(GameConfig::FinalBoss::EnemyVisualScale);

        if (Soldier* soldier = dynamic_cast<Soldier*>(minion.get()))
        {
            soldier->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
            soldier->setSquadSlot(index, spawnCount);
        }
        else if (Robot* robot = dynamic_cast<Robot*>(minion.get()))
        {
            robot->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
        }
        else if (Caveman* caveman = dynamic_cast<Caveman*>(minion.get()))
        {
            caveman->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
        }
        else if (Scientist* scientist = dynamic_cast<Scientist*>(minion.get()))
        {
            scientist->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
            scientist->setSquadSlot(index, spawnCount, scale);
        }

        spawns.append(MinionSpawn{
            std::move(minion),
            portalPosition,
            portalColor
        });
    }

    return spawns;
}
