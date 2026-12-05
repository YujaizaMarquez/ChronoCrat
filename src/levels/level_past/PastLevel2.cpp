#include "levels/level_past/PastLevel2.hpp"
#include "Caveman.hpp"
#include "GameConfig.hpp"
#include "item/BoneItem.hpp"
#include "item/BoneItem.hpp"
#include "item/Medkit.hpp"
#include <algorithm>
#include <cmath>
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
    initializeCollisionAreas();

    const float scale = getWorldScale(window);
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
    worldItems.append(std::move(bone));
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

void PastLevel2::handleLevelEvent(sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr || playerDefeated)
    {
        return;
    }

    if (keyPressed->code == sf::Keyboard::Key::F)
    {
        player.useMedkit();
        return;
    }

    if (keyPressed->code != sf::Keyboard::Key::E ||
        !player.getInventory().hasSpace())
    {
        return;
    }

    for (std::size_t index = 0; index < worldItems.size(); ++index)
    {
        worldItems[index]->tryPickup(
            player.getPosition(),
            GameConfig::PastLevel2::BonePickupRadius);
    }
}

void PastLevel2::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const sf::Vector2f previousPosition = player.getPosition();
    player.update(deltaTime, !playerDefeated);
    resolveMovement(player, previousPosition, activeArenaBounds);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
        return;
    }

    updateWorldItems(deltaTime);

    for (std::size_t index = 0; index < enemies.size();)
    {
        Enemy& enemy = *enemies[index];
        const sf::Vector2f previousEnemyPosition = enemy.getPosition();
        bool entering = false;

        for (std::size_t entranceIndex = 0;
             entranceIndex < enteringEnemies.size();
             ++entranceIndex)
        {
            EnemyEntrance& entrance = enteringEnemies[entranceIndex];
            if (entrance.enemy != &enemy)
            {
                continue;
            }

            const sf::Vector2f difference = entrance.target - enemy.getPosition();
            const float distance =
                std::sqrt(difference.x * difference.x + difference.y * difference.y);
            if (distance <= GameConfig::PastLevel2::EnemyEntryArrivalDistance)
            {
                enemy.setPosition(entrance.target);
                enemy.move({0.f, 0.f}, deltaTime);
                enemy.update(deltaTime);
                enteringEnemies.remove_pos_closing_breach(entranceIndex);
            }
            else
            {
                enemy.setFacingRight(difference.x >= 0.f);
                enemy.move(difference / distance, deltaTime);
                resolveMovement(enemy, previousEnemyPosition, activeArenaBounds);
                enemy.update(deltaTime);
            }

            entering = true;
            break;
        }

        if (!entering)
        {
            player.attackTarget(enemy);
            enemy.updateAI(deltaTime, player);
            resolveMovement(enemy, previousEnemyPosition, activeArenaBounds);
        }

        if (enemy.isDead())
        {
            spawnEnemyDrop(enemy.getPosition());
            enemies.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }

    if (activeEncounterIndex >= 0 && enemies.is_empty())
    {
        completeEncounter(activeEncounterIndex);
        activeEncounterIndex = -1;
        if (areAllEncountersCompleted() && !levelCompleted)
        {
            levelCompleted = true;
            triggerVictory();
        }
    }
}

void PastLevel2::drawWorld()
{
    for (std::size_t index = 0; index < worldItems.size(); ++index)
    {
        worldItems[index]->draw(*window);
    }

    player.draw(*window);
    if (auto* bone = dynamic_cast<BoneItem*>(
            player.getInventory().get(player.getSelectedInventorySlot())))
    {
        const sf::Vector2f playerPosition = player.getPosition();
        const float facing = player.isFacingRight() ? 1.f : -1.f;
        const sf::Vector2f bonePosition(
            playerPosition.x + facing * GameConfig::PastLevel2::BoneHeldOffsetX,
            playerPosition.y + GameConfig::PastLevel2::BoneHeldOffsetY);
        bone->setPosition(bonePosition);
        bone->getAnimation().setFacingRight(player.isFacingRight());
        bone->drawHeld(*window);
    }

    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        enemies[index]->draw(*window);
    }
}

void PastLevel2::updateWorldItems(float deltaTime)
{
    for (std::size_t index = 0; index < worldItems.size();)
    {
        std::unique_ptr<Item>& item = worldItems[index];
        item->update(deltaTime, player.getPosition());
        if (item->isCollected())
        {
            if (!player.addItem(std::move(item)))
            {
                throw std::logic_error(
                    "No se pudo transferir el hueso al inventario");
            }
            worldItems.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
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

    sf::RectangleShape background(size);
    background.setPosition(position);
    background.setFillColor(GameConfig::PastLevel2::HealthBarBackground);
    window->draw(background);

    const float healthFraction = player.getMaxHp() > 0
        ? std::clamp(
              static_cast<float>(player.getHp()) /
                  static_cast<float>(player.getMaxHp()),
              0.f,
              1.f)
        : 0.f;
    sf::RectangleShape health({size.x * healthFraction, size.y});
    health.setPosition(position);
    health.setFillColor(GameConfig::PastLevel2::PlayerHealthBarColor);
    window->draw(health);

    if (!enemies.is_empty())
    {
        sf::RectangleShape enemyBackground(size);
        enemyBackground.setPosition({
            static_cast<float>(window->getSize().x) - size.x -
                GameConfig::PastLevel2::HealthBarMargin,
            position.y
        });
        enemyBackground.setFillColor(GameConfig::PastLevel2::HealthBarBackground);
        window->draw(enemyBackground);

        const float enemyHealthFraction = enemies[0]->getMaxHp() > 0
            ? std::clamp(
                  static_cast<float>(enemies[0]->getHp()) /
                      static_cast<float>(enemies[0]->getMaxHp()),
                  0.f,
                  1.f)
            : 0.f;
        sf::RectangleShape enemyHealth({
            size.x * enemyHealthFraction,
            size.y
        });
        enemyHealth.setPosition(enemyBackground.getPosition());
        enemyHealth.setFillColor(sf::Color(220, 65, 65));
        window->draw(enemyHealth);
    }
}

void PastLevel2::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (activeEncounterIndex >= 0 || !enemies.is_empty())
    {
        throw std::logic_error(
            "No se puede iniciar otro encuentro mientras haya cavernicolas activos");
    }

    activeEncounterIndex = encounterIndex;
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
            enemyFactory.createEnemies(enemyType, groupEnd - spawnIndex);
        for (std::size_t index = 0; index < createdEnemies.size(); ++index)
        {
            std::unique_ptr<Enemy>& enemy = createdEnemies[index];
            const sf::Vector2f target =
                encounter.enemies[spawnIndex + index].position;
            const float scale = getWorldScale(window);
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
            enemy->setVisualScale(GameConfig::PastLevel2::EnemyVisualScale);

            if (Caveman* caveman = dynamic_cast<Caveman*>(enemy.get()))
            {
                caveman->setCollisionGeometry(movementCollisionAreas, worldBounds);
            }

            enteringEnemies.append({enemy.get(), target});
            enemies.append(std::move(enemy));
        }

        spawnIndex = groupEnd;
    }
}

void PastLevel2::initializeCollisionAreas()
{
    const float scale = getWorldScale(window);
    movementCollisionAreas.clear();
    movementCollisionAreas.reserve(
        GameConfig::PastLevel2::CollisionObstacles.size());

    for (const GameConfig::CollisionObstacle& obstacle :
         GameConfig::PastLevel2::CollisionObstacles)
    {
        if (!obstacle.blocksMovement)
        {
            continue;
        }

        const GameConfig::Rect& bounds = obstacle.bounds;
        movementCollisionAreas.append(sf::FloatRect(
            {bounds.x * scale, bounds.y * scale},
            {bounds.width * scale, bounds.height * scale}));
    }
}

bool PastLevel2::collidesAt(const sf::Vector2f& position) const
{
    constexpr float bodyHalfWidth = GameConfig::PastLevel2::BodyHalfWidth;
    constexpr float bodyHeight = GameConfig::PastLevel2::BodyHeight;
    const float scale = getWorldScale(window);
    const float minimumY = GameConfig::PastLevel2::WalkableMinimumMapY * scale;
    const float maximumY = GameConfig::PastLevel2::WalkableMaximumMapY * scale;
    const float minimumX = worldBounds.position.x + bodyHalfWidth;
    const float maximumX =
        worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;

    if (position.x < minimumX ||
        position.x > maximumX ||
        position.y < minimumY ||
        position.y > maximumY)
    {
        return true;
    }

    const sf::FloatRect body(
        {position.x - bodyHalfWidth, position.y - bodyHeight},
        {bodyHalfWidth * 2.f, bodyHeight});
    for (const sf::FloatRect& area : movementCollisionAreas)
    {
        if (area.findIntersection(body))
        {
            return true;
        }
    }

    return false;
}

void PastLevel2::resolveMovement(
    Entity& entity,
    const sf::Vector2f& previousPosition,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    constexpr float bodyHalfWidth = GameConfig::PastLevel2::BodyHalfWidth;
    const float scale = getWorldScale(window);
    const sf::Vector2f target = entity.getPosition();
    sf::Vector2f resolved = previousPosition;

    float minimumX = worldBounds.position.x + bodyHalfWidth;
    float maximumX =
        worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;
    if (activeArenaBounds.has_value())
    {
        minimumX = std::max(minimumX, activeArenaBounds->minimumX);
        maximumX = std::min(maximumX, activeArenaBounds->maximumX);
    }

    sf::Vector2f candidate(
        std::clamp(
            target.x,
            minimumX,
            maximumX),
        resolved.y);
    if (!collidesAt(candidate))
    {
        resolved.x = candidate.x;
    }

    candidate = {
        resolved.x,
        std::clamp(
            target.y,
            GameConfig::PastLevel2::WalkableMinimumMapY * scale,
            GameConfig::PastLevel2::WalkableMaximumMapY * scale)
    };
    if (!collidesAt(candidate))
    {
        resolved.y = candidate.y;
    }

    entity.setPosition(resolved);
}
