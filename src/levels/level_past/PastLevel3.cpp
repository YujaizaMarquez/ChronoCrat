#include "include/levels/level_past/PastLevel3.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/item/Weapon.hpp"
#include "include/json.hpp"
#include <SFML/Graphics/ConvexShape.hpp>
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

float distanceSquared(const sf::Vector2f& first, const sf::Vector2f& second)
{
    const sf::Vector2f difference = first - second;
    return difference.x * difference.x + difference.y * difference.y;
}

sf::FloatRect toFloatRect(const GameConfig::Rect& rectangle, float scale)
{
    return {
        {rectangle.x * scale, rectangle.y * scale},
        {rectangle.width * scale, rectangle.height * scale}
    };
}

DragonEncounterData loadDragonData(const std::string& jsonPath)
{
    std::ifstream file(jsonPath);
    if (!file.is_open())
    {
        throw std::runtime_error(
            "No se pudo abrir la configuracion del dragon: " + jsonPath);
    }

    nlohmann::json json;
    file >> json;
    if (!json.is_object())
    {
        throw std::runtime_error(
            "La configuracion del dragon debe ser un objeto JSON: " +
            jsonPath);
    }

    const auto& phases = json.at("phases");
    const auto& phaseOne = phases.at("one");
    const auto& phaseTwo = phases.at("two");
    const auto& phaseThree = phases.at("three");
    const auto& stomp = phaseOne.at("stomp");
    const auto& flight = phaseTwo.at("flight");
    const auto& fallingFireball = phaseTwo.at("fallingFireball");
    const auto& bite = phaseTwo.at("bite");
    const auto& breath = phaseThree.at("breath");
    const auto& horizontalFireball =
        phaseThree.at("horizontalFireball");
    const auto& burn = phaseThree.at("burn");
    const auto& spawn = json.at("spawn");
    const auto& chase = json.at("chase");

    DragonEncounterData data;
    data.jsonPath = jsonPath;
    data.triggerMapX = spawn.at("triggerMapX").get<float>();
    data.spawnMapX = spawn.at("mapX").get<float>();
    data.spawnMapY = spawn.at("mapY").get<float>();
    data.health = json.at("maxHp").get<int>();
    data.visualScale = json.at("visualScale").get<float>();
    data.chaseSpeed = json.at("speed").get<float>();
    data.followDistance = chase.at("followDistance").get<float>();
    data.phaseTwoHealthFraction =
        json.at("phaseTransitions").at("phaseTwoHealthFraction").get<float>();
    data.phaseThreeHealthFraction =
        json.at("phaseTransitions").at("phaseThreeHealthFraction").get<float>();
    data.stompCooldown = stomp.at("cooldown").get<float>();
    data.stompWindup = stomp.at("windup").get<float>();
    data.stompImpactDuration = stomp.at("impactDuration").get<float>();
    data.stompRadius = stomp.at("radius").get<float>();
    data.stompApproachDistance = stomp.at("approachDistance").get<float>();
    data.stompDamage = stomp.at("damage").get<int>();
    data.flightDuration = flight.at("duration").get<float>();
    data.flightAltitudeMapY = flight.at("altitudeMapY").get<float>();
    data.flightTransitionDuration =
        flight.at("transitionDuration").get<float>();
    data.landingDuration = flight.at("landingDuration").get<float>();
    data.landingImpactDuration =
        flight.at("landingImpactDuration").get<float>();
    data.landingImpactRadius =
        flight.at("landingImpactRadius").get<float>();
    data.fallingFireballInterval =
        fallingFireball.at("interval").get<float>();
    data.fallingFireballSpeed = fallingFireball.at("speed").get<float>();
    data.fallingFireballLifetime =
        fallingFireball.at("lifetime").get<float>();
    data.fallingFireballRadius =
        fallingFireball.at("radius").get<float>();
    data.fallingFireballSpawnOffsetY =
        fallingFireball.at("spawnOffsetY").get<float>();
    data.fallingFireballDamage =
        fallingFireball.at("damage").get<int>();
    data.fireballImpactRadius =
        fallingFireball.at("impactRadius").get<float>();
    data.firePatchDuration =
        fallingFireball.at("patchDuration").get<float>();
    data.firePatchDamageInterval =
        fallingFireball.at("patchDamageInterval").get<float>();
    data.biteRange = bite.at("range").get<float>();
    data.biteCooldown = bite.at("cooldown").get<float>();
    data.biteAfterLandingDelay =
        bite.at("afterLandingDelay").get<float>();
    data.biteWindup = bite.at("windup").get<float>();
    data.biteImpactDuration = bite.at("impactDuration").get<float>();
    data.biteImpactRadius = bite.at("impactRadius").get<float>();
    data.biteVerticalRange = bite.at("verticalRange").get<float>();
    data.biteTelegraphHeight =
        bite.at("telegraphHeight").get<float>();
    data.biteTelegraphOffsetY =
        bite.at("telegraphOffsetY").get<float>();
    data.biteDamage = bite.at("damage").get<int>();
    data.breathCooldown = breath.at("cooldown").get<float>();
    data.breathWindup = breath.at("windup").get<float>();
    data.breathDuration = breath.at("duration").get<float>();
    data.breathVerticalRange = breath.at("verticalRange").get<float>();
    data.breathDamage = breath.at("damage").get<int>();
    data.horizontalFireballInterval =
        horizontalFireball.at("interval").get<float>();
    data.horizontalFireballSpeed =
        horizontalFireball.at("speed").get<float>();
    data.horizontalFireballLifetime =
        horizontalFireball.at("lifetime").get<float>();
    data.horizontalFireballRadius =
        horizontalFireball.at("radius").get<float>();
    data.horizontalFireballSpawnOffsetX =
        horizontalFireball.at("spawnOffsetX").get<float>();
    data.horizontalFireballDamage =
        horizontalFireball.at("damage").get<int>();
    data.burnDuration = burn.at("duration").get<float>();
    data.burnDamageInterval = burn.at("damageInterval").get<float>();
    data.burnDamage = burn.at("damage").get<int>();
    data.rewardCoins = json.at("rewardCoins").get<unsigned int>();
    data.gemPickupRadius = json.at("gemPickupRadius").get<float>();

    if (data.health <= 0 || data.visualScale <= 0.f ||
        data.chaseSpeed <= 0.f || data.stompRadius <= 0.f ||
        data.flightTransitionDuration <= 0.f ||
        data.phaseTwoHealthFraction <= data.phaseThreeHealthFraction)
    {
        throw std::runtime_error(
            "La configuracion del dragon contiene valores invalidos: " +
            jsonPath);
    }

    return data;
}

void drawFlameTongue(
    sf::RenderWindow& window,
    const sf::Vector2f& base,
    float width,
    float height,
    float sway,
    const sf::Color& color)
{
    sf::ConvexShape flame;
    flame.setPointCount(7);
    flame.setPoint(0, {-width, 0.f});
    flame.setPoint(1, {-width * 0.72f, -height * 0.4f});
    flame.setPoint(2, {-width * 0.34f, -height * 0.58f});
    flame.setPoint(3, {sway, -height});
    flame.setPoint(4, {width * 0.3f, -height * 0.66f});
    flame.setPoint(5, {width * 0.7f, -height * 0.36f});
    flame.setPoint(6, {width, 0.f});
    flame.setPosition(base);
    flame.setFillColor(color);
    window.draw(flame);
}
}

PastLevel3::PastLevel3(sf::RenderWindow* window, Game* game)
    : PastLevel3(
          window,
          game,
          loadDragonData(GameConfig::PastLevel3::DragonDataPath),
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
    dragon = std::make_unique<Enemy>();
    if (!dragon->loadFromJson(dragonData.jsonPath))
    {
        throw std::runtime_error(
            "No se pudo cargar el JSON del dragon medieval");
    }

    dragonGroundY = std::clamp(
    dragonData.spawnMapY * worldScale,
    GameConfig::PastLevel3::WalkableMinimumMapY * worldScale,
    GameConfig::PastLevel3::WalkableMaximumMapY * worldScale);
    dragon->setPosition({
        dragonData.spawnMapX * worldScale,
        dragonGroundY
    });
    knightReinforcementTimer = 6.0f;

    dragon->setMaxHp(dragonData.health);
    dragon->setHp(dragonData.health);
    dragon->setIsBoss(true);
    dragon->setVisualScale(dragonData.visualScale);
    dragon->setPosition({
        dragonData.spawnMapX * worldScale,
        dragonData.spawnMapY * worldScale
    });

    stompTargetPosition = player.getPosition();
    stompWindupRemaining = 0.f;
    stompCooldown = 0.f;
    fallingFireballTimer = dragonData.fallingFireballInterval;
    biteTimer = dragonData.biteCooldown;
    breathCooldown = dragonData.breathCooldown;
    horizontalFireballTimer =
        dragonData.horizontalFireballInterval;
}

void PastLevel3::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const float dt = std::max(0.f, deltaTime);
    fogTimer += dt;
    gemPulseTimer += dt;
    stompImpactRemaining = std::max(0.f, stompImpactRemaining - dt);
    biteImpactRemaining = std::max(0.f, biteImpactRemaining - dt);
    landingImpactRemaining = std::max(0.f, landingImpactRemaining - dt);

    if (dragonDefeatCinematic)
    {
        player.update(dt, false);
        updateDragonDefeatCinematic(dt);
        updateDragonDeathEffects(dt);
        return;
    }

    updateDragonDeathEffects(dt);

    const sf::Vector2f previousPlayerPosition = player.getPosition();
    player.update(dt, !playerDefeated);
    resolveMovement(player, previousPlayerPosition, activeArenaBounds);

    if (burnRemaining > 0.f)
    {
        burnRemaining = std::max(0.f, burnRemaining - dt);
        burnDamageTimer -= dt;
        if (burnRemaining > 0.f && burnDamageTimer <= 0.f)
        {
            damagePlayer(dragonData.burnDamage);
            burnDamageTimer = dragonData.burnDamageInterval;
        }
    }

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
    updatePhaseThresholds();
    updateDragon(dt);
    updateFireEffects(dt);
    updateGem();

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
    }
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
    if (gemAvailable || dragonDefeatCinematic)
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

void PastLevel3::moveDragonTowardsPlayer(
    float deltaTime,
    float preferredDistance)
{
    if (dragon == nullptr)
    {
        return;
    }

    const float dt = std::max(0.f, deltaTime);
    sf::Vector2f position = dragon->getPosition();
    const sf::Vector2f playerPos = player.getPosition();

    const float diffX = playerPos.x - position.x;
    dragon->setFacingRight(diffX >= 0.f);

    const float minimumX =
        worldBounds.position.x +
        GameConfig::PastLevel3::BodyHalfWidth * worldScale;
    const float maximumX =
        worldBounds.position.x + worldBounds.size.x -
        GameConfig::PastLevel3::BodyHalfWidth * worldScale;
    const float minimumY =
        GameConfig::PastLevel3::WalkableMinimumMapY * worldScale;
    const float maximumY =
        GameConfig::PastLevel3::WalkableMaximumMapY * worldScale;

    const float absX = std::abs(diffX);
    if (absX > preferredDistance)
    {
        const float dirX = diffX > 0.f ? 1.f : -1.f;
        const float moveX = std::min(
            absX - preferredDistance,
            dragonData.chaseSpeed * worldScale * dt);
        position.x = std::clamp(position.x + dirX * moveX, minimumX, maximumX);
    }

    const float targetY = std::clamp(playerPos.y, minimumY, maximumY);
    const float diffY = targetY - dragonGroundY;
    const float maxMoveY = dragonData.chaseSpeed * 0.75f * worldScale * dt;
    if (std::abs(diffY) <= maxMoveY)
    {
        dragonGroundY = targetY;
    }
    else
    {
        dragonGroundY += (diffY > 0.f ? 1.f : -1.f) * maxMoveY;
    }
    dragonGroundY = std::clamp(dragonGroundY, minimumY, maximumY);

    position.y = dragonGroundY - dragonFlightHeight;
    dragon->setPosition(position);
}

void PastLevel3::updateDragon(float deltaTime)
{
    if (dragon == nullptr || dragon->getHp() <= 0 || playerDefeated)
    {
        return;
    }

    const float dt = std::max(0.f, deltaTime);
    sf::Vector2f dragonPosition = dragon->getPosition();
    const sf::Vector2f playerPosition = player.getPosition();
    dragon->setFacingRight(playerPosition.x >= dragonPosition.x);

    if (phase == 1)
    {
        if (stompWindupRemaining > 0.f)
        {
            stompWindupRemaining =
                std::max(0.f, stompWindupRemaining - dt);
            if (stompWindupRemaining <= 0.f)
            {
                stompImpactPosition = stompTargetPosition;
                stompImpactRemaining =
                    dragonData.stompImpactDuration;
                if (distanceSquared(playerPosition, stompTargetPosition) <=
                    std::pow(dragonData.stompRadius * worldScale, 2.f))
                {
                    damagePlayer(dragonData.stompDamage);
                }
            }
            dragon->playAnimation("idle");
        }
        else
        {
            const float approachDistance =
                dragonData.stompApproachDistance * worldScale;
            moveDragonTowardsPlayer(dt, approachDistance);
            dragonPosition = dragon->getPosition();
            stompCooldown = std::max(0.f, stompCooldown - dt);
            if (stompCooldown <= 0.f &&
                std::abs(playerPosition.x - dragonPosition.x) <=
                    approachDistance)
            {
                stompTargetPosition = playerPosition;
                stompWindupRemaining =
                    dragonData.stompWindup;
                stompCooldown = dragonData.stompCooldown;
                dragon->playAnimation("idle");
            }
            else if (std::abs(playerPosition.x - dragonPosition.x) >
                     approachDistance)
            {
                dragon->playAnimation("walk");
            }
            else
            {
                dragon->playAnimation("idle");
            }
        }
    }
    else if (phase == 2)
    {
        if (dragonFlying)
        {
            flightRemaining -= dt;
            fallingFireballTimer -= dt;
            const float flightHeight =
                dragonData.flightAltitudeMapY * worldScale;
            dragonFlightHeight = std::min(
                flightHeight,
                dragonFlightHeight +
                    flightHeight /
                        dragonData.flightTransitionDuration *
                        dt);
            moveDragonTowardsPlayer(
                dt,
                dragonData.followDistance * worldScale);
            dragonPosition = dragon->getPosition();
            dragonPosition.y =
                dragonData.spawnMapY * worldScale - dragonFlightHeight;
            dragon->setPosition(dragonPosition);
            dragon->playAnimation("walk");

            if (fallingFireballTimer <= 0.f)
            {
                fireProjectiles.push_back({
                    {
                        playerPosition.x,
                        dragonPosition.y +
                            dragonData.fallingFireballSpawnOffsetY *
                                worldScale
                    },
                    {0.f, dragonData.fallingFireballSpeed * worldScale},
                    dragonData.fallingFireballLifetime,
                    playerPosition.y,
                    dragonData.fallingFireballRadius * worldScale,
                    dragonData.fallingFireballDamage,
                    true
                });
                fallingFireballTimer =
                    dragonData.fallingFireballInterval;
            }
            if (flightRemaining <= 0.f)
            {
                dragonFlying = false;
                landingRemaining =
                    dragonData.flightTransitionDuration;
            }
        }
        else if (dragonFlightHeight > 0.f)
        {
            landingRemaining = std::max(0.f, landingRemaining - dt);
            const float flightHeight =
                dragonData.flightAltitudeMapY * worldScale;
            dragonFlightHeight = std::max(
                0.f,
                dragonFlightHeight -
                    flightHeight /
                        dragonData.flightTransitionDuration *
                        dt);
            dragonPosition.y =
                dragonData.spawnMapY * worldScale - dragonFlightHeight;
            dragon->setPosition(dragonPosition);
            dragon->playAnimation("idle");
            if (dragonFlightHeight <= 0.f)
            {
                landingImpactRemaining = dragonData.landingImpactDuration;
                landingImpactPosition = {
                    dragonPosition.x,
                    dragonData.spawnMapY * worldScale
                };
                landingRemaining = dragonData.landingDuration;
                biteTimer = dragonData.biteAfterLandingDelay;
            }
        }
        else
        {
            moveDragonTowardsPlayer(
                dt,
                dragonData.followDistance * worldScale);
            dragonPosition = dragon->getPosition();
            landingRemaining = std::max(0.f, landingRemaining - dt);
            if (biteWindupRemaining > 0.f)
            {
                biteWindupRemaining =
                    std::max(0.f, biteWindupRemaining - dt);
                if (biteWindupRemaining <= 0.f)
                {
                    biteImpactRemaining =
                        dragonData.biteImpactDuration;
                    biteImpactPosition = playerPosition;
                    biteTimer = dragonData.biteCooldown;
                    const sf::Vector2f difference =
                        playerPosition - dragonPosition;
                    const bool inFront = dragon->isFacingRight()
                        ? difference.x >= 0.f
                        : difference.x <= 0.f;
                    if (inFront &&
                        std::abs(difference.y) <=
                            dragonData.biteVerticalRange * worldScale &&
                        distanceSquared(playerPosition, dragonPosition) <=
                            std::pow(dragonData.biteRange * worldScale, 2.f))
                    {
                        damagePlayer(dragonData.biteDamage);
                    }
                }
            }
            else
            {
                biteTimer = std::max(0.f, biteTimer - dt);
                if (biteTimer <= 0.f &&
                    std::abs(playerPosition.x - dragonPosition.x) <=
                        dragonData.biteRange * worldScale)
                {
                    biteWindupRemaining =
                        dragonData.biteWindup;
                }
            }
            dragon->playAnimation(
                std::abs(playerPosition.x - dragonPosition.x) >
                        dragonData.followDistance * worldScale
                    ? "walk"
                    : "idle");
            if (landingRemaining <= 0.f)
            {
                dragonFlying = true;
                flightRemaining = dragonData.flightDuration;
                fallingFireballTimer =
                    dragonData.fallingFireballInterval;
                biteWindupRemaining = 0.f;
                biteTimer = dragonData.biteCooldown;
            }
        }
    }
    else if (phase == 3)
    {
        if (breathRemaining <= 0.f && breathWindupRemaining <= 0.f)
        {
            moveDragonTowardsPlayer(
                dt,
                dragonData.followDistance * worldScale);
            dragonPosition = dragon->getPosition();
            dragon->playAnimation(
                std::abs(playerPosition.x - dragonPosition.x) >
                        dragonData.followDistance * worldScale
                    ? "walk"
                    : "idle");
        }

        horizontalFireballTimer -= dt;
        if (breathRemaining > 0.f)
        {
            breathRemaining = std::max(0.f, breathRemaining - dt);
            if (std::abs(playerPosition.y - dragonPosition.y) <=
                    dragonData.breathVerticalRange * worldScale &&
                ((dragon->isFacingRight() &&
                  playerPosition.x >= dragonPosition.x) ||
                 (!dragon->isFacingRight() &&
                  playerPosition.x <= dragonPosition.x)))
            {
                if (!breathHit)
                {
                    damagePlayer(dragonData.breathDamage);
                    breathHit = true;
                }
                startBurning();
            }
        }
        else if (breathWindupRemaining > 0.f)
        {
            breathWindupRemaining -= dt;
            if (breathWindupRemaining <= 0.f)
            {
                breathRemaining =
                    dragonData.breathDuration;
                breathHit = false;
            }
        }
        else
        {
            breathCooldown -= dt;
            if (breathCooldown <= 0.f)
            {
                breathWindupRemaining =
                    dragonData.breathWindup;
                breathCooldown = dragonData.breathCooldown;
            }
        }

        if (horizontalFireballTimer <= 0.f)
        {
            const float direction = dragon->isFacingRight() ? 1.f : -1.f;
            fireProjectiles.push_back({
                {
                    dragonPosition.x +
                        direction *
                            dragonData.horizontalFireballSpawnOffsetX *
                            worldScale,
                 playerPosition.y},
                {direction *
                     dragonData.horizontalFireballSpeed * worldScale,
                 0.f},
                dragonData.horizontalFireballLifetime,
                playerPosition.y,
                dragonData.horizontalFireballRadius * worldScale,
                dragonData.horizontalFireballDamage,
                false
            });
            horizontalFireballTimer =
                dragonData.horizontalFireballInterval;
        }
    }

    dragon->update(dt);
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
    if (dragon != nullptr && isDragonVulnerable())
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
            isDragonVulnerable())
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

void PastLevel3::updateFireEffects(float deltaTime)
{
    const sf::Vector2f playerPosition = player.getPosition();
    for (std::size_t index = 0; index < fireProjectiles.size();)
    {
        FireProjectile& projectile = fireProjectiles[index];
        projectile.remainingTime -= deltaTime;
        projectile.position += projectile.velocity * deltaTime;
        bool remove = projectile.remainingTime <= 0.f;

        if (projectile.falling &&
            projectile.position.y >= projectile.targetY)
        {
            projectile.position.y = projectile.targetY;
            firePatches.push_back({
                projectile.position,
                dragonData.fireballImpactRadius * worldScale,
                dragonData.firePatchDuration,
                0.f
            });
            remove = true;
        }
        else if (!projectile.falling &&
                 distanceSquared(projectile.position, playerPosition) <=
                     std::pow(
                         projectile.radius +
                             GameConfig::PastLevel3::BodyHalfWidth *
                                 worldScale,
                         2.f))
        {
            damagePlayer(projectile.damage);
            startBurning();
            remove = true;
        }

        if (remove)
        {
            fireProjectiles.erase(fireProjectiles.begin() + index);
        }
        else
        {
            ++index;
        }
    }

    for (std::size_t index = 0; index < firePatches.size();)
    {
        FirePatch& patch = firePatches[index];
        patch.remainingTime -= deltaTime;
        patch.damageTimer -= deltaTime;
        if (patch.remainingTime <= 0.f)
        {
            firePatches.erase(firePatches.begin() + index);
            continue;
        }

        if (patch.damageTimer <= 0.f &&
            distanceSquared(patch.position, playerPosition) <=
                std::pow(
                    patch.radius +
                        GameConfig::PastLevel3::BodyHalfWidth * worldScale,
                    2.f))
        {
            damagePlayer(dragonData.fallingFireballDamage);
            startBurning();
            patch.damageTimer = dragonData.firePatchDamageInterval;
        }
        ++index;
    }
}

void PastLevel3::updatePhaseThresholds()
{
    if (dragon == nullptr)
    {
        return;
    }

    if (dragon->getHp() <= 0)
    {
        dragon->setHp(0);
        if (!dragonDefeatCinematic && !gemAvailable)
        {
            startDragonDefeatCinematic();
        }
        return;
    }

    const float healthFraction =
        static_cast<float>(dragon->getHp()) /
        static_cast<float>(dragonData.health);
    if (phase == 1 &&
        healthFraction <= dragonData.phaseTwoHealthFraction)
    {
        beginPhase(2);
    }
    else if (phase == 2 &&
             healthFraction <= dragonData.phaseThreeHealthFraction)
    {
        beginPhase(3);
    }
}

void PastLevel3::beginPhase(int nextPhase)
{
    phase = nextPhase;
    stompWindupRemaining = 0.f;
    biteWindupRemaining = 0.f;
    dragonFlightHeight = 0.f;
    landingImpactRemaining = 0.f;
    breathRemaining = 0.f;
    breathWindupRemaining = 0.f;

    if (dragon != nullptr)
    {
        if (phase == 2)
        {
            dragonFlying = true;
            flightRemaining = dragonData.flightDuration;
            fallingFireballTimer =
                dragonData.fallingFireballInterval;
            landingRemaining = 0.f;
            biteTimer = dragonData.biteCooldown;
            dragon->playAnimation("walk", true);
        }
        else
        {
            dragonFlying = false;
            flightRemaining = 0.f;
            dragon->setPosition({
                dragon->getPosition().x,
                dragonData.spawnMapY * worldScale
            });
            breathCooldown = dragonData.breathCooldown;
            horizontalFireballTimer =
                dragonData.horizontalFireballInterval;
            dragon->playAnimation("idle", true);
        }
    }
}

void PastLevel3::updateGem()
{
}

void PastLevel3::startBurning()
{
    if (burnRemaining <= 0.f)
    {
        burnDamageTimer = dragonData.burnDamageInterval;
    }
    burnRemaining = dragonData.burnDuration;
}

void PastLevel3::damagePlayer(int damage)
{
    if (!playerDefeated)
    {
        player.takeHazardDamage(damage);
    }
}

bool PastLevel3::isDragonVulnerable() const
{
    return dragon != nullptr &&
           (phase != 2 ||
            (!dragonFlying && dragonFlightHeight <= 0.f));
}

void PastLevel3::drawWorld()
{
    for (const FirePatch& patch : firePatches)
    {
        const float pulse = 0.9f +
            0.1f * std::sin(fogTimer * 13.f + patch.position.x * 0.025f);
        const float radius = patch.radius;
        sf::CircleShape glow(radius * 1.35f);
        glow.setOrigin({radius * 1.35f, radius * 1.35f});
        glow.setPosition(patch.position);
        glow.setFillColor(sf::Color(255, 74, 9, 55));
        window->draw(glow);

        sf::CircleShape base(radius * 0.62f);
        base.setOrigin({radius * 0.62f, radius * 0.62f});
        base.setScale({1.55f, 0.42f});
        base.setPosition({patch.position.x, patch.position.y + 3.f * worldScale});
        base.setFillColor(sf::Color(155, 38, 9, 205));
        base.setOutlineColor(sf::Color(255, 125, 22, 185));
        base.setOutlineThickness(2.f * worldScale);
        window->draw(base);

        for (int tongueIndex = 0; tongueIndex < 3; ++tongueIndex)
        {
            const float index = static_cast<float>(tongueIndex);
            const float sway =
                std::sin(fogTimer * 15.f + index * 2.1f) *
                radius * 0.12f;
            const float xOffset = (index - 1.f) * radius * 0.48f;
            const float height =
                radius * (0.72f + 0.22f * pulse - index * 0.035f);
            const float width = radius * (0.22f - index * 0.025f);
            const sf::Vector2f tongueBase(
                patch.position.x + xOffset,
                patch.position.y + 4.f * worldScale);
            drawFlameTongue(
                *window,
                tongueBase,
                width,
                height,
                sway,
                sf::Color(255, 91 + tongueIndex * 12, 12, 230));
            if (tongueIndex == 1)
            {
                drawFlameTongue(
                    *window,
                    tongueBase,
                    width * 0.48f,
                    height * 0.65f,
                    sway * 0.45f,
                    sf::Color(255, 214, 75, 235));
            }
        }
    }

    if (dragon != nullptr && dragonFlightHeight > 0.f)
    {
        const float radius = 44.f * worldScale;
        sf::CircleShape shadow(radius);
        shadow.setOrigin({radius, radius});
        shadow.setScale({1.8f, 0.45f});
        shadow.setPosition({
            dragon->getPosition().x,
            dragonData.spawnMapY * worldScale
        });
        shadow.setFillColor(sf::Color(30, 25, 30, 105));
        window->draw(shadow);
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

    drawDragonDeathEffects();
    
    if (landingImpactRemaining > 0.f)
    {
        const float progress =
            1.f - landingImpactRemaining / dragonData.landingImpactDuration;
        const float radius =
            dragonData.landingImpactRadius * worldScale * progress;
        sf::CircleShape landingShockwave(radius);
        landingShockwave.setOrigin({radius, radius});
        landingShockwave.setPosition(landingImpactPosition);
        landingShockwave.setFillColor(sf::Color::Transparent);
        landingShockwave.setOutlineColor(sf::Color(212, 196, 171, 190));
        landingShockwave.setOutlineThickness(4.f * worldScale);
        window->draw(landingShockwave);
    }
    for (const std::unique_ptr<Knight>& knight : knights)
    {
        knight->draw(*window);
    }

    for (const Bullet& bullet : playerBullets)
    {
        bullet.draw(*window);
    }
    for (const FireProjectile& projectile : fireProjectiles)
    {
        const float radius = projectile.radius;
        const float speed = std::sqrt(
            projectile.velocity.x * projectile.velocity.x +
            projectile.velocity.y * projectile.velocity.y);
        const sf::Vector2f trailDirection = speed > 0.f
            ? -projectile.velocity / speed
            : sf::Vector2f(0.f, -1.f);
        for (int trailIndex = 3; trailIndex > 0; --trailIndex)
        {
            const float trailScale =
                1.f - static_cast<float>(trailIndex) * 0.17f;
            const float trailRadius = radius * trailScale;
            sf::CircleShape trail(trailRadius);
            trail.setOrigin({trailRadius, trailRadius});
            trail.setPosition(
                projectile.position +
                trailDirection * radius *
                    static_cast<float>(trailIndex) * 0.78f);
            trail.setFillColor(sf::Color(
                255,
                91,
                16,
                static_cast<std::uint8_t>(75 + (3 - trailIndex) * 35)));
            window->draw(trail);
        }

        sf::CircleShape glow(radius * 1.65f);
        glow.setOrigin({radius * 1.65f, radius * 1.65f});
        glow.setPosition(projectile.position);
        glow.setFillColor(sf::Color(255, 61, 8, 105));
        window->draw(glow);

        sf::CircleShape fireball(radius);
        fireball.setOrigin({radius, radius});
        fireball.setPosition(projectile.position);
        fireball.setFillColor(sf::Color(255, 105, 18));
        fireball.setOutlineColor(sf::Color(255, 220, 92));
        fireball.setOutlineThickness(2.5f * worldScale);
        window->draw(fireball);

        const float coreRadius = radius * 0.48f;
        sf::CircleShape core(coreRadius);
        core.setOrigin({coreRadius, coreRadius});
        core.setPosition(
            projectile.position +
            sf::Vector2f(-radius * 0.16f, -radius * 0.16f));
        core.setFillColor(sf::Color(255, 238, 150));
        window->draw(core);
    }

    if (burnRemaining > 0.f)
    {
        const sf::Vector2f position = player.getPosition();
        const float pulse = std::sin(fogTimer * 18.f);
        const float radius = 36.f * worldScale;
        sf::CircleShape glow(radius);
        glow.setOrigin({radius, radius});
        glow.setPosition({position.x, position.y - 20.f * worldScale});
        glow.setFillColor(sf::Color(255, 70, 10, 78));
        window->draw(glow);
        for (int tongueIndex = 0; tongueIndex < 3; ++tongueIndex)
        {
            const float index = static_cast<float>(tongueIndex);
            const float width = (9.f + (2.f - index) * 2.f) * worldScale;
            const float height =
                (34.f + 10.f * std::sin(fogTimer * 17.f + index)) *
                worldScale;
            const sf::Vector2f base(
                position.x + (index - 1.f) * 16.f * worldScale,
                position.y + 4.f * worldScale);
            drawFlameTongue(
                *window,
                base,
                width,
                height,
                pulse * 3.f * worldScale,
                sf::Color(255, 105 + tongueIndex * 22, 15, 225));
            if (tongueIndex == 1)
            {
                drawFlameTongue(
                    *window,
                    base,
                    width * 0.45f,
                    height * 0.58f,
                    pulse * 1.5f * worldScale,
                    sf::Color(255, 224, 90, 235));
            }
        }
    }

    drawMagicGem();
    if (dragon != nullptr && !dragonDefeatCinematic)
    {
        drawDragonHealthBar();
        if (phase == 1 && stompWindupRemaining > 0.f)
        {
            sf::CircleShape warning(
                dragonData.stompRadius * worldScale);
            warning.setOrigin({
                dragonData.stompRadius * worldScale,
                dragonData.stompRadius * worldScale
            });
            warning.setPosition(stompTargetPosition);
            warning.setFillColor(sf::Color(210, 45, 37, 45));
            warning.setOutlineColor(sf::Color(255, 118, 76, 195));
            warning.setOutlineThickness(4.f * worldScale);
            window->draw(warning);
        }
        if (phase == 1 && stompImpactRemaining > 0.f)
        {
            const float progress =
                1.f - stompImpactRemaining /
                      dragonData.stompImpactDuration;
            const float radius = std::max(
                12.f * worldScale,
                dragonData.stompRadius * worldScale * progress);
            sf::CircleShape shockwave(radius);
            shockwave.setOrigin({radius, radius});
            shockwave.setPosition(stompImpactPosition);
            shockwave.setFillColor(sf::Color::Transparent);
            shockwave.setOutlineColor(sf::Color(255, 190, 75, 220));
            shockwave.setOutlineThickness(5.f * worldScale);
            window->draw(shockwave);
        }
        if (phase == 2 && !dragonFlying &&
            biteWindupRemaining > 0.f)
        {
            const float length = dragonData.biteRange * worldScale;
            const float direction = dragon->isFacingRight() ? 1.f : -1.f;
            sf::RectangleShape biteWarning({
                length,
                dragonData.biteTelegraphHeight * worldScale
            });
            biteWarning.setPosition({
                direction > 0.f
                    ? dragon->getPosition().x
                    : dragon->getPosition().x - length,
                dragon->getPosition().y -
                    dragonData.biteTelegraphOffsetY * worldScale
            });
            biteWarning.setFillColor(sf::Color(235, 47, 42, 55));
            biteWarning.setOutlineColor(sf::Color(255, 115, 64, 190));
            biteWarning.setOutlineThickness(3.f * worldScale);
            window->draw(biteWarning);
        }
        if (phase == 2 && biteImpactRemaining > 0.f)
        {
            const float radius = dragonData.biteImpactRadius * worldScale;
            sf::CircleShape biteImpact(radius);
            biteImpact.setOrigin({radius, radius});
            biteImpact.setPosition(biteImpactPosition);
            biteImpact.setFillColor(sf::Color(255, 98, 45, 110));
            biteImpact.setOutlineColor(sf::Color(255, 215, 120, 220));
            biteImpact.setOutlineThickness(3.f * worldScale);
            window->draw(biteImpact);
        }
        if (phase == 3 &&
            (breathWindupRemaining > 0.f || breathRemaining > 0.f))
        {
            const float direction = dragon->isFacingRight() ? 1.f : -1.f;
            const sf::Vector2f position = dragon->getPosition();
            const float worldLeft = worldBounds.position.x;
            const float worldRight =
                worldBounds.position.x + worldBounds.size.x;
            const sf::View& view = getCameraView();
            const float viewLeft = view.getCenter().x - view.getSize().x / 2.f;
            const float viewRight = view.getCenter().x + view.getSize().x / 2.f;
            const float fireStart = direction > 0.f ? position.x : worldLeft;
            const float fireEnd = direction > 0.f ? worldRight : position.x;
            const float visibleStart = std::max(fireStart, viewLeft);
            const float visibleEnd = std::min(fireEnd, viewRight);
            const bool active = breathRemaining > 0.f;
            if (visibleEnd > visibleStart)
            {
                const float beamHeight = (active ? 48.f : 12.f) * worldScale;
                const float beamCenterY = position.y - 25.f * worldScale;
                sf::RectangleShape glow({
                    visibleEnd - visibleStart,
                    beamHeight
                });
                glow.setPosition({
                    visibleStart,
                    beamCenterY - beamHeight / 2.f
                });
                glow.setFillColor(
                    active
                        ? sf::Color(255, 76, 11, 92)
                        : sf::Color(255, 200, 57, 55));
                glow.setOutlineColor(
                    active
                        ? sf::Color(255, 150, 33, 155)
                        : sf::Color(255, 227, 112, 145));
                glow.setOutlineThickness(2.f * worldScale);
                window->draw(glow);

                if (active)
                {
                    sf::RectangleShape core({
                        visibleEnd - visibleStart,
                        12.f * worldScale
                    });
                    core.setPosition({
                        visibleStart,
                        beamCenterY - 6.f * worldScale
                    });
                    core.setFillColor(sf::Color(255, 184, 39, 195));
                    window->draw(core);

                    const float step = 46.f * worldScale;
                    for (float x = visibleStart; x < visibleEnd; x += step)
                    {
                        const float flicker =
                            std::sin(fogTimer * 16.f + x * 0.025f);
                        const sf::Vector2f base(
                            x,
                            beamCenterY + 13.f * worldScale);
                        drawFlameTongue(
                            *window,
                            base,
                            14.f * worldScale,
                            (26.f + 9.f * flicker) * worldScale,
                            4.f * flicker * worldScale,
                            sf::Color(255, 99, 14, 220));
                        drawFlameTongue(
                            *window,
                            base,
                            6.f * worldScale,
                            (17.f + 5.f * flicker) * worldScale,
                            2.f * flicker * worldScale,
                            sf::Color(255, 224, 89, 235));
                    }
                }
            }
        }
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

    if (dragon != nullptr && !dragonDefeatCinematic && !gemAvailable && !gemCollected)
    {
        const sf::Vector2u size = window->getSize();
        const float left =
            (static_cast<float>(size.x) -
             GameConfig::PastLevel3::HealthBarWidth) * 0.5f;
        const float top = 38.f;
        sf::RectangleShape background({
            GameConfig::PastLevel3::HealthBarWidth,
            GameConfig::PastLevel3::HealthBarHeight
        });
        background.setPosition({left, top});
        background.setFillColor(
            GameConfig::PastLevel3::HealthBarBackground);
        background.setOutlineColor(sf::Color(218, 196, 224));
        background.setOutlineThickness(2.f);
        window->draw(background);

        const float healthRatio = static_cast<float>(dragon->getHp()) /
                                  static_cast<float>(
                                      dragonData.health);
        sf::RectangleShape health({
            GameConfig::PastLevel3::HealthBarWidth *
                std::clamp(healthRatio, 0.f, 1.f),
            GameConfig::PastLevel3::HealthBarHeight
        });
        health.setPosition({left, top});
        health.setFillColor(
            GameConfig::PastLevel3::DragonHealthBarColor);
        window->draw(health);

        for (int threshold = 1; threshold <= 2; ++threshold)
        {
            sf::RectangleShape divider({2.f, 22.f});
            divider.setPosition({
                left + GameConfig::PastLevel3::HealthBarWidth *
                           static_cast<float>(threshold) / 3.f,
                top - 2.f
            });
            divider.setFillColor(sf::Color(255, 238, 255));
            window->draw(divider);
        }
    }

    if (dragon != nullptr && !dragonDefeatCinematic && !gemAvailable && !gemCollected)
    {
        const sf::Vector2u size = window->getSize();
        const float indicatorWidth = 28.f;
        const float gap = 9.f;
        const float startX =
            (static_cast<float>(size.x) -
             (3.f * indicatorWidth + 2.f * gap)) * 0.5f;
        for (int index = 0; index < 3; ++index)
        {
            sf::RectangleShape marker({indicatorWidth, 6.f});
            marker.setPosition({
                startX + static_cast<float>(index) * (indicatorWidth + gap),
                64.f
            });
            marker.setFillColor(
                index + 1 == phase
                    ? sf::Color(198, 83, 223)
                    : sf::Color(92, 75, 96, 220));
            window->draw(marker);
        }
    }

    const sf::Vector2u winSize = window->getSize();
    const float winW = static_cast<float>(winSize.x);
    const float winH = static_cast<float>(winSize.y);

    if (dragonDefeatCinematic)
    {
        const float barH = std::min(58.f, winH * 0.065f);
        sf::RectangleShape topBar({winW, barH});
        topBar.setPosition({0.f, 0.f});
        topBar.setFillColor(sf::Color(8, 6, 12, 225));
        window->draw(topBar);

        sf::RectangleShape bottomBar({winW, barH});
        bottomBar.setPosition({0.f, winH - barH});
        bottomBar.setFillColor(sf::Color(8, 6, 12, 225));
        window->draw(bottomBar);
    }

    if (deathFlashAlpha > 0.5f)
    {
        sf::RectangleShape flash({winW, winH});
        flash.setFillColor(sf::Color(
            248,
            235,
            255,
            static_cast<std::uint8_t>(std::clamp(deathFlashAlpha, 0.f, 255.f))));
        window->draw(flash);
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

void PastLevel3::drawDragonHealthBar()
{
    const sf::Vector2f position = dragon->getPosition();
    const float width = 145.f * worldScale;
    const float height = 10.f * worldScale;
    sf::RectangleShape background({width, height});
    background.setPosition({
        position.x - width * 0.5f,
        position.y - 180.f * worldScale
    });
    background.setFillColor(sf::Color(35, 25, 32, 220));
    window->draw(background);

    sf::RectangleShape health({
        width * static_cast<float>(dragon->getHp()) /
            static_cast<float>(dragonData.health),
        height
    });
    health.setPosition(background.getPosition());
    health.setFillColor(GameConfig::PastLevel3::DragonHealthBarColor);
    window->draw(health);
}

void PastLevel3::drawMagicGem() const
{
}

void PastLevel3::startDragonDefeatCinematic()
{
    if (dragon == nullptr)
    {
        return;
    }

    dragonDefeatCinematic = true;
    dragonDefeatTimer = 0.f;
    dragonDefeatBurstTick = 0.f;
    deathFlashAlpha = 0.f;
    dragonDeathBursts.clear();

    dragonDeathPosition = {
        dragon->getPosition().x,
        dragonData.spawnMapY * worldScale
    };

    // Limpia peligros y caballeros para que el jugador no reciba dano durante la escena
    fireProjectiles.clear();
    firePatches.clear();
    playerBullets.clear();
    knights.clear();
    burnRemaining = 0.f;
    stompWindupRemaining = 0.f;
    biteWindupRemaining = 0.f;
    breathWindupRemaining = 0.f;
    breathRemaining = 0.f;
    dragonFlying = false;

    if (dragon->hasAnimationClip("die"))
    {
        dragon->playAnimation("die", true);
    }
    else
    {
        dragon->playAnimation("idle", true);
    }
}

void PastLevel3::updateDragonDefeatCinematic(float deltaTime)
{
    constexpr float TotalDuration = 2.25f;
    constexpr float CollapseDuration = 0.45f;
    constexpr float BurstInterval = 0.22f;

    dragonDefeatTimer += deltaTime;
    dragonDefeatBurstTick -= deltaTime;

    if (dragon != nullptr)
    {
        // Si el dragon murio volando, desplomarlo al suelo con onda de impacto
        if (dragonFlightHeight > 0.f)
        {
            const float dropSpeed =
                (dragonData.flightAltitudeMapY * worldScale) / CollapseDuration;
            dragonFlightHeight = std::max(0.f, dragonFlightHeight - dropSpeed * deltaTime);
            if (dragonFlightHeight <= 0.f)
            {
                landingImpactRemaining = dragonData.landingImpactDuration;
                landingImpactPosition = dragonDeathPosition;
            }
        }

        const float progress = std::clamp(dragonDefeatTimer / TotalDuration, 0.f, 1.f);
        const float tremor =
            std::sin(dragonDefeatTimer * 58.f) * 11.f * worldScale * (1.f - progress * 0.45f);
        const float currentY = dragonDeathPosition.y - dragonFlightHeight;

        dragon->setPosition({dragonDeathPosition.x + tremor, currentY});
        dragon->update(deltaTime);

        if (dragonDefeatBurstTick <= 0.f)
        {
            dragonDefeatBurstTick = BurstInterval;
            const float seed = dragonDefeatTimer * 19.3f;
            const sf::Vector2f offset{
                std::cos(seed) * 62.f * worldScale,
                -70.f * worldScale + std::sin(seed * 1.7f) * 44.f * worldScale
            };
            const bool arcane = (static_cast<int>(dragonDefeatTimer * 5.f) % 2) == 0;
            dragonDeathBursts.append(DragonDeathBurst{
                sf::Vector2f{dragonDeathPosition.x, currentY} + offset,
                0.f,
                0.48f,
                (76.f + 28.f * progress) * worldScale,
                arcane ? sf::Color(185, 72, 240) : sf::Color(255, 115, 32),
                arcane ? sf::Color(240, 225, 255) : sf::Color(255, 240, 170)
            });
        }

        // Destello acumulativo en los ultimos 0.65 s antes de desintegrarse
        if (dragonDefeatTimer >= TotalDuration - 0.65f)
        {
            const float flashT = std::clamp(
                (dragonDefeatTimer - (TotalDuration - 0.65f)) / 0.65f,
                0.f,
                1.f);
            deathFlashAlpha = flashT * 240.f;
        }
    }

    if (dragonDefeatTimer >= TotalDuration)
    {
        // Explosion final al desaparecer el dragon
        for (int i = 0; i < 3; ++i)
        {
            const float angle = static_cast<float>(i) * 2.094395f;
            dragonDeathBursts.append(DragonDeathBurst{
                {
                    dragonDeathPosition.x + std::cos(angle) * 28.f * worldScale,
                    dragonDeathPosition.y - 55.f * worldScale +
                        std::sin(angle) * 20.f * worldScale
                },
                0.f,
                0.62f,
                (115.f + static_cast<float>(i) * 22.f) * worldScale,
                sf::Color(195, 105, 255),
                sf::Color(255, 250, 255)
            });
        }

        dragon.reset();
        dragonDefeatCinematic = false;
        deathFlashAlpha = 245.f;
        gemAvailable = true;

        // Asegura que el fragmento caiga siempre dentro de la zona caminable
        const float marginX = 95.f * worldScale;
        const sf::Vector2f gemPos{
            std::clamp(
                dragonDeathPosition.x,
                worldBounds.position.x + marginX,
                worldBounds.position.x + worldBounds.size.x - marginX),
            std::clamp(
                dragonDeathPosition.y,
                GameConfig::PastLevel3::WalkableMinimumMapY * worldScale,
                GameConfig::PastLevel3::WalkableMaximumMapY * worldScale)
        };

        spawnEraGemFragment(
            LevelEra::Past,
            gemPos,
            std::max(dragonData.gemPickupRadius, GameConfig::Gem::PickupRadius) * worldScale,
            [this]()
            {
                gemCollected = true;
                player.addCoins(dragonData.rewardCoins);
                if (game != nullptr)
                {
                    game->addAccumulatedCoins(dragonData.rewardCoins);
                }
                if (activeEncounterIndex >= 0)
                {
                    completeEncounter(activeEncounterIndex);
                    activeEncounterIndex = -1;
                }
                levelCompleted = true;
            });
    }
}

void PastLevel3::updateDragonDeathEffects(float deltaTime)
{
    if (!dragonDefeatCinematic && deathFlashAlpha > 0.f)
    {
        deathFlashAlpha = std::max(0.f, deathFlashAlpha - deltaTime * 290.f);
    }

    for (std::size_t i = 0; i < dragonDeathBursts.size();)
    {
        dragonDeathBursts[i].timer += deltaTime;
        if (dragonDeathBursts[i].timer >= dragonDeathBursts[i].duration)
        {
            dragonDeathBursts.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }
}

void PastLevel3::drawDragonDeathEffects()
{
    // Nucleo de energia creciendo en el pecho del dragon antes de disolverse
    if (dragonDefeatCinematic && dragon != nullptr && dragonDefeatTimer > 1.25f)
    {
        const float chargeT = std::clamp((dragonDefeatTimer - 1.25f) / 1.0f, 0.f, 1.f);
        const sf::Vector2f corePos{
            dragon->getPosition().x,
            dragon->getPosition().y - 68.f * worldScale
        };

        for (int i = 0; i < 6; ++i)
        {
            const float deg = dragonDefeatTimer * 140.f + static_cast<float>(i) * 60.f;
            const float rayLen = (65.f + 150.f * chargeT) * worldScale;
            sf::RectangleShape ray({(6.f + 6.f * chargeT) * worldScale, rayLen});
            ray.setOrigin({ray.getSize().x * 0.5f, rayLen * 0.5f});
            ray.setPosition(corePos);
            ray.setRotation(sf::degrees(deg));
            ray.setFillColor(sf::Color(
                245, 220, 255, static_cast<std::uint8_t>(90.f + 145.f * chargeT)));
            window->draw(ray);
        }

        const float coreR = (18.f + 64.f * chargeT) * worldScale;
        sf::CircleShape core(coreR);
        core.setOrigin({coreR, coreR});
        core.setPosition(corePos);
        core.setFillColor(sf::Color(
            245, 230, 255, static_cast<std::uint8_t>(140.f + 115.f * chargeT)));
        window->draw(core);
    }

    for (std::size_t i = 0; i < dragonDeathBursts.size(); ++i)
    {
        const DragonDeathBurst& burst = dragonDeathBursts[i];
        const float p = std::clamp(burst.timer / burst.duration, 0.f, 1.f);
        const float radius = burst.maxRadius * (0.25f + 0.75f * p);
        const auto alpha = static_cast<std::uint8_t>((1.f - p) * 225.f);

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(burst.position);
        outer.setFillColor(sf::Color(
            burst.outerColor.r, burst.outerColor.g, burst.outerColor.b, alpha));
        window->draw(outer);

        const float innerR = radius * 0.52f;
        sf::CircleShape inner(innerR);
        inner.setOrigin({innerR, innerR});
        inner.setPosition(burst.position);
        inner.setFillColor(sf::Color(
            burst.coreColor.r, burst.coreColor.g, burst.coreColor.b, alpha));
        window->draw(inner);
    }
}