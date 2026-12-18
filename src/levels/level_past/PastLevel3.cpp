#include "include/levels/level_past/PastLevel3.hpp"
#include "include/enemies/era1/Dragon.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/managers/CombatHudRenderer.hpp"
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
          PastLevel3EncounterDirector::createEncounters(
              getWorldScale(window),
              dragonDataValue),
          getWorldBounds(window)),
      worldScale(getWorldScale(window)),
      dragonData(std::move(dragonDataValue)),
      knightData(std::move(knightDataValue))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    const sf::FloatRect collisionBounds(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    collisionSystem.configure(
        collisionBounds,
        GameConfig::PastLevel3::BodyHalfWidth * worldScale,
        GameConfig::PastLevel3::BodyHeight * worldScale,
        GameConfig::PastLevel3::WalkableMinimumMapY * worldScale,
        GameConfig::PastLevel3::WalkableMaximumMapY * worldScale);
    collisionSystem.initializeFromObstacles(
        GameConfig::PastLevel3::CollisionObstacles.data(),
        GameConfig::PastLevel3::CollisionObstacles.size(),
        worldScale);
    weaponSystemConfig = {
        34.f * worldScale,
        -28.f * worldScale,
        950.f * worldScale,
        sf::Color(255, 227, 125),
        GameConfig::Bullet::Radius * worldScale,
        34.f * worldScale,
        -18.f * worldScale
    };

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
    encounterDirector.beginEncounter();
    dragon = std::make_unique<Dragon>(
        dragonData,
        worldScale,
        collisionSystem.getWorldBounds());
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
    collisionSystem.resolveMovement(
        player,
        previousPlayerPosition,
        activeArenaBounds);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
        return;
    }

    updateKnights(dt, activeArenaBounds);
    updatePlayerAttacks();
    updateKnightSpawns(dt);
    playerWeaponSystem.updateWeapon(
        player,
        dt,
        weaponSystemConfig,
        !playerDefeated,
        {},
        [this]()
        {
            playSoundEffect("shoot");
        });
    updatePlayerProjectiles(dt);
    if (dragon != nullptr)
    {
        dragon->update(dt, player);
        if (dragon->isDefeatCinematicActive())
        {
            playerWeaponSystem.clearProjectiles();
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
    const sf::FloatRect& worldBounds = collisionSystem.getWorldBounds();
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
            playSoundEffect("coin");
            player.addCoins(rewardCoins);
            if (game != nullptr)
            {
                game->getShopSystem().addAccumulatedCoins(rewardCoins);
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
        collisionSystem.resolveMovement(
            knight,
            previousPosition,
            activeArenaBounds);
        ++index;
    }

}

void PastLevel3::updateKnightSpawns(float deltaTime)
{
    const std::vector<sf::Vector2f> spawnPositions =
        encounterDirector.updateKnightSpawns(
            deltaTime,
            knightData,
            knights.size(),
            player.getPosition(),
            collisionSystem.getWorldBounds(),
            worldScale,
            !gemAvailable &&
                (dragon == nullptr ||
                 !dragon->isDefeatCinematicActive()),
            dragon != nullptr && dragon->getHp() > 0);
    for (const sf::Vector2f& position : spawnPositions)
    {
        spawnKnight(position);
    }
}

void PastLevel3::spawnKnight(const sf::Vector2f& position)
{
    auto knight = std::make_unique<Knight>(knightData);
    knight->setPosition(position);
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

void PastLevel3::updatePlayerProjectiles(float deltaTime)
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

    playerWeaponSystem.updateProjectiles(
        deltaTime,
        targets,
        collisionSystem.getProjectileAreas(),
        collisionSystem.getWorldBounds(),
        {},
        [this]()
        {
            playSoundEffect("damage");
        });
}

void PastLevel3::drawWorld()
{
    if (dragon != nullptr)
    {
        dragon->drawEffects(*window, player);
    }

    player.draw(*window);
    playerWeaponSystem.drawEquippedWeapon(
        player,
        *window,
        weaponSystemConfig);

    if (dragon != nullptr)
    {
        dragon->draw(*window);
    }

    for (const std::unique_ptr<Knight>& knight : knights)
    {
        knight->draw(*window);
    }

    playerWeaponSystem.drawProjectiles(*window);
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
    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        GameConfig::PastLevel3::HealthBarBackground,
        GameConfig::PastLevel3::PlayerHealthBarColor);

    if (dragon != nullptr &&
        !gemCollected)
    {
        dragon->drawHud(*window, window->getSize());
    }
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
