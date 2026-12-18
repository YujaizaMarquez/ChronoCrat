#include "include/transitions/IrisTransition.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

void IrisTransition::start(
    const sf::Vector2f& screenCenter,
    std::function<void()> onMidpointAction,
    float closingDuration,
    float openingDuration)
{
    if (phase != Phase::Inactive)
    {
        return;
    }

    phase = Phase::Closing;
    progress = 0.f;
    closeDuration = std::max(0.05f, closingDuration);
    openDuration = std::max(0.05f, openingDuration);
    center = screenCenter;
    onMidpoint = std::move(onMidpointAction);
}

bool IrisTransition::isActive() const
{
    return phase != Phase::Inactive;
}

bool IrisTransition::isClosing() const
{
    return phase == Phase::Closing;
}

void IrisTransition::update(float deltaTime, sf::Vector2u windowSize)
{
    if (phase == Phase::Inactive)
    {
        return;
    }

    // Prevents a slow frame after loading assets from skipping the closed phase.
    const float dt = std::min(deltaTime, 0.05f);

    if (phase == Phase::Closing)
    {
        progress += dt / closeDuration;
        if (progress >= 1.f)
        {
            progress = 0.f;
            phase = Phase::Opening;
            center = {
                static_cast<float>(windowSize.x) * 0.5f,
                static_cast<float>(windowSize.y) * 0.5f
            };

            auto action = std::move(onMidpoint);
            onMidpoint = nullptr;
            if (action)
            {
                action();
            }
        }
    }
    else if (phase == Phase::Opening)
    {
        progress += dt / openDuration;
        if (progress >= 1.f)
        {
            phase = Phase::Inactive;
            progress = 0.f;
        }
    }
}

void IrisTransition::draw(sf::RenderTarget& target) const
{
    if (phase == Phase::Inactive)
    {
        return;
    }

    target.setView(target.getDefaultView());
    const sf::Vector2u windowSize = target.getSize();
    const float windowWidth = static_cast<float>(windowSize.x);
    const float windowHeight = static_cast<float>(windowSize.y);

    const float dx = std::max(center.x, windowWidth - center.x);
    const float dy = std::max(center.y, windowHeight - center.y);
    const float maxRadius = std::hypot(dx, dy) + 24.f;

    const float t = std::clamp(progress, 0.f, 1.f);
    const float eased = t * t * (3.f - 2.f * t);
    const float holeRadius =
        phase == Phase::Closing
            ? maxRadius * (1.f - eased)
            : maxRadius * eased;

    if (holeRadius <= 1.f)
    {
        sf::RectangleShape blackout({windowWidth, windowHeight});
        blackout.setFillColor(sf::Color::Black);
        target.draw(blackout);
        return;
    }

    constexpr std::size_t segments = 64;
    constexpr float twoPi = 6.28318530718f;
    const float outerRadius = maxRadius + 64.f;

    sf::VertexArray mask(
        sf::PrimitiveType::TriangleStrip,
        (segments + 1) * 2);
    for (std::size_t i = 0; i <= segments; ++i)
    {
        const float angle =
            twoPi * static_cast<float>(i) / static_cast<float>(segments);
        const float cosA = std::cos(angle);
        const float sinA = std::sin(angle);

        const std::size_t index = i * 2;
        mask[index].position = {
            center.x + cosA * holeRadius,
            center.y + sinA * holeRadius
        };
        mask[index].color = sf::Color::Black;

        mask[index + 1].position = {
            center.x + cosA * outerRadius,
            center.y + sinA * outerRadius
        };
        mask[index + 1].color = sf::Color::Black;
    }

    target.draw(mask);
}
