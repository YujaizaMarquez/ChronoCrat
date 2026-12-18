#include "include/levels/Level_present/potions/PotionHudRenderer.hpp"

#include <cstdint>

void PotionHudRenderer::draw(
    sf::RenderWindow& window,
    int grayPotionCount,
    int orangePotionCount)
{
    const float panelWidth = 210.f;
    const float panelHeight = 58.f;
    const float panelX = 20.f;
    const float panelY = 145.f;

    sf::RectangleShape panel({panelWidth, panelHeight});
    panel.setPosition({panelX, panelY});
    panel.setFillColor(sf::Color(20, 24, 32, 210));
    panel.setOutlineColor(sf::Color(185, 195, 205));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    const auto drawPotionIcon =
        [&window](const sf::Vector2f& position,
                  const sf::Color& color,
                  bool available)
    {
        sf::CircleShape icon(12.f);
        icon.setOrigin({12.f, 12.f});
        icon.setPosition(position);
        icon.setFillColor(
            available ? color : sf::Color(65, 65, 70, 180));
        icon.setOutlineThickness(2.f);
        icon.setOutlineColor(
            available ? sf::Color::White : sf::Color(95, 95, 100));
        window.draw(icon);
    };

    const float iconY = panelY + panelHeight * 0.5f;
    drawPotionIcon(
        {panelX + 32.f, iconY},
        sf::Color(135, 145, 150),
        grayPotionCount > 0);
    drawPotionIcon(
        {panelX + 82.f, iconY},
        sf::Color(255, 120, 35),
        orangePotionCount > 0);

    const auto drawCount =
        [&window](float x, float y, int count)
    {
        constexpr bool segments[2][7] = {
            {true, true, true, true, true, true, false},
            {false, true, true, false, false, false, false}
        };
        const int digit = count > 0 ? 1 : 0;
        const auto drawSegment =
            [&window, x, y](bool enabled,
                            float offsetX,
                            float offsetY,
                            float width,
                            float height)
        {
            if (!enabled)
            {
                return;
            }
            sf::RectangleShape segment({width, height});
            segment.setPosition({x + offsetX, y + offsetY});
            segment.setFillColor(sf::Color::White);
            window.draw(segment);
        };

        drawSegment(segments[digit][0], 3.f, 0.f, 7.f, 2.f);
        drawSegment(segments[digit][1], 10.f, 2.f, 2.f, 7.f);
        drawSegment(segments[digit][2], 10.f, 11.f, 2.f, 7.f);
        drawSegment(segments[digit][3], 3.f, 18.f, 7.f, 2.f);
        drawSegment(segments[digit][4], 0.f, 11.f, 2.f, 7.f);
        drawSegment(segments[digit][5], 0.f, 2.f, 2.f, 7.f);
        drawSegment(segments[digit][6], 3.f, 9.f, 7.f, 2.f);
    };

    drawCount(panelX + 48.f, panelY + 20.f, grayPotionCount);
    drawCount(panelX + 98.f, panelY + 20.f, orangePotionCount);

    sf::RectangleShape keyBadge({54.f, 30.f});
    keyBadge.setPosition({panelX + 132.f, panelY + 14.f});
    keyBadge.setFillColor(sf::Color(45, 52, 66));
    keyBadge.setOutlineColor(sf::Color(255, 220, 95));
    keyBadge.setOutlineThickness(2.f);
    window.draw(keyBadge);

    static constexpr std::uint8_t gGlyph[7] = {
        0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E
    };
    constexpr float pixelSize = 2.5f;
    sf::RectangleShape gPixel({pixelSize, pixelSize});
    gPixel.setFillColor(sf::Color(255, 220, 95));
    for (int row = 0; row < 7; ++row)
    {
        for (int col = 0; col < 5; ++col)
        {
            if ((gGlyph[row] & (1 << (4 - col))) != 0)
            {
                gPixel.setPosition({
                    panelX + 144.f + static_cast<float>(col) * pixelSize,
                    panelY + 20.f + static_cast<float>(row) * pixelSize
                });
                window.draw(gPixel);
            }
        }
    }
}
