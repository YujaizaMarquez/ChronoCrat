#include "include/levels/level_past/PastLevel2.hpp"
#include "include/enemies/era1/Caveman.hpp"
#include "include/enemies/era1/Dinosaur.hpp"
#include "include/GameConfig.hpp"
#include "include/item/BoneItem.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include "include/managers/CombatHudRenderer.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <utility>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::PastLevel2::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::PastLevel2::MapImageWidth * scale,
            GameConfig::PastLevel2::MapImageHeight * scale
        }
    };
}

LevelEncounter createCavemanArena(
    const GameConfig::PastLevel2::ArenaLayout& layout,
    float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::Wave,
        LevelEncounter::Trigger::AtPosition,
        layout.minimumMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    encounter.arenaBounds = LevelArenaBounds{
        layout.minimumMapX * scale,
        layout.maximumMapX * scale
    };

    const std::size_t totalCount = layout.meleeCount + layout.spearCount;
    const std::size_t columns = std::max<std::size_t>(
        1,
        static_cast<std::size_t>(
            std::ceil(std::sqrt(static_cast<float>(totalCount)))));
    const std::size_t rows = (totalCount + columns - 1) / columns;

    for (std::size_t index = 0; index < totalCount; ++index)
    {
        const std::size_t column = index % columns;
        const std::size_t row = index / columns;
        const float mapX = columns == 1
            ? (layout.spawnMinimumMapX + layout.spawnMaximumMapX) * 0.5f
            : layout.spawnMinimumMapX +
                  (layout.spawnMaximumMapX - layout.spawnMinimumMapX) *
                      static_cast<float>(column) /
                      static_cast<float>(columns - 1);
        const float mapY = rows == 1
            ? (GameConfig::PastLevel2::EnemyMinimumSpawnMapY +
               GameConfig::PastLevel2::EnemyMaximumSpawnMapY) * 0.5f
            : GameConfig::PastLevel2::EnemyMinimumSpawnMapY +
                  (GameConfig::PastLevel2::EnemyMaximumSpawnMapY -
                   GameConfig::PastLevel2::EnemyMinimumSpawnMapY) *
                      static_cast<float>(row) /
                      static_cast<float>(rows - 1);

        encounter.enemies.append({
            index < layout.meleeCount ? "caveman_melee" : "caveman_spear",
            {mapX * scale, mapY * scale}
        });
    }

    return encounter;
}

LevelEncounter createShelterEncounter(
    float triggerMapX,
    const std::array<GameConfig::MapPoint, 2>& spawnPositions,
    float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::LooseEnemies,
        LevelEncounter::Trigger::AtPosition,
        triggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };

    for (std::size_t index = 0; index < spawnPositions.size(); ++index)
    {
        const GameConfig::MapPoint& position = spawnPositions[index];
        encounter.enemies.append({
            index == 0 ? "caveman_melee" : "caveman_spear",
            {position.x * scale, position.y * scale}
        });
    }

    return encounter;
}

LevelEncounter createDinosaurEggEncounter(float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::Wave,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::PastLevel2::DinosaurEncounterTriggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    encounter.arenaBounds = LevelArenaBounds{
        GameConfig::PastLevel2::DinosaurArenaMinimumMapX * scale,
        GameConfig::PastLevel2::DinosaurArenaMaximumMapX * scale
    };

    for (const GameConfig::MapPoint& position :
         GameConfig::PastLevel2::DinosaurPositions)
    {
        encounter.enemies.append({
            "dinosaur",
            {position.x * scale, position.y * scale}
        });
    }

    return encounter;
}

Designar::DynArray<LevelEncounter> createPastLevel2Encounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(
        createCavemanArena(GameConfig::PastLevel2::FirstArena, scale));
    encounters.append(
        createCavemanArena(GameConfig::PastLevel2::SecondArena, scale));
    encounters.append(
        createCavemanArena(GameConfig::PastLevel2::ThirdArena, scale));
    encounters.append(createShelterEncounter(
        GameConfig::PastLevel2::WestCaveSpawnTriggerMapX,
        GameConfig::PastLevel2::WestCaveEnemyPositions,
        scale));
    encounters.append(createShelterEncounter(
        GameConfig::PastLevel2::TentCampSpawnTriggerMapX,
        GameConfig::PastLevel2::TentCampEnemyPositions,
        scale));
    encounters.append(createShelterEncounter(
        GameConfig::PastLevel2::EastCaveSpawnTriggerMapX,
        GameConfig::PastLevel2::EastCaveEnemyPositions,
        scale));
    encounters.append(createDinosaurEggEncounter(scale));
    return encounters;
}
}

PastLevel2::PastLevel2(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::PastLevel2::BackgroundPath,
          createPastLevel2Encounters(window),
          getWorldBounds(window))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(
        bounds.minimum,
        bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    weaponSystemConfig = {
        GameConfig::PastLevel2::PlayerBulletSpawnOffsetX * scale,
        GameConfig::PastLevel2::PlayerBulletSpawnOffsetY * scale,
        GameConfig::PastLevel2::PlayerBulletSpeed * scale,
        GameConfig::PastLevel2::PlayerBulletColor,
        GameConfig::Bullet::Radius * scale,
        GameConfig::PastLevel2::EquippedWeaponFacingOffset * scale,
        GameConfig::PastLevel2::EquippedWeaponHeightOffset * scale
    };
    collisionSystem.configure(
        worldBounds,
        GameConfig::PastLevel2::BodyHalfWidth,
        GameConfig::PastLevel2::BodyHeight,
        GameConfig::PastLevel2::WalkableMinimumMapY * scale,
        GameConfig::PastLevel2::WalkableMaximumMapY * scale);
    collisionSystem.initializeFromObstacles(
        GameConfig::PastLevel2::CollisionObstacles.data(),
        GameConfig::PastLevel2::CollisionObstacles.size(),
        scale);

    player.setPosition({
        GameConfig::PastLevel2::PlayerStartMapX * scale,
        GameConfig::PastLevel2::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::PastLevel2::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::Player::AttackDamage,
        GameConfig::Player::AttackRange,
        GameConfig::Player::AttackCooldown);

    auto bone = std::make_unique<BoneItem>();
    bone->setPosition({
        player.getPosition().x + GameConfig::PastLevel2::BoneSpawnOffsetX,
        player.getPosition().y
    });
    addWorldItem(std::move(bone));
    setItemPickupRadius(GameConfig::PastLevel2::BonePickupRadius);
    addEnemyDropRule(35, []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(15, []() { return std::make_unique<BoneItem>(); });
}

Player& PastLevel2::getPlayer()
{
    return player;
}

sf::Vector2f PastLevel2::getPlayerPosition() const
{
    return player.getPosition();
}

void PastLevel2::handleLevelEvent(sf::Event&)
{
}

void PastLevel2::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const sf::Vector2f previousPosition = player.getPosition();
    player.update(deltaTime, !playerDefeated);
    collisionSystem.resolveMovement(
        player,
        previousPosition,
        activeArenaBounds);

    const float dt = std::max(0.f, deltaTime);
    campfireAnimationTimer += dt;
    campfireDamageTimer = std::max(0.f, campfireDamageTimer - dt);
    mistTimer += dt;
    const float scale = getWorldScale(window);
    const sf::Vector2f campfirePosition(
        GameConfig::PastLevel2::CampfireMapX * scale,
        GameConfig::PastLevel2::CampfireMapY * scale);
    const sf::Vector2f fireDistance =
        player.getPosition() - campfirePosition;
    const float fireRadius =
        GameConfig::PastLevel2::CampfireDamageRadius * scale;
    if (!playerDefeated &&
        fireDistance.x * fireDistance.x + fireDistance.y * fireDistance.y <=
            fireRadius * fireRadius &&
        campfireDamageTimer <= 0.f)
    {
        player.takeHazardDamage(GameConfig::PastLevel2::CampfireDamage);
        campfireDamageTimer =
            GameConfig::PastLevel2::CampfireDamageInterval;
    }

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
        return;
    }

    playerWeaponSystem.updateWeapon(
        player,
        deltaTime,
        weaponSystemConfig,
        !playerDefeated);

    const EnemyEncounterManager::BeforeUpdate attackPlayer =
        [](Enemy& enemy, Player& activePlayer)
        {
            activePlayer.attackTarget(enemy);
        };
    const EnemyEncounterManager::OnEnemyRemoved dropItems =
        [this](Enemy& enemy)
        {
            spawnEnemyDrop(enemy.getPosition());
        };
    enemyEncounterManager.updateEncounterEnemies(
        deltaTime,
        player,
        collisionSystem,
        activeArenaBounds,
        {
            GameConfig::PastLevel2::EnemyEntryArrivalDistance,
            true,
            true,
            false
        },
        attackPlayer,
        dropItems);
    enemyEncounterManager.updateLooseEnemies(
        deltaTime,
        player,
        collisionSystem,
        attackPlayer,
        dropItems);

    Designar::DynArray<Entity*> projectileTargets;
    const auto& encounterEnemies = enemyEncounterManager.getEncounterEnemies();
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    projectileTargets.reserve(encounterEnemies.size() + looseEnemies.size());
    for (std::size_t index = 0; index < encounterEnemies.size(); ++index)
    {
        projectileTargets.append(encounterEnemies[index].get());
    }
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        projectileTargets.append(looseEnemies[index].get());
    }
    playerWeaponSystem.updateProjectiles(
        deltaTime,
        projectileTargets,
        collisionSystem.getProjectileAreas(),
        worldBounds);

    if (const std::optional<int> completedEncounter =
            enemyEncounterManager.completeEncounterIfEmpty())
    {
        completeEncounter(*completedEncounter);
        if (areAllEncountersCompleted() && !levelCompleted)
        {
            levelCompleted = true;
            triggerVictory();
        }
    }
}

void PastLevel2::drawWorld()
{
    drawCampfire();
    drawWalkableMist();

    player.draw(*window);
    playerWeaponSystem.drawEquippedWeapon(
        player,
        *window,
        weaponSystemConfig);
    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        enemies[index]->draw(*window);
    }
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        looseEnemies[index]->draw(*window);
    }
    playerWeaponSystem.drawProjectiles(*window);
}

void PastLevel2::drawCampfire()
{
    const float scale = getWorldScale(window);
    const sf::Vector2f position(
        GameConfig::PastLevel2::CampfireMapX * scale,
        (GameConfig::PastLevel2::CampfireMapY +
         GameConfig::PastLevel2::CampfireVisualOffsetMapY) * scale);
    const float flicker = std::sin(campfireAnimationTimer * 12.f);

    sf::CircleShape embers(18.f * scale);
    embers.setOrigin({18.f * scale, 18.f * scale});
    embers.setScale({1.8f, 0.45f});
    embers.setPosition({position.x, position.y + 5.f * scale});
    embers.setFillColor(sf::Color(53, 28, 12, 210));
    window->draw(embers);

    for (int flameIndex = 0; flameIndex < 3; ++flameIndex)
    {
        const float height =
            (22.f + static_cast<float>(flameIndex) * 4.f +
             flicker * 3.f) * scale;
        const float radius = height * 0.42f;
        sf::CircleShape flame(radius);
        flame.setOrigin({radius, radius});
        flame.setScale({0.62f, 1.45f});
        flame.setPosition({
            position.x + (static_cast<float>(flameIndex) - 1.f) *
                9.f * scale,
            position.y - height * 0.38f
        });
        flame.setFillColor(
            flameIndex == 1
                ? sf::Color(255, 190, 65, 245)
                : sf::Color(232, 78, 28, 230));
        window->draw(flame);
    }
}

void PastLevel2::drawWalkableMist()
{
    const float scale = getWorldScale(window);
    const sf::View& camera = getCameraView();
    const sf::Vector2f cameraCenter = camera.getCenter();
    const sf::Vector2f cameraSize = camera.getSize();
    const float left = std::max(
        worldBounds.position.x,
        cameraCenter.x - cameraSize.x * 0.5f);
    const float right = std::min(
        worldBounds.position.x + worldBounds.size.x,
        cameraCenter.x + cameraSize.x * 0.5f);
    const float top =
        (GameConfig::PastLevel2::WalkableMinimumMapY - 55.f) * scale;
    const float bottom =
        (GameConfig::PastLevel2::WalkableMinimumMapY + 55.f) * scale;

    sf::VertexArray mistBand(sf::PrimitiveType::TriangleStrip, 4);
    mistBand[0].position = {left, top};
    mistBand[0].color = sf::Color(145, 165, 165, 0);
    mistBand[1].position = {left, bottom};
    mistBand[1].color = sf::Color(145, 165, 165, 70);
    mistBand[2].position = {right, top};
    mistBand[2].color = sf::Color(145, 165, 165, 0);
    mistBand[3].position = {right, bottom};
    mistBand[3].color = sf::Color(145, 165, 165, 70);
    window->draw(mistBand);

    const float spacing = 210.f * scale;
    const float drift = std::fmod(mistTimer * 18.f, spacing);
    const float firstCloud =
        std::floor((left - drift) / spacing) * spacing + drift;
    for (float x = firstCloud; x < right + spacing; x += spacing)
    {
        const float phase = mistTimer * 0.6f + x * 0.003f;
        const float radius = 68.f * scale;
        sf::CircleShape cloud(radius);
        cloud.setOrigin({radius, radius});
        cloud.setScale({2.2f, 0.8f});
        cloud.setPosition({
            x,
            (GameConfig::PastLevel2::WalkableMinimumMapY + 5.f +
             std::sin(phase) * 12.f) * scale
        });
        cloud.setFillColor(sf::Color(163, 177, 175, 78));
        window->draw(cloud);
    }
}

void PastLevel2::drawHud()
{
    const sf::Vector2f position(
        GameConfig::PastLevel2::HealthBarMargin,
        GameConfig::PastLevel2::HealthBarMargin);
    const sf::Vector2f size(
        GameConfig::PastLevel2::HealthBarWidth,
        GameConfig::PastLevel2::HealthBarHeight);

    CombatHudRenderer::drawHealthBar(
        *window,
        position,
        size,
        player.getHp(),
        player.getMaxHp(),
        GameConfig::PastLevel2::HealthBarBackground,
        GameConfig::PastLevel2::PlayerHealthBarColor);

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }

    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    if (!enemies.is_empty())
    {
        CombatHudRenderer::drawHealthBar(
            *window,
            {
                static_cast<float>(window->getSize().x) - size.x -
                    GameConfig::PastLevel2::HealthBarMargin,
                position.y
            },
            size,
            enemies[0]->getHp(),
            enemies[0]->getMaxHp(),
            GameConfig::PastLevel2::HealthBarBackground,
            sf::Color(220, 65, 65));
    }
}

void PastLevel2::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    const bool isLooseEncounter =
        encounter.type == LevelEncounter::Type::LooseEnemies;
    if (!isLooseEncounter &&
        (enemyEncounterManager.getActiveEncounterIndex() >= 0 ||
         enemyEncounterManager.hasEncounterEnemies()))
    {
        throw std::logic_error(
            "No se puede iniciar otro encuentro mientras haya cavernicolas activos");
    }

    if (!isLooseEncounter)
    {
        enemyEncounterManager.beginEncounter(encounterIndex);
    }

    std::size_t spawnIndex = 0;
    while (spawnIndex < encounter.enemies.size())
    {
        const std::string& enemyType =
            encounter.enemies[spawnIndex].enemyType;
        std::size_t groupEnd = spawnIndex + 1;
        while (groupEnd < encounter.enemies.size() &&
               encounter.enemies[groupEnd].enemyType == enemyType)
        {
            ++groupEnd;
        }

        Designar::DynArray<std::unique_ptr<Enemy>> createdEnemies =
            enemyEncounterManager.createEnemies(
                enemyType,
                groupEnd - spawnIndex);
        for (std::size_t index = 0; index < createdEnemies.size(); ++index)
        {
            std::unique_ptr<Enemy>& enemy = createdEnemies[index];
            const sf::Vector2f target =
                encounter.enemies[spawnIndex + index].position;
            const float scale = getWorldScale(window);
            const bool isDinosaur =
                dynamic_cast<Dinosaur*>(enemy.get()) != nullptr;
            enemy->setVisualScale(
                isDinosaur
                    ? GameConfig::PastLevel2::DinosaurVisualScale
                    : GameConfig::PastLevel2::EnemyVisualScale);

            if (Caveman* caveman = dynamic_cast<Caveman*>(enemy.get()))
            {
                caveman->setCollisionGeometry(
                    collisionSystem.getMovementAreas(),
                    collisionSystem.getWorldBounds());
            }

            if (isLooseEncounter)
            {
                enemy->setPosition(target);
                enemyEncounterManager.addLooseEnemy(std::move(enemy));
                continue;
            }

            float entryX =
                target.x + GameConfig::PastLevel2::EnemyEntryOffsetMapX * scale;
            if (encounter.arenaBounds.has_value())
            {
                entryX = std::min(
                    entryX,
                    encounter.arenaBounds->maximumX -
                        GameConfig::PastLevel2::BodyHalfWidth);
            }
            enemy->setPosition({entryX, target.y});

            enemyEncounterManager.addEncounterEnemy(
                std::move(enemy),
                target);
        }

        spawnIndex = groupEnd;
    }

    if (isLooseEncounter)
    {
        completeEncounter(encounterIndex);
    }
}
