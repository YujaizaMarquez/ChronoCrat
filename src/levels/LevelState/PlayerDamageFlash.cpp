#include "include/levels/LevelState/PlayerDamageFlash.hpp"

#include <algorithm>
#include <cstdint>

namespace
{
constexpr float FlashDuration = 0.22f;
constexpr std::uint8_t MaximumAlpha = 110;
}

void PlayerDamageFlash::update(
    float deltaTime,
    int previousHealth,
    int currentHealth,
    const sf::Color& color)
{
    if (currentHealth < previousHealth)
    {
        remainingTime = FlashDuration;
        this->color = color;
    }

    remainingTime = std::max(
        0.f,
        remainingTime - std::max(0.f, deltaTime));
}

void PlayerDamageFlash::draw(sf::RenderTarget& target) const
{
    if (remainingTime <= 0.f)
    {
        return;
    }

    const sf::Vector2u windowSize = target.getSize();
    const auto alpha = static_cast<std::uint8_t>(
        (remainingTime / FlashDuration) * MaximumAlpha);
    sf::RectangleShape flash({
        static_cast<float>(windowSize.x),
        static_cast<float>(windowSize.y)
    });
    flash.setFillColor(sf::Color(color.r, color.g, color.b, alpha));
    target.draw(flash);
}
