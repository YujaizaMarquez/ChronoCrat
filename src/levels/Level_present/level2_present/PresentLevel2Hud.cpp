#include "include/levels/Level_present/level2_present/PresentLevel2Hud.hpp"

#include "include/GameConfig.hpp"
#include "include/managers/CombatHudRenderer.hpp"

#include <string>

void PresentLevel2Hud::draw(
    sf::RenderWindow& window,
    const Data& data)
{
    CombatHudRenderer::drawPlayerHealthBar(
        window,
        data.playerHealth,
        data.playerMaximumHealth,
        sf::Color(22, 24, 30, 220),
        sf::Color(70, 210, 110),
        sf::Color(180, 185, 195, 180),
        2.f);

    drawResources(window, data);
    drawTargetHealth(window, data);
}

void PresentLevel2Hud::drawResources(
    sf::RenderWindow& window,
    const Data& data)
{
    if (data.ammo.has_value())
    {
        CombatHudRenderer::drawAmmoCounter(window, *data.ammo);
    }

    const sf::Vector2f panelPosition{
        GameConfig::CombatHud::AmmoPanelX,
        GameConfig::CombatHud::AmmoPanelY +
            GameConfig::CombatHud::AmmoPanelHeight + 6.f
    };
    CombatHudRenderer::drawPanel(
        window,
        panelPosition,
        {
            GameConfig::CombatHud::AmmoPanelWidth,
            GameConfig::CombatHud::AmmoPanelHeight
        },
        GameConfig::CombatHud::AmmoPanelColor);

    CombatHudRenderer::drawPixelText(
        window,
        "G BOMBAS " + std::to_string(data.carriedBombs),
        {
            panelPosition.x + GameConfig::CombatHud::AmmoPanelWidth * 0.5f,
            panelPosition.y + GameConfig::CombatHud::AmmoPanelHeight * 0.5f
        },
        1.5f,
        GameConfig::CombatHud::AmmoDigitColor);
}

void PresentLevel2Hud::drawTargetHealth(
    sf::RenderWindow& window,
    const Data& data)
{
    const sf::Vector2u windowSize = window.getSize();
    const sf::Vector2f healthBarSize{
        GameConfig::CombatHud::PlayerHealthBarWidth,
        GameConfig::CombatHud::PlayerHealthBarHeight
    };
    const sf::Vector2f healthBarPosition{
        static_cast<float>(windowSize.x) -
            GameConfig::CombatHud::PlayerHealthBarX - healthBarSize.x,
        GameConfig::CombatHud::PlayerHealthBarY
    };

    if (data.bossEscaping)
    {
        const float centerX = static_cast<float>(windowSize.x) * 0.5f;
        CombatHudRenderer::drawPanel(
            window,
            {centerX - 270.f, 47.f},
            {540.f, 62.f},
            sf::Color(20, 14, 18, 225),
            sf::Color(255, 195, 65),
            3.f);

        CombatHudRenderer::drawPixelText(
            window,
            "MADURO LOGRO ESCAPAR",
            {centerX, 78.f},
            3.2f,
            sf::Color(255, 215, 95));
        return;
    }

    float nextHealthBarY = healthBarPosition.y;
    const auto drawHealth = [&window, &healthBarPosition, &healthBarSize,
                             &nextHealthBarY](
                                const Health& health,
                                const sf::Color& healthColor,
                                const char* label,
                                const sf::Color& labelColor)
    {
        const sf::Vector2f position{
            healthBarPosition.x,
            nextHealthBarY
        };
        CombatHudRenderer::drawHealthBar(
            window,
            position,
            healthBarSize,
            health.current,
            health.maximum,
            sf::Color(22, 24, 30, 220),
            healthColor,
            sf::Color(180, 185, 195, 180),
            2.f);
        CombatHudRenderer::drawPixelText(
            window,
            label,
            {
                position.x + healthBarSize.x * 0.5f,
                position.y + healthBarSize.y + 11.f
            },
            2.f,
            labelColor);
        nextHealthBarY += healthBarSize.y + 22.f;
    };

    if (data.boss.has_value())
    {
        drawHealth(
            *data.boss,
            data.bossShieldActive
                ? sf::Color(90, 155, 235)
                : sf::Color(225, 55, 65),
            data.bossShieldActive ? "ESCUDO ACTIVO" : "EXPUESTO",
            data.bossShieldActive
                ? sf::Color(145, 215, 255)
                : sf::Color(255, 115, 115));
    }

    if (data.primaryTank.has_value())
    {
        drawHealth(
            *data.primaryTank,
            sf::Color(230, 95, 45),
            "TANQUE",
            sf::Color(255, 185, 95));
    }

    if (data.extraTank.has_value())
    {
        drawHealth(
            *data.extraTank,
            sf::Color(230, 95, 45),
            "TANQUE 2",
            sf::Color(255, 185, 95));
    }
}
