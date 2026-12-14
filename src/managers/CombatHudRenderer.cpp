#include "include/managers/CombatHudRenderer.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>

void CombatHudRenderer::drawPlayerHealthBar(
    sf::RenderWindow& window,
    int health,
    int maximumHealth,
    const sf::Color& backgroundColor,
    const sf::Color& healthColor,
    const sf::Color& outlineColor,
    float outlineThickness)
{
    drawHealthBar(
        window,
        {
            GameConfig::CombatHud::PlayerHealthBarX,
            GameConfig::CombatHud::PlayerHealthBarY
        },
        {
            GameConfig::CombatHud::PlayerHealthBarWidth,
            GameConfig::CombatHud::PlayerHealthBarHeight
        },
        health,
        maximumHealth,
        backgroundColor,
        healthColor,
        outlineColor,
        outlineThickness);
}

void CombatHudRenderer::drawHealthBar(
    sf::RenderWindow& window,
    const sf::Vector2f& position,
    const sf::Vector2f& size,
    int health,
    int maximumHealth,
    const sf::Color& backgroundColor,
    const sf::Color& healthColor,
    const sf::Color& outlineColor,
    float outlineThickness)
{
    sf::RectangleShape background(size);
    background.setPosition(position);
    background.setFillColor(backgroundColor);
    background.setOutlineColor(outlineColor);
    background.setOutlineThickness(outlineThickness);
    window.draw(background);

    const float fraction = maximumHealth > 0
        ? std::clamp(
              static_cast<float>(health) /
                  static_cast<float>(maximumHealth),
              0.f,
              1.f)
        : 0.f;
    sf::RectangleShape fill({size.x * fraction, size.y});
    fill.setPosition(position);
    fill.setFillColor(healthColor);
    window.draw(fill);
}

void CombatHudRenderer::drawAmmoCounter(sf::RenderWindow& window, int ammo)
{
    sf::RectangleShape panel({
        GameConfig::CombatHud::AmmoPanelWidth,
        GameConfig::CombatHud::AmmoPanelHeight
    });
    panel.setPosition({
        GameConfig::CombatHud::AmmoPanelX,
        GameConfig::CombatHud::AmmoPanelY
    });
    panel.setFillColor(GameConfig::CombatHud::AmmoPanelColor);
    window.draw(panel);

    sf::RectangleShape bulletBody({
        GameConfig::CombatHud::AmmoIconBodyWidth,
        GameConfig::CombatHud::AmmoIconBodyHeight
    });
    bulletBody.setPosition({
        GameConfig::CombatHud::AmmoIconBodyX,
        GameConfig::CombatHud::AmmoIconBodyY
    });
    bulletBody.setFillColor(GameConfig::CombatHud::AmmoIconColor);
    window.draw(bulletBody);

    sf::CircleShape bulletTip(GameConfig::CombatHud::AmmoIconTipRadius);
    bulletTip.setOrigin({
        GameConfig::CombatHud::AmmoIconTipRadius,
        GameConfig::CombatHud::AmmoIconTipRadius
    });
    bulletTip.setPosition({
        GameConfig::CombatHud::AmmoIconTipX,
        GameConfig::CombatHud::AmmoIconTipY
    });
    bulletTip.setFillColor(GameConfig::CombatHud::AmmoIconColor);
    window.draw(bulletTip);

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
    const auto drawDigit = [&window](
                               int digit,
                               const sf::Vector2f& position)
    {
        const auto drawSegment = [&window, &position](
                                     bool enabled,
                                     const GameConfig::Rect& segment)
        {
            if (!enabled)
            {
                return;
            }

            sf::RectangleShape shape({segment.width, segment.height});
            shape.setPosition({
                position.x + segment.x,
                position.y + segment.y
            });
            shape.setFillColor(GameConfig::CombatHud::AmmoDigitColor);
            window.draw(shape);
        };

        drawSegment(segments[digit][0], GameConfig::CombatHud::AmmoSegmentTop);
        drawSegment(
            segments[digit][1],
            GameConfig::CombatHud::AmmoSegmentUpperRight);
        drawSegment(
            segments[digit][2],
            GameConfig::CombatHud::AmmoSegmentLowerRight);
        drawSegment(segments[digit][3], GameConfig::CombatHud::AmmoSegmentBottom);
        drawSegment(
            segments[digit][4],
            GameConfig::CombatHud::AmmoSegmentLowerLeft);
        drawSegment(
            segments[digit][5],
            GameConfig::CombatHud::AmmoSegmentUpperLeft);
        drawSegment(segments[digit][6], GameConfig::CombatHud::AmmoSegmentMiddle);
    };

    const int clampedAmmo = std::clamp(ammo, 0, 99);
    drawDigit(
        clampedAmmo / 10,
        {GameConfig::CombatHud::AmmoFirstDigitX, GameConfig::CombatHud::AmmoDigitY});
    drawDigit(
        clampedAmmo % 10,
        {GameConfig::CombatHud::AmmoSecondDigitX, GameConfig::CombatHud::AmmoDigitY});
}
