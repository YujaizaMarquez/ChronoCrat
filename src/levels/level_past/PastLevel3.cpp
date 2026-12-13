#include "include/levels/level_past/PastLevel3.hpp"
#include "include/enemies/era1/Dragon.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/item/Weapon.hpp"
#include "include/json.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <utility>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::PastLevel3::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::PastLevel3::MapImageWidth * scale,
            GameConfig::PastLevel3::MapImageHeight * scale
        }
    };
}

Designar::DynArray<LevelEncounter> createEncounters(
    float scale,
    const DragonEncounterData& dragonData)
{
    Designar::DynArray<LevelEncounter> encounters;
    LevelEncounter bossEncounter{
        LevelEncounter::Type::Boss,
        LevelEncounter::Trigger::AtPosition,
        dragonData.triggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    encounters.append(std::move(bossEncounter));
    return encounters;
}

sf::FloatRect toFloatRect(const GameConfig::Rect& rectangle, float scale)
{
    return {
        {rectangle.x * scale, rectangle.y * scale},
        {rectangle.width * scale, rectangle.height * scale}
    };
}

}

PastLevel3::PastLevel3(sf::RenderWindow* window, Game* game)
    : PastLevel3(
          window,
          game,
          Dragon::loadData(GameConfig::PastLevel3::DragonDataPath),
          loadKnightData(GameConfig::PastLevel3::KnightDataPath))
{
}

PastLevel3::PastLevel3(
    sf::RenderWindow* window,
    Game* game,
    DragonEncounterData dragonDataValue,
    KnightData knightDataValue)
    : LevelState(
          window,
          game,
          GameConfig::PastLevel3::BackgroundPath,
          createEncounters(getWorldScale(window), dragonDataValue),
          getWorldBounds(window)),
      worldScale(getWorldScale(window)),
      dragonData(std::move(dragonDataValue)),
      knightData(std::move(knightDataValue))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    initializeCollisionAreas();

    player.setPosition({
        GameConfig::PastLevel3::PlayerStartMapX * worldScale,
        GameConfig::PastLevel3::PlayerStartMapY * worldScale
    });
    player.setVisualScale(GameConfig::PastLevel3::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::Player::AttackDamage,
        GameConfig::Player::AttackRange,
        GameConfig::Player::AttackCooldown);

    for (const GameConfig::MapPoint& point :
         GameConfig::PastLevel3::CoinPositions)
    {
        addWorldCoin({point.x * worldScale, point.y * worldScale});
    }
}

Player& PastLevel3::getPlayer()
{
    return player;
}

sf::Vector2f PastLevel3::getPlayerPosition() const
{
    return player.getPosition();
}

void PastLevel3::handleLevelEvent(sf::Event&)
{
}

void PastLevel3::spawnEncounter(
    int encounterIndex,
    const LevelEncounter&)
{
    activeEncounterIndex = encounterIndex;
    dragon = std::make_unique<Dragon>(
        dragonData,
        worldScale,
        worldBounds);
    knightReinforcementTimer = 6.0f;
}

void PastLevel3::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const float dt = std::max(0.f, deltaTime);
    fogTimer += dt;

    if (dragon != nullptr &&
        dragon->isDefeatCinematicActive())
    {
        player.update(dt, false);
        dragon->update(dt, player);
        if (dragon->consumeDefeatFinished())
        {
            handleDragonDefeat();
        }
        return;
    }

    const sf::Vector2f previousPlayerPosition = player.getPosition();
    player.update(dt, !playerDefeated);
    resolveMovement(player, previousPlayerPosition, activeArenaBounds);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
        return;
    }

    updateKnights(dt, activeArenaBounds);
    updatePlayerAttacks();
    updateKnightSpawns(dt);
    updatePlayerWeapon(dt);
    updatePlayerBullets(dt);
    if (dragon != nullptr)
    {
        dragon->update(dt, player);
        if (dragon->isDefeatCinematicActive())
        {
            playerBullets.clear();
            knights.clear();
        }
        if (dragon->consumeDefeatFinished())
        {
            handleDragonDefeat();
        }
    }

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
    }
}

void PastLevel3::handleDragonDefeat()
{
    if (dragon == nullptr)
    {
        return;
    }

    gemAvailable = true;
    const sf::Vector2f defeatPosition =
        dragon->getDefeatPosition();
    const unsigned int rewardCoins =
        dragon->getRewardCoins();
    const float pickupRadius =
        dragon->getGemPickupRadius();

    const float marginX = 95.f * worldScale;
    const sf::Vector2f gemPosition{
        std::clamp(
            defeatPosition.x,
            worldBounds.position.x + marginX,
            worldBounds.position.x + worldBounds.size.x - marginX),
        std::clamp(
            defeatPosition.y,
            GameConfig::PastLevel3::WalkableMinimumMapY * worldScale,
            GameConfig::PastLevel3::WalkableMaximumMapY * worldScale)
    };

    spawnEraGemFragment(
        LevelEra::Past,
        gemPosition,
        std::max(pickupRadius, GameConfig::Gem::PickupRadius) *
            worldScale,
        [this, rewardCoins]()
        {
            gemCollected = true;
            player.addCoins(rewardCoins);
            if (game != nullptr)
            {
                game->addAccumulatedCoins(rewardCoins);
            }
            if (activeEncounterIndex >= 0)
            {
                completeEncounter(activeEncounterIndex);
                activeEncounterIndex = -1;
            }
            levelCompleted = true;
        });
}

void PastLevel3::updateKnights(
    float deltaTime,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    const float dt = std::max(0.f, deltaTime);
    for (std::size_t index = 0; index < knights.size();)
    {
        Knight& knight = *knights[index];
        if (knight.getHp() <= 0)
        {
            knight.beginDeathAnimation();
            knight.update(dt);
            if (knight.isDeathAnimationFinished())
            {
                spawnEnemyDrop(knight.getPosition());
                knights.erase(knights.begin() + index);
            }
            else
            {
                ++index;
            }
            continue;
        }

        const sf::Vector2f previousPosition = knight.getPosition();
        if (!playerDefeated)
        {
            knight.updateCombat(dt, player, worldScale);
        }
        else
        {
            knight.update(dt);
        }
        resolveMovement(knight, previousPosition, activeArenaBounds);
        ++index;
    }

}

void PastLevel3::updateKnightSpawns(float deltaTime)
{
    if (gemAvailable ||
        (dragon != nullptr &&
         dragon->isDefeatCinematicActive()))
    {
        return;
    }

    while (nextKnightSpawnIndex < knightData.spawnMapPositions.size() &&
           knights.size() < knightData.maximumActive &&
           player.getPosition().x >=
               knightData.spawnMapPositions[nextKnightSpawnIndex] * worldScale)
    {
        spawnKnight();
        ++nextKnightSpawnIndex;
    }

    if (dragon != nullptr && dragon->getHp() > 0 &&
        nextKnightSpawnIndex < knightData.spawnMapPositions.size() &&
        knights.size() < knightData.maximumActive)
    {
        knightReinforcementTimer -= deltaTime;
        if (knightReinforcementTimer <= 0.f)
        {
            spawnKnight();
            ++nextKnightSpawnIndex;
            knightReinforcementTimer = 7.5f;
        }
    }
}

void PastLevel3::spawnKnight()
{
    auto knight = std::make_unique<Knight>(knightData);
    const float minimumX =
        worldBounds.position.x +
        GameConfig::PastLevel3::BodyHalfWidth * worldScale;
    const float maximumX =
        worldBounds.position.x + worldBounds.size.x -
        GameConfig::PastLevel3::BodyHalfWidth * worldScale;
    const float playerX = player.getPosition().x;
    float spawnX = playerX +
        knightData.entryOffsetMapX * worldScale;
    if (spawnX > maximumX)
    {
        spawnX = playerX -
            knightData.entryOffsetMapX * worldScale;
    }
    spawnX = std::clamp(spawnX, minimumX, maximumX);
    knight->setPosition({spawnX, player.getPosition().y});
    knights.push_back(std::move(knight));
}

void PastLevel3::updatePlayerAttacks()
{
    if (playerDefeated || !player.isAttacking())
    {
        return;
    }

    for (const std::unique_ptr<Knight>& knight : knights)
    {
        if (player.attackTarget(*knight))
        {
            return;
        }
    }
    if (dragon != nullptr && dragon->isVulnerable())
    {
        player.attackTarget(*dragon);
    }
}

void PastLevel3::updatePlayerWeapon(float deltaTime)
{
    Weapon* weapon = player.getEquippedWeapon();
    if (weapon == nullptr)
    {
        return;
    }

    weapon->updateFireCooldown(deltaTime);
    if (playerDefeated ||
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
        !weapon->tryFire())
    {
        return;
    }

    const float direction = player.isFacingRight() ? 1.f : -1.f;
    const sf::Vector2f position = player.getPosition();
    playerBullets.append(Bullet(
        {position.x + direction * 34.f * worldScale,
         position.y - 28.f * worldScale},
        direction,
        950.f * worldScale,
        weapon->getDamage(),
        sf::Color(255, 227, 125),
        GameConfig::Bullet::Radius * worldScale,
        weapon->getRangeMultiplier()));

    Inventory& inventory = player.getInventory();
    const bool weaponDepleted = weapon->getAmmo() == 0;
    if (weaponDepleted)
    {
        inventory.removeItem(weapon);
        inventory.refreshPriorities();
        player.selectInventorySlot(0);
    }
}

void PastLevel3::updatePlayerBullets(float deltaTime)
{
    for (std::size_t index = 0; index < playerBullets.size();)
    {
        Designar::DynArray<Entity*> targets;
        for (const std::unique_ptr<Knight>& knight : knights)
        {
            if (knight->getHp() > 0)
            {
                targets.append(knight.get());
            }
        }
        if (dragon != nullptr && dragon->getHp() > 0 &&
            dragon->isVulnerable())
        {
            targets.append(dragon.get());
        }

        if (!playerBullets[index].update(
                deltaTime,
                targets,
                projectileCollisionAreas,
                worldBounds))
        {
            playerBullets.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }
}

void PastLevel3::drawWorld()
{
    if (dragon != nullptr)
    {
        dragon->drawEffects(*window, player);
    }

    player.draw(*window);
    if (Weapon* weapon = player.getEquippedWeapon())
    {
        const sf::Vector2f position = player.getPosition();
        const float facingOffset = player.isFacingRight() ? 34.f : -34.f;
        weapon->setPosition({
            position.x + facingOffset * worldScale,
            position.y - 18.f * worldScale
        });
        weapon->getAnimation().setFacingRight(player.isFacingRight());
        weapon->drawHeld(*window);
    }

    if (dragon != nullptr)
    {
        dragon->draw(*window);
    }

    for (const std::unique_ptr<Knight>& knight : knights)
    {
        knight->draw(*window);
    }

    for (const Bullet& bullet : playerBullets)
    {
        bullet.draw(*window);
    }
    if (dragon != nullptr)
    {
        dragon->drawWorldHealthBar(*window);
    }

    window->setView(window->getDefaultView());
    drawFog();
    window->setView(getCameraView());
}

void PastLevel3::drawHud()
{
    const sf::Vector2f playerBarPosition(
        GameConfig::PastLevel3::PlayerHealthBarMargin,
        GameConfig::PastLevel3::PlayerHealthBarTop);
    const sf::Vector2f playerBarSize(
        GameConfig::PastLevel3::PlayerHealthBarWidth,
        GameConfig::PastLevel3::HealthBarHeight);
    sf::RectangleShape playerBarBackground(playerBarSize);
    playerBarBackground.setPosition(playerBarPosition);
    playerBarBackground.setFillColor(
        GameConfig::PastLevel3::HealthBarBackground);
    playerBarBackground.setOutlineColor(sf::Color(225, 225, 225, 190));
    playerBarBackground.setOutlineThickness(1.f);
    window->draw(playerBarBackground);

    const float playerHealthRatio = player.getMaxHp() > 0
        ? std::clamp(
              static_cast<float>(player.getHp()) /
                  static_cast<float>(player.getMaxHp()),
              0.f,
              1.f)
        : 0.f;
    sf::RectangleShape playerHealth({
        playerBarSize.x * playerHealthRatio,
        playerBarSize.y
    });
    playerHealth.setPosition(playerBarPosition);
    playerHealth.setFillColor(
        GameConfig::PastLevel3::PlayerHealthBarColor);
    window->draw(playerHealth);

    if (dragon != nullptr &&
        !gemCollected)
    {
        dragon->drawHud(*window, window->getSize());
    }
}

void PastLevel3::initializeCollisionAreas()
{
    movementCollisionAreas.clear();
    projectileCollisionAreas.clear();
    for (const GameConfig::CollisionObstacle& obstacle :
         GameConfig::PastLevel3::CollisionObstacles)
    {
        const sf::FloatRect area = toFloatRect(obstacle.bounds, worldScale);
        if (obstacle.blocksMovement)
        {
            movementCollisionAreas.append(area);
        }
        if (obstacle.blocksProjectiles)
        {
            projectileCollisionAreas.append(area);
        }
    }
}

bool PastLevel3::collidesAt(const sf::Vector2f& position) const
{
    const float halfWidth =
        GameConfig::PastLevel3::BodyHalfWidth * worldScale;
    const float bodyHeight =
        GameConfig::PastLevel3::BodyHeight * worldScale;
    const sf::FloatRect body(
        {position.x - halfWidth, position.y - bodyHeight},
        {halfWidth * 2.f, bodyHeight});
    for (const sf::FloatRect& area : movementCollisionAreas)
    {
        if (area.findIntersection(body).has_value())
        {
            return true;
        }
    }
    return false;
}

void PastLevel3::resolveMovement(
    Entity& entity,
    const sf::Vector2f& previousPosition,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    const float halfWidth =
        GameConfig::PastLevel3::BodyHalfWidth * worldScale;
    const sf::Vector2f target = entity.getPosition();
    sf::Vector2f resolved = previousPosition;
    float minimumX = worldBounds.position.x + halfWidth;
    float maximumX =
        worldBounds.position.x + worldBounds.size.x - halfWidth;
    if (activeArenaBounds.has_value())
    {
        minimumX = std::max(minimumX, activeArenaBounds->minimumX);
        maximumX = std::min(maximumX, activeArenaBounds->maximumX);
    }

    sf::Vector2f candidate(
        std::clamp(target.x, minimumX, maximumX),
        resolved.y);
    if (!collidesAt(candidate))
    {
        resolved.x = candidate.x;
    }

    candidate = {
        resolved.x,
        std::clamp(
            target.y,
            GameConfig::PastLevel3::WalkableMinimumMapY * worldScale,
            GameConfig::PastLevel3::WalkableMaximumMapY * worldScale)
    };
    if (!collidesAt(candidate))
    {
        resolved.y = candidate.y;
    }
    entity.setPosition(resolved);
}

void PastLevel3::drawFog()
{
    const sf::Vector2u size = window->getSize();
    const float width = static_cast<float>(size.x);
    const float height = static_cast<float>(size.y);
    const float drift = std::sin(fogTimer * 0.18f) * width * 0.025f;
    const std::array<sf::Vector2f, 6> centers{{
        {width * 0.07f + drift, height * 0.18f},
        {width * 0.28f - drift, height * 0.12f},
        {width * 0.49f + drift, height * 0.2f},
        {width * 0.69f - drift, height * 0.12f},
        {width * 0.9f + drift, height * 0.18f},
        {width * 0.47f - drift, height * 0.02f}
    }};
    const std::array<float, 6> radii{{
        width * 0.28f, width * 0.3f, width * 0.31f,
        width * 0.29f, width * 0.28f, width * 0.35f
    }};

    for (std::size_t index = 0; index < centers.size(); ++index)
    {
        sf::CircleShape cloud(radii[index]);
        cloud.setOrigin({radii[index], radii[index]});
        cloud.setPosition(centers[index]);
        cloud.setFillColor(sf::Color(174, 181, 193, 42));
        window->draw(cloud);
    }

    sf::RectangleShape veil({width, height * 0.3f});
    veil.setPosition({0.f, 0.f});
    veil.setFillColor(sf::Color(179, 185, 198, 18));
    window->draw(veil);
}
