#pragma once

#include <SFML/Graphics.hpp>

#include <functional>

class IrisTransition
{
public:
    void start(
        const sf::Vector2f& screenCenter,
        std::function<void()> onMidpoint,
        float closeDuration,
        float openDuration);
    bool isActive() const;
    bool isClosing() const;
    void update(float deltaTime, sf::Vector2u windowSize);
    void draw(sf::RenderTarget& target) const;

private:
    enum class Phase
    {
        Inactive,
        Closing,
        Opening
    };

    Phase phase = Phase::Inactive;
    float progress = 0.f;
    float closeDuration = 0.45f;
    float openDuration = 0.45f;
    sf::Vector2f center{0.f, 0.f};
    std::function<void()> onMidpoint;
};
