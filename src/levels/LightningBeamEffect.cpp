#include "include/LightningBeamEffect.hpp"

#include "include/GameConfig.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace LightningBeamEffect
{
float distanceToSegment(
    const sf::Vector2f& point,
    const sf::Vector2f& start,
    const sf::Vector2f& end)
{
    const sf::Vector2f segment = end - start;
    const float lengthSquared =
        segment.x * segment.x + segment.y * segment.y;
    if (lengthSquared <= 0.0001f)
    {
        const sf::Vector2f offset = point - start;
        return std::sqrt(offset.x * offset.x + offset.y * offset.y);
    }

    const sf::Vector2f fromStart = point - start;
    const float projection = std::clamp(
        (fromStart.x * segment.x + fromStart.y * segment.y) / lengthSquared,
        0.f,
        1.f);
    const sf::Vector2f closest = start + segment * projection;
    const sf::Vector2f offset = point - closest;
    return std::sqrt(offset.x * offset.x + offset.y * offset.y);
}

void draw(
    sf::RenderWindow& window,
    const sf::Vector2f& start,
    const sf::Vector2f& end,
    float timer,
    float warningDuration,
    float activeDuration,
    const sf::Color& color,
    float visualTimer)
{
    if (timer < 0.f)
    {
        return;
    }

    const sf::Vector2f difference = end - start;
    const float length =
        std::sqrt(difference.x * difference.x + difference.y * difference.y);
    const float angleDegrees =
        std::atan2(difference.y, difference.x) * 180.f / 3.14159265f;

    if (timer < warningDuration)
    {
        const float blink = 0.5f + 0.5f * std::sin(timer * 34.f);
        const float warningHeight = 5.f + blink * 4.f;
        sf::RectangleShape warning({length, warningHeight});
        warning.setOrigin({0.f, warningHeight * 0.5f});
        warning.setPosition(start);
        warning.setRotation(sf::degrees(angleDegrees));
        warning.setFillColor(sf::Color(
            color.r,
            color.g,
            color.b,
            static_cast<std::uint8_t>(95.f + blink * 120.f)));
        window.draw(warning);
        return;
    }

    const float activeProgress = std::clamp(
        (timer - warningDuration) / activeDuration,
        0.f,
        1.f);
    const auto alpha =
        static_cast<std::uint8_t>((1.f - activeProgress) * 240.f);
    const float outerHeight =
        GameConfig::FinalBoss::BeamHalfWidth * 2.f *
        (1.f - 0.35f * activeProgress);

    sf::RectangleShape outer({length, outerHeight});
    outer.setOrigin({0.f, outerHeight * 0.5f});
    outer.setPosition(start);
    outer.setRotation(sf::degrees(angleDegrees));
    outer.setFillColor(sf::Color(color.r, color.g, color.b, alpha));
    window.draw(outer);

    constexpr int SegmentCount = 12;
    const sf::Vector2f perpendicular{
        -difference.y / std::max(1.f, length),
        difference.x / std::max(1.f, length)
    };
    sf::Vector2f previous = start;
    for (int segment = 1; segment <= SegmentCount; ++segment)
    {
        const float fraction =
            static_cast<float>(segment) / static_cast<float>(SegmentCount);
        const float jitter = segment == SegmentCount
            ? 0.f
            : std::sin(
                  visualTimer * 48.f +
                  static_cast<float>(segment) * 2.3f) * 16.f;
        const sf::Vector2f next =
            start + difference * fraction + perpendicular * jitter;
        const sf::Vector2f segmentVector = next - previous;
        const float segmentLength =
            std::sqrt(segmentVector.x * segmentVector.x +
                      segmentVector.y * segmentVector.y);
        const float segmentAngle =
            std::atan2(segmentVector.y, segmentVector.x) *
            180.f / 3.14159265f;

        sf::RectangleShape bolt({segmentLength + 2.f, 7.f});
        bolt.setOrigin({0.f, 3.5f});
        bolt.setPosition(previous);
        bolt.setRotation(sf::degrees(segmentAngle));
        bolt.setFillColor(sf::Color(245, 252, 255, alpha));
        window.draw(bolt);
        previous = next;
    }
}
}
