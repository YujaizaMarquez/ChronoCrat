#include "include/levels/Level_future/GiantWorm.hpp"

#include "include/GameConfig.hpp"
#include "include/Player.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

GiantWorm::GiantWorm(
    const sf::Vector2f& wormPosition,
    float initialCycleTime,
    float scale)
    : position(wormPosition),
      cycleTime(initialCycleTime),
      worldScale(scale)
{
}

const sf::Vector2f& GiantWorm::getPosition() const
{
    return position;
}

bool GiantWorm::update(
    float deltaTime,
    Player& player,
    bool canDamagePlayer)
{
    const float fullCycle =
        GameConfig::FutureLevel2::WormHiddenDuration +
        GameConfig::FutureLevel2::WormWarningDuration +
        GameConfig::FutureLevel2::WormEmergeDuration +
        GameConfig::FutureLevel2::WormHoldDuration +
        GameConfig::FutureLevel2::WormRetractDuration;
    cycleTime = std::fmod(cycleTime + deltaTime, fullCycle);
    playerDamageTimer = std::max(0.f, playerDamageTimer - deltaTime);

    if (!canDamagePlayer ||
        getExtension() < 0.22f ||
        playerDamageTimer > 0.f)
    {
        return false;
    }

    const float hitHalfWidth =
        GameConfig::FutureLevel2::WormHitHalfWidthMap * worldScale;
    const float hitHalfDepth =
        GameConfig::FutureLevel2::WormHitHalfDepthMap * worldScale;
    const sf::Vector2f difference = player.getPosition() - position;
    if (std::abs(difference.x) > hitHalfWidth ||
        std::abs(difference.y) > hitHalfDepth)
    {
        return false;
    }

    const int previousHealth = player.getHp();
    player.takeHazardDamage(GameConfig::FutureLevel2::WormPlayerDamage);
    playerDamageTimer = GameConfig::FutureLevel2::WormDamageCooldown;
    return player.getHp() < previousHealth;
}

void GiantWorm::drawBurrow(sf::RenderWindow& window) const
{
    const float burrowRadiusX =
        GameConfig::FutureLevel2::WormBurrowRadiusXMap * worldScale;
    const float burrowRadiusY =
        GameConfig::FutureLevel2::WormBurrowRadiusYMap * worldScale;
    const float warningStart = GameConfig::FutureLevel2::WormHiddenDuration;
    const float emergeStart =
        warningStart + GameConfig::FutureLevel2::WormWarningDuration;

    if (cycleTime < warningStart || cycleTime >= emergeStart)
    {
        return;
    }

    const float warningProgress =
        (cycleTime - warningStart) /
        GameConfig::FutureLevel2::WormWarningDuration;

    sf::CircleShape rumble(
        burrowRadiusX * (0.88f + 0.12f * warningProgress));
    rumble.setOrigin({rumble.getRadius(), rumble.getRadius()});
    rumble.setScale({1.f, burrowRadiusY / burrowRadiusX});
    rumble.setPosition(position);
    rumble.setFillColor(sf::Color(
        48,
        24,
        12,
        static_cast<std::uint8_t>(65.f + 95.f * warningProgress)));
    window.draw(rumble);

    for (int pebbleIndex = -4; pebbleIndex <= 4; ++pebbleIndex)
    {
        const float phase =
            cycleTime * 24.f + static_cast<float>(pebbleIndex) * 1.15f;
        const float offsetX =
            static_cast<float>(pebbleIndex) * burrowRadiusX * 0.20f +
            std::sin(phase) * 5.f * worldScale;
        const float jumpY =
            std::abs(std::sin(phase)) *
            (18.f + 16.f * warningProgress) * worldScale;
        const float pebbleRadius =
            (4.5f + (pebbleIndex % 2 == 0 ? 2.5f : 0.f)) * worldScale;

        sf::CircleShape pebble(pebbleRadius);
        pebble.setOrigin({pebbleRadius, pebbleRadius});
        pebble.setPosition({
            position.x + offsetX,
            position.y - jumpY
        });
        pebble.setFillColor(sf::Color(92, 50, 26, 225));
        window.draw(pebble);
    }
}

void GiantWorm::draw(sf::RenderWindow& window) const
{
    const float extension = getExtension();
    if (extension <= 0.02f)
    {
        return;
    }

    const float baseRadius =
        GameConfig::FutureLevel2::WormBodyRadiusMap * worldScale;
    const float currentHeight =
        GameConfig::FutureLevel2::WormMaxHeightMap * worldScale * extension;
    constexpr int SegmentCount = 10;

    float tipX = position.x;
    float tipY = position.y - currentHeight;

    for (int segmentIndex = 0; segmentIndex < SegmentCount; ++segmentIndex)
    {
        const float fraction =
            static_cast<float>(segmentIndex) /
            static_cast<float>(SegmentCount - 1);
        const float sway =
            std::sin(cycleTime * 7.5f + fraction * 3.4f) *
            (9.f * worldScale) * fraction * extension;
        const float segmentX = position.x + sway;
        const float segmentY = position.y - currentHeight * fraction;
        const float segmentRadiusX = baseRadius * (1.06f - 0.16f * fraction);
        const float segmentRadiusY = segmentRadiusX * 0.50f;

        if (segmentIndex == SegmentCount - 1)
        {
            tipX = segmentX;
            tipY = segmentY;
        }

        for (int side : {-1, 1})
        {
            sf::ConvexShape spine(3);
            spine.setPoint(0, {0.f, -segmentRadiusY * 0.48f});
            spine.setPoint(
                1,
                {static_cast<float>(side) * segmentRadiusX * 0.45f,
                 -segmentRadiusY * 0.08f});
            spine.setPoint(2, {0.f, segmentRadiusY * 0.42f});
            spine.setPosition({
                segmentX + static_cast<float>(side) * segmentRadiusX * 0.80f,
                segmentY
            });
            spine.setFillColor(sf::Color(46, 22, 13));
            window.draw(spine);
        }

        sf::CircleShape segment(segmentRadiusX);
        segment.setOrigin({segmentRadiusX, segmentRadiusX});
        segment.setScale({1.f, segmentRadiusY / segmentRadiusX});
        segment.setPosition({segmentX, segmentY});
        segment.setFillColor(
            segmentIndex % 2 == 0
                ? sf::Color(68, 34, 20)
                : sf::Color(96, 48, 26));
        segment.setOutlineThickness(2.5f);
        segment.setOutlineColor(sf::Color(30, 14, 8));
        window.draw(segment);

        const float plateRadius = segmentRadiusX * 0.48f;
        sf::CircleShape plate(plateRadius);
        plate.setOrigin({plateRadius, plateRadius});
        plate.setScale({1.f, 0.42f});
        plate.setPosition({
            segmentX,
            segmentY - segmentRadiusY * 0.16f
        });
        plate.setFillColor(sf::Color(124, 68, 38, 195));
        window.draw(plate);
    }

    const float headRadius = baseRadius * 0.86f;
    const float bite = 0.5f + 0.5f * std::sin(cycleTime * 14.f);

    sf::CircleShape maw(headRadius * 0.62f);
    maw.setOrigin({headRadius * 0.62f, headRadius * 0.62f});
    maw.setScale({1.f, 0.68f});
    maw.setPosition({tipX, tipY - headRadius * 0.28f});
    maw.setFillColor(sf::Color(22, 9, 9));
    window.draw(maw);

    for (int side : {-1, 1})
    {
        const float floatSide = static_cast<float>(side);
        const float spread = (0.34f + 0.24f * bite) * headRadius;
        sf::ConvexShape fang(3);
        fang.setPoint(0, {0.f, 0.f});
        fang.setPoint(
            1,
            {floatSide * headRadius * 0.50f, -headRadius * 0.18f});
        fang.setPoint(
            2,
            {floatSide * headRadius * 0.16f, -headRadius * 0.88f});
        fang.setPosition({
            tipX + floatSide * spread * 0.55f,
            tipY - headRadius * 0.22f
        });
        fang.setFillColor(sf::Color(228, 214, 182));
        fang.setOutlineThickness(2.f);
        fang.setOutlineColor(sf::Color(55, 28, 16));
        window.draw(fang);
    }

    const float lipRadiusX =
        GameConfig::FutureLevel2::WormBurrowRadiusXMap *
        worldScale * 0.92f;
    const float lipRadiusY =
        GameConfig::FutureLevel2::WormBurrowRadiusYMap *
        worldScale * 0.45f;
    sf::CircleShape frontLip(lipRadiusX);
    frontLip.setOrigin({lipRadiusX, lipRadiusX});
    frontLip.setScale({1.f, lipRadiusY / lipRadiusX});
    frontLip.setPosition({
        position.x,
        position.y + lipRadiusY * 0.85f
    });
    frontLip.setFillColor(sf::Color(74, 43, 25, 195));
    window.draw(frontLip);
}

float GiantWorm::getExtension() const
{
    const float warningEnd =
        GameConfig::FutureLevel2::WormHiddenDuration +
        GameConfig::FutureLevel2::WormWarningDuration;
    const float emergenceEnd =
        warningEnd + GameConfig::FutureLevel2::WormEmergeDuration;
    const float holdEnd =
        emergenceEnd + GameConfig::FutureLevel2::WormHoldDuration;
    if (cycleTime < warningEnd)
    {
        return 0.f;
    }
    if (cycleTime < emergenceEnd)
    {
        const float progress = std::clamp(
            (cycleTime - warningEnd) /
                GameConfig::FutureLevel2::WormEmergeDuration,
            0.f,
            1.f);
        const float inverseProgress = 1.f - progress;
        return 1.f - inverseProgress * inverseProgress * inverseProgress;
    }
    if (cycleTime < holdEnd)
    {
        return 1.f;
    }

    const float progress = std::clamp(
        (cycleTime - holdEnd) /
            GameConfig::FutureLevel2::WormRetractDuration,
        0.f,
        1.f);
    return std::max(0.f, 1.f - progress * progress);
}
