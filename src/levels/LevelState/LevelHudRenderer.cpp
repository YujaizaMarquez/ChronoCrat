#include "include/levels/LevelState/LevelHudRenderer.hpp"

#include <string>

void LevelHudRenderer::drawAmountNotice(
    sf::RenderWindow& window,
    std::uint64_t amount,
    const sf::Vector2f& position,
    const sf::Color& color) const
{
    static constexpr bool segments[10][7] = {
        {true, true, true, true, true, true, false},
        {false, true, true, false, false, false, false},
        {true, true, false, true, true, false, true},
        {true, true, true, true, false, false, true},
        {false, true, true, false, false, true, true},
        {true, false, true, true, false, true, true},
        {true, false, true, true, true, true, true},
        {true, true, true, false, false, false, false},
        {true, true, true, true, true, true, true},
        {true, true, true, true, false, true, true}
    };
    constexpr float pixel = 2.f;
    const auto drawBlock = [&window, &color](
                               const sf::Vector2f& blockPosition,
                               const sf::Vector2f& size)
    {
        sf::RectangleShape block(size);
        block.setPosition(blockPosition);
        block.setFillColor(color);
        window.draw(block);
    };

    const std::string amountText = std::to_string(amount);
    const float contentWidth =
        8.f + static_cast<float>(amountText.size()) * 14.f;
    const sf::Vector2f panelPosition(
        position.x - contentWidth * pixel * 0.5f,
        position.y - 42.f);
    sf::RectangleShape panel({
        contentWidth * pixel,
        15.f * pixel
    });
    panel.setPosition(panelPosition);
    panel.setFillColor(sf::Color(20, 24, 30, 210));
    panel.setOutlineColor(sf::Color(color.r, color.g, color.b, 230));
    panel.setOutlineThickness(1.f);
    window.draw(panel);

    const float plusX = panelPosition.x + 5.f;
    const float digitY = panelPosition.y + 4.f;
    drawBlock({plusX, panelPosition.y + 12.f}, {6.f, pixel});
    drawBlock({plusX + 2.f, panelPosition.y + 10.f}, {pixel, 6.f});

    float digitX = panelPosition.x + 18.f;
    for (const char digitChar : amountText)
    {
        const bool* enabled = segments[digitChar - '0'];
        if (enabled[0]) drawBlock({digitX + 2.f, digitY}, {7.f, pixel});
        if (enabled[1]) drawBlock({digitX + 9.f, digitY + 2.f}, {pixel, 6.f});
        if (enabled[2]) drawBlock({digitX + 9.f, digitY + 10.f}, {pixel, 6.f});
        if (enabled[3]) drawBlock({digitX + 2.f, digitY + 16.f}, {7.f, pixel});
        if (enabled[4]) drawBlock({digitX, digitY + 10.f}, {pixel, 6.f});
        if (enabled[5]) drawBlock({digitX, digitY + 2.f}, {pixel, 6.f});
        if (enabled[6]) drawBlock({digitX + 2.f, digitY + 8.f}, {7.f, pixel});
        digitX += 14.f;
    }
}

void LevelHudRenderer::drawCoinCounter(
    sf::RenderWindow& window,
    std::uint64_t accumulatedCoins) const
{
    const std::string count = std::to_string(accumulatedCoins);
    const float panelWidth =
        52.f + static_cast<float>(count.size()) * 14.f;
    const sf::Vector2f panelPosition(20.f, 94.f);

    sf::RectangleShape panel({panelWidth, 40.f});
    panel.setPosition(panelPosition);
    panel.setFillColor(sf::Color(22, 25, 30, 225));
    panel.setOutlineColor(sf::Color(180, 145, 55, 230));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    sf::CircleShape coinIcon(9.f);
    coinIcon.setOrigin({9.f, 9.f});
    coinIcon.setPosition({
        panelPosition.x + 19.f,
        panelPosition.y + 20.f
    });
    coinIcon.setFillColor(sf::Color(245, 194, 55));
    coinIcon.setOutlineColor(sf::Color(255, 230, 120));
    coinIcon.setOutlineThickness(2.f);
    window.draw(coinIcon);

    static constexpr bool segments[10][7] = {
        {true, true, true, true, true, true, false},
        {false, true, true, false, false, false, false},
        {true, true, false, true, true, false, true},
        {true, true, true, true, false, false, true},
        {false, true, true, false, false, true, true},
        {true, false, true, true, false, true, true},
        {true, false, true, true, true, true, true},
        {true, true, true, false, false, false, false},
        {true, true, true, true, true, true, true},
        {true, true, true, true, false, true, true}
    };
    const auto drawSegment = [&window, &panelPosition](
                                 float x,
                                 float y,
                                 float width,
                                 float height)
    {
        sf::RectangleShape segment({width, height});
        segment.setPosition({
            panelPosition.x + x,
            panelPosition.y + y
        });
        segment.setFillColor(sf::Color(255, 226, 115));
        window.draw(segment);
    };

    float digitX = panelPosition.x + 36.f;
    for (const char digitChar : count)
    {
        const int digit = digitChar - '0';
        const bool* enabled = segments[digit];
        if (enabled[0]) drawSegment(digitX + 2.f, 10.f, 7.f, 2.f);
        if (enabled[1]) drawSegment(digitX + 9.f, 12.f, 2.f, 6.f);
        if (enabled[2]) drawSegment(digitX + 9.f, 22.f, 2.f, 6.f);
        if (enabled[3]) drawSegment(digitX + 2.f, 28.f, 7.f, 2.f);
        if (enabled[4]) drawSegment(digitX, 22.f, 2.f, 6.f);
        if (enabled[5]) drawSegment(digitX, 12.f, 2.f, 6.f);
        if (enabled[6]) drawSegment(digitX + 2.f, 20.f, 7.f, 2.f);
        digitX += 14.f;
    }
}
