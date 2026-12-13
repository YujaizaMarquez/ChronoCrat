#include "include/enemies/era1/Dragon.hpp"
#include "include/GameConfig.hpp"
#include "include/json.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <stdexcept>

namespace
{
float distanceSquared(
    const sf::Vector2f& first,
    const sf::Vector2f& second)
{
    const sf::Vector2f difference = first - second;
    return difference.x * difference.x +
           difference.y * difference.y;
}
}

DragonEncounterData Dragon::loadData(const std::string& jsonPath)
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

Dragon::Dragon(
    const DragonEncounterData& data,
    float worldScale,
    const sf::FloatRect& worldBounds)
    : Enemy(),
      data(data),
      worldScale(worldScale),
      worldBounds(worldBounds)
{
    if (!loadFromJson(data.jsonPath))
    {
        throw std::runtime_error(
            "No se pudo cargar el JSON del dragon medieval");
    }

    groundY = std::clamp(
        data.spawnMapY * worldScale,
        GameConfig::PastLevel3::WalkableMinimumMapY * worldScale,
        GameConfig::PastLevel3::WalkableMaximumMapY * worldScale);
    setPosition({
        data.spawnMapX * worldScale,
        groundY
    });
    setMaxHp(data.health);
    setHp(data.health);
    setIsBoss(true);
    setVisualScale(data.visualScale);

    stompTargetPosition = getPosition();
    fallingFireballTimer = data.fallingFireballInterval;
    biteTimer = data.biteCooldown;
    breathCooldown = data.breathCooldown;
    horizontalFireballTimer = data.horizontalFireballInterval;
}

void Dragon::moveTowardsPlayer(
    float deltaTime,
    float preferredDistance,
    const Player& player)
{
    const float dt = std::max(0.f, deltaTime);
    sf::Vector2f position = getPosition();
    const sf::Vector2f playerPosition = player.getPosition();
    const float differenceX = playerPosition.x - position.x;
    setFacingRight(differenceX >= 0.f);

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

    const float absoluteX = std::abs(differenceX);
    if (absoluteX > preferredDistance)
    {
        const float direction = differenceX > 0.f ? 1.f : -1.f;
        const float moveX = std::min(
            absoluteX - preferredDistance,
            data.chaseSpeed * worldScale * dt);
        position.x = std::clamp(
            position.x + direction * moveX,
            minimumX,
            maximumX);
    }

    const float targetY = std::clamp(
        playerPosition.y,
        minimumY,
        maximumY);
    const float differenceY = targetY - groundY;
    const float maxMoveY =
        data.chaseSpeed * 0.75f * worldScale * dt;
    if (std::abs(differenceY) <= maxMoveY)
    {
        groundY = targetY;
    }
    else
    {
        groundY += (differenceY > 0.f ? 1.f : -1.f) * maxMoveY;
    }
    groundY = std::clamp(groundY, minimumY, maximumY);
    position.y = groundY - flightHeight;
    setPosition(position);
}

void Dragon::updatePhaseThresholds()
{
    if (getHp() <= 0)
    {
        setHp(0);
        startDefeatCinematic();
        return;
    }

    const float healthFraction =
        static_cast<float>(getHp()) /
        static_cast<float>(data.health);
    if (phase == 1 &&
        healthFraction <= data.phaseTwoHealthFraction)
    {
        beginPhase(2);
    }
    else if (phase == 2 &&
             healthFraction <= data.phaseThreeHealthFraction)
    {
        beginPhase(3);
    }
}

void Dragon::beginPhase(int nextPhase)
{
    phase = nextPhase;
    stompWindupRemaining = 0.f;
    biteWindupRemaining = 0.f;
    flightHeight = 0.f;
    landingImpactRemaining = 0.f;
    breathRemaining = 0.f;
    breathWindupRemaining = 0.f;

    if (phase == 2)
    {
        flying = true;
        flightRemaining = data.flightDuration;
        fallingFireballTimer = data.fallingFireballInterval;
        landingRemaining = 0.f;
        biteTimer = data.biteCooldown;
        playAnimation("fly", true);
    }
    else
    {
        flying = false;
        flightRemaining = 0.f;
        groundY = data.spawnMapY * worldScale;
        setPosition({
            getPosition().x,
            groundY
        });
        breathCooldown = data.breathCooldown;
        horizontalFireballTimer =
            data.horizontalFireballInterval;
        playAnimation("idle", true);
    }
}

void Dragon::updateFireEffects(float deltaTime, Player& player)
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
                data.fireballImpactRadius * worldScale,
                data.firePatchDuration,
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
            damagePlayer(player, projectile.damage);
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
            damagePlayer(player, data.fallingFireballDamage);
            startBurning();
            patch.damageTimer = data.firePatchDamageInterval;
        }
        ++index;
    }
}

void Dragon::startBurning()
{
    if (burnRemaining <= 0.f)
    {
        burnDamageTimer = data.burnDamageInterval;
    }
    burnRemaining = data.burnDuration;
}

void Dragon::damagePlayer(Player& player, int damage)
{
    if (!player.isDead())
    {
        player.takeHazardDamage(damage);
    }
}

bool Dragon::isVulnerable() const
{
    return !gemAvailable &&
           (phase != 2 || (!flying && flightHeight <= 0.f));
}

void Dragon::startDefeatCinematic()
{
    defeatCinematic = true;
    defeatTimer = 0.f;
    defeatBurstTick = 0.f;
    deathFlashAlpha = 0.f;
    deathBursts.clear();

    defeatPosition = {
        getPosition().x,
        data.spawnMapY * worldScale
    };

    fireProjectiles.clear();
    firePatches.clear();
    burnRemaining = 0.f;
    stompWindupRemaining = 0.f;
    biteWindupRemaining = 0.f;
    breathWindupRemaining = 0.f;
    breathRemaining = 0.f;
    flying = false;

    if (hasAnimationClip("die"))
    {
        playAnimation("die", true);
    }
    else
    {
        playAnimation("idle", true);
    }
}

void Dragon::updateDefeatCinematic(float deltaTime)
{
    constexpr float TotalDuration = 2.25f;
    constexpr float CollapseDuration = 0.45f;
    constexpr float BurstInterval = 0.22f;

    defeatTimer += deltaTime;
    defeatBurstTick -= deltaTime;

    if (flightHeight > 0.f)
    {
        const float dropSpeed =
            (data.flightAltitudeMapY * worldScale) / CollapseDuration;
        flightHeight = std::max(0.f, flightHeight - dropSpeed * deltaTime);
        if (flightHeight <= 0.f)
        {
            landingImpactRemaining = data.landingImpactDuration;
            landingImpactPosition = defeatPosition;
        }
    }

    const float progress =
        std::clamp(defeatTimer / TotalDuration, 0.f, 1.f);
    const float tremor =
        std::sin(defeatTimer * 58.f) * 11.f * worldScale *
        (1.f - progress * 0.45f);
    const float currentY = defeatPosition.y - flightHeight;
    setPosition({defeatPosition.x + tremor, currentY});
    Enemy::update(deltaTime);

    if (defeatBurstTick <= 0.f)
    {
        defeatBurstTick = BurstInterval;
        const float seed = defeatTimer * 19.3f;
        const sf::Vector2f offset{
            std::cos(seed) * 62.f * worldScale,
            -70.f * worldScale +
                std::sin(seed * 1.7f) * 44.f * worldScale
        };
        const bool arcane =
            (static_cast<int>(defeatTimer * 5.f) % 2) == 0;
        deathBursts.push_back({
            sf::Vector2f{defeatPosition.x, currentY} + offset,
            0.f,
            0.48f,
            (76.f + 28.f * progress) * worldScale,
            arcane ? sf::Color(185, 72, 240) : sf::Color(255, 115, 32),
            arcane ? sf::Color(240, 225, 255) : sf::Color(255, 240, 170)
        });
    }

    if (defeatTimer >= TotalDuration - 0.65f)
    {
        const float flashT = std::clamp(
            (defeatTimer - (TotalDuration - 0.65f)) / 0.65f,
            0.f,
            1.f);
        deathFlashAlpha = flashT * 240.f;
    }

    if (defeatTimer >= TotalDuration)
    {
        for (int index = 0; index < 3; ++index)
        {
            const float angle =
                static_cast<float>(index) * 2.094395f;
            deathBursts.push_back({
                {
                    defeatPosition.x +
                        std::cos(angle) * 28.f * worldScale,
                    defeatPosition.y - 55.f * worldScale +
                        std::sin(angle) * 20.f * worldScale
                },
                0.f,
                0.62f,
                (115.f + static_cast<float>(index) * 22.f) * worldScale,
                sf::Color(195, 105, 255),
                sf::Color(255, 250, 255)
            });
        }

        defeatCinematic = false;
        defeatFinished = true;
        gemAvailable = true;
        deathFlashAlpha = 245.f;
    }
}

void Dragon::updateDeathEffects(float deltaTime)
{
    if (!defeatCinematic && deathFlashAlpha > 0.f)
    {
        deathFlashAlpha =
            std::max(0.f, deathFlashAlpha - deltaTime * 290.f);
    }

    for (std::size_t index = 0; index < deathBursts.size();)
    {
        deathBursts[index].timer += deltaTime;
        if (deathBursts[index].timer >=
            deathBursts[index].duration)
        {
            deathBursts.erase(deathBursts.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void Dragon::draw(sf::RenderWindow& window)
{
    if (gemAvailable)
    {
        return;
    }
    Enemy::draw(window);
}

bool Dragon::isDefeatCinematicActive() const
{
    return defeatCinematic;
}

bool Dragon::consumeDefeatFinished()
{
    if (!defeatFinished)
    {
        return false;
    }
    defeatFinished = false;
    return true;
}

const sf::Vector2f& Dragon::getDefeatPosition() const
{
    return defeatPosition;
}

unsigned int Dragon::getRewardCoins() const
{
    return data.rewardCoins;
}

float Dragon::getGemPickupRadius() const
{
    return data.gemPickupRadius;
}

