#include "include/managers/CombatHudRenderer.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>
#include <cctype>

void CombatHudRenderer::drawPanel(
    sf::RenderWindow& window,
    const sf::Vector2f& position,
    const sf::Vector2f& size,
    const sf::Color& fillColor,
    const sf::Color& outlineColor,
    float outlineThickness)
{
    sf::RectangleShape panel(size);
    panel.setPosition(position);
    panel.setFillColor(fillColor);
    panel.setOutlineColor(outlineColor);
    panel.setOutlineThickness(outlineThickness);
    window.draw(panel);
}

void CombatHudRenderer::drawPixelText(
    sf::RenderWindow& window,
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color)
{
    const auto getGlyph = [](char character) -> const char*
    {
        switch (static_cast<char>(
            std::toupper(static_cast<unsigned char>(character))))
        {
            case 'A': return "0111010001111111000110001";
            case 'B': return "1111010001111101000111110";
            case 'C': return "0111110000100001000001111";
            case 'D': return "1111010001100011000111110";
            case 'E': return "1111110000111101000011111";
            case 'G': return "0111110000101111000101110";
            case 'H': return "1000110001111111000110001";
            case 'I': return "1111100100001000010011111";
            case 'L': return "1000010000100001000011111";
            case 'M': return "1000111011101011000110001";
            case 'N': return "1000111001101011001110001";
            case 'O': return "0111010001100011000101110";
            case 'P': return "1111010001111101000010000";
            case 'Q': return "0111010001101011001001101";
            case 'R': return "1111010001111101010010011";
            case 'S': return "0111110000011100000111110";
            case 'T': return "1111100100001000010000100";
            case 'U': return "1000110001100011000101110";
            case 'V': return "1000110001100010101000100";
            case 'X': return "1000101010001000101010001";
            case '0': return "0111010011101011100101110";
            case '1': return "0010001100001000010001110";
            case '2': return "0111010001001100100011111";
            case '3': return "1111000001011100000111110";
            case '4': return "1001010010111110001000010";
            case '5': return "1111110000111100000111110";
            case '6': return "0111010000111101000101110";
            case '7': return "1111100001000100010000100";
            case '8': return "0111010001011101000101110";
            case '9': return "0111010001011110000101110";
            default:  return "0000000000000000000000000";
        }
    };

    const float characterAdvance = 6.f * pixelSize;
    const float totalWidth = text.empty()
        ? 0.f
        : static_cast<float>(text.size()) * characterAdvance - pixelSize;
    const float startX = center.x - totalWidth * 0.5f;
    const float startY = center.y - 2.5f * pixelSize;

    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t index = 0; index < text.size(); ++index)
    {
        const char* glyph = getGlyph(text[index]);
        for (int row = 0; row < 5; ++row)
        {
            for (int column = 0; column < 5; ++column)
            {
                if (glyph[row * 5 + column] == '1')
                {
                    pixel.setPosition({
                        startX + static_cast<float>(index) * characterAdvance +
                            static_cast<float>(column) * pixelSize,
                        startY + static_cast<float>(row) * pixelSize
                    });
                    window.draw(pixel);
                }
            }
        }
    }
}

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
    const float fraction = maximumHealth > 0
        ? static_cast<float>(health) / static_cast<float>(maximumHealth)
        : 0.f;
    drawHealthBar(
        window,
        position,
        size,
        fraction,
        backgroundColor,
        healthColor,
        outlineColor,
        outlineThickness);
}

void CombatHudRenderer::drawHealthBar(
    sf::RenderWindow& window,
    const sf::Vector2f& position,
    const sf::Vector2f& size,
    float healthFraction,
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

    const float fraction = std::clamp(healthFraction, 0.f, 1.f);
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

void CombatHudRenderer::drawBleedIndicator(
    sf::RenderWindow& window,
    float remainingFraction)
{
    const sf::Vector2f position{138.f, 58.f};
    const sf::Vector2f size{102.f, 16.f};

    sf::RectangleShape background(size);
    background.setPosition(position);
    background.setFillColor(sf::Color(35, 15, 28, 225));
    background.setOutlineThickness(1.5f);
    background.setOutlineColor(sf::Color(220, 60, 140));
    window.draw(background);

    sf::RectangleShape fill({
        size.x * std::clamp(remainingFraction, 0.f, 1.f),
        size.y
    });
    fill.setPosition(position);
    fill.setFillColor(sf::Color(215, 40, 125));
    window.draw(fill);
}
