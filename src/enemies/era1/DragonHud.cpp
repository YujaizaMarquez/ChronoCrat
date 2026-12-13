#include "include/enemies/era1/Dragon.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>
#include <cstdint>

void Dragon::drawWorldHealthBar(sf::RenderWindow& window) const
{
    if (defeatCinematic || gemAvailable)
    {
        return;
    }

    const sf::Vector2f position = getPosition();
    const float width = 145.f * worldScale;
    const float height = 10.f * worldScale;
    sf::RectangleShape background({width, height});
    background.setPosition({
        position.x - width * 0.5f,
        position.y - 180.f * worldScale
    });
    background.setFillColor(sf::Color(35, 25, 32, 220));
    window.draw(background);

    sf::RectangleShape health({
        width * static_cast<float>(getHp()) /
            static_cast<float>(data.health),
        height
    });
    health.setPosition(background.getPosition());
    health.setFillColor(
        GameConfig::PastLevel3::DragonHealthBarColor);
    window.draw(health);
}

void Dragon::drawHud(
    sf::RenderWindow& window,
    const sf::Vector2u& windowSize) const
{
    if (defeatCinematic)
    {
        const float width = static_cast<float>(windowSize.x);
        const float height = static_cast<float>(windowSize.y);
        const float barHeight =
            std::min(58.f, height * 0.065f);
        sf::RectangleShape topBar({width, barHeight});
        topBar.setPosition({0.f, 0.f});
        topBar.setFillColor(sf::Color(8, 6, 12, 225));
        window.draw(topBar);

        sf::RectangleShape bottomBar({width, barHeight});
        bottomBar.setPosition({0.f, height - barHeight});
        bottomBar.setFillColor(sf::Color(8, 6, 12, 225));
        window.draw(bottomBar);
    }

    if (deathFlashAlpha > 0.5f)
    {
        const float width = static_cast<float>(windowSize.x);
        const float height = static_cast<float>(windowSize.y);
        sf::RectangleShape flash({width, height});
        flash.setFillColor(sf::Color(
            248,
            235,
            255,
            static_cast<std::uint8_t>(
                std::clamp(deathFlashAlpha, 0.f, 255.f))));
        window.draw(flash);
    }

    if (defeatCinematic || gemAvailable)
    {
        return;
    }

    const float left =
        (static_cast<float>(windowSize.x) -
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
    window.draw(background);

    const float healthRatio =
        static_cast<float>(getHp()) /
        static_cast<float>(data.health);
    sf::RectangleShape health({
        GameConfig::PastLevel3::HealthBarWidth *
            std::clamp(healthRatio, 0.f, 1.f),
        GameConfig::PastLevel3::HealthBarHeight
    });
    health.setPosition({left, top});
    health.setFillColor(
        GameConfig::PastLevel3::DragonHealthBarColor);
    window.draw(health);

    for (int threshold = 1; threshold <= 2; ++threshold)
    {
        sf::RectangleShape divider({2.f, 22.f});
        divider.setPosition({
            left +
                GameConfig::PastLevel3::HealthBarWidth *
                    static_cast<float>(threshold) / 3.f,
            top - 2.f
        });
        divider.setFillColor(sf::Color(255, 238, 255));
        window.draw(divider);
    }

    const float indicatorWidth = 28.f;
    const float gap = 9.f;
    const float startX =
        (static_cast<float>(windowSize.x) -
         (3.f * indicatorWidth + 2.f * gap)) * 0.5f;
    for (int index = 0; index < 3; ++index)
    {
        sf::RectangleShape marker({indicatorWidth, 6.f});
        marker.setPosition({
            startX +
                static_cast<float>(index) *
                    (indicatorWidth + gap),
            64.f
        });
        marker.setFillColor(
            index + 1 == phase
                ? sf::Color(198, 83, 223)
                : sf::Color(92, 75, 96, 220));
        window.draw(marker);
    }
}
