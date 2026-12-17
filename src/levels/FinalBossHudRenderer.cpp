#include "include/levels/FinalBossHudRenderer.hpp"

#include "include/GameConfig.hpp"
#include "include/managers/CombatHudRenderer.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string>

namespace
{
const std::uint8_t* getGlyph5x7(char rawChar)
{
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t D0[7] = {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
    static constexpr std::uint8_t D1[7] = {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t D2[7] = {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t D3[7] = {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t D5[7] = {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E};
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t C[7] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t G[7] = {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t J[7] = {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
    static constexpr std::uint8_t L[7] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t M[7] = {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t N[7] = {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t O[7] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t P[7] = {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t R[7] = {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
    static constexpr std::uint8_t S[7] = {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t T[7] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t U[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t V[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04};
    static constexpr std::uint8_t X[7] = {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11};
    static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    static constexpr std::uint8_t COLON[7] = {0x00, 0x04, 0x00, 0x00, 0x00, 0x04, 0x00};
    static constexpr std::uint8_t DOT[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    static constexpr std::uint8_t MINUS[7] = {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

    switch (c)
    {
        case '0': return D0; case '1': return D1; case '2': return D2;
        case '3': return D3; case '5': return D5;
        case 'A': return A; case 'B': return B; case 'C': return C;
        case 'D': return D; case 'E': return E; case 'F': return F;
        case 'G': return G; case 'I': return I; case 'J': return J;
        case 'L': return L; case 'M': return M; case 'N': return N;
        case 'O': return O; case 'P': return P; case 'R': return R;
        case 'S': return S; case 'T': return T; case 'U': return U;
        case 'V': return V; case 'X': return X;
        case '/': return SLASH; case ':': return COLON;
        case '.': return DOT; case '-': return MINUS;
        default: return SPACE;
    }
}

void drawPixelText(
    sf::RenderWindow& window,
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color)
{
    if (text.empty())
    {
        return;
    }

    const float characterAdvance = 6.f * pixelSize;
    const float totalWidth =
        static_cast<float>(text.size()) * characterAdvance - pixelSize;
    const float totalHeight = 7.f * pixelSize;
    const sf::Vector2f topLeft{
        center.x - totalWidth * 0.5f,
        center.y - totalHeight * 0.5f
    };

    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t index = 0; index < text.size(); ++index)
    {
        const std::uint8_t* glyph = getGlyph5x7(text[index]);
        const float characterX =
            topLeft.x + static_cast<float>(index) * characterAdvance;

        for (int row = 0; row < 7; ++row)
        {
            for (int column = 0; column < 5; ++column)
            {
                if ((glyph[row] & (1 << (4 - column))) != 0)
                {
                    pixel.setPosition({
                        characterX + static_cast<float>(column) * pixelSize,
                        topLeft.y + static_cast<float>(row) * pixelSize
                    });
                    window.draw(pixel);
                }
            }
        }
    }
}
}

void FinalBossHudRenderer::drawBossHud(
    sf::RenderWindow& window,
    const FinalBoss& boss,
    float introTimeRemaining)
{
    const sf::Vector2u windowSize = window.getSize();
    const float windowWidth = static_cast<float>(windowSize.x);
    const float barWidth = std::clamp(windowWidth * 0.50f, 420.f, 680.f);
    const float barHeight = 22.f;
    const float barX = (windowWidth - barWidth) * 0.5f;
    const float barY = 46.f;

    float healthFraction = boss.getMaxHp() > 0
        ? std::clamp(
              static_cast<float>(boss.getHp()) /
                  static_cast<float>(boss.getMaxHp()),
              0.f,
              1.f)
        : 0.f;
    float shieldFraction = boss.getMaxShieldHp() > 0
        ? std::clamp(
              static_cast<float>(boss.getShieldHp()) /
                  static_cast<float>(boss.getMaxShieldHp()),
              0.f,
              1.f)
        : 0.f;

    if (introTimeRemaining > 0.f)
    {
        const float introProgress =
            1.f - (introTimeRemaining / GameConfig::FinalBoss::IntroDuration);
        const float fillFactor = std::clamp(introProgress * 1.4f, 0.f, 1.f);
        healthFraction *= fillFactor;
        shieldFraction *= fillFactor;
    }

    const int phase = boss.getPhase();
    const sf::Color barColor = phase == 1
        ? sf::Color(245, 165, 45)
        : (phase == 2
               ? sf::Color(65, 220, 120)
               : sf::Color(230, 55, 145));

    CombatHudRenderer::drawHealthBar(
        window,
        {barX, barY},
        {barWidth, barHeight},
        healthFraction,
        sf::Color(18, 20, 30, 230),
        barColor,
        boss.isStunned() ? sf::Color(255, 225, 80) : barColor,
        2.5f);

    if (shieldFraction > 0.f)
    {
        CombatHudRenderer::drawHealthBar(
            window,
            {barX, barY + barHeight + 6.f},
            {barWidth, 10.f},
            shieldFraction,
            sf::Color(15, 28, 42, 220),
            sf::Color(70, 220, 255),
            sf::Color(115, 235, 255),
            1.5f);
    }

    const std::string phaseLabel = phase == 1
        ? " // FASE 1: PASADO"
        : (phase == 2
               ? " // FASE 2: PRESENTE"
               : " // FASE 3: COLAPSO");
    drawPixelText(
        window,
        std::string(GameConfig::FinalBoss::BossName) + phaseLabel,
        {windowWidth * 0.5f, barY - 18.f},
        2.1f,
        barColor);

    if (introTimeRemaining > 0.f)
    {
        const float bannerCenterY = static_cast<float>(windowSize.y) * 0.22f;
        CombatHudRenderer::drawPanel(
            window,
            {windowWidth * 0.5f - 250.f, bannerCenterY - 22.f},
            {500.f, 44.f},
            sf::Color(20, 12, 28, 225),
            sf::Color(215, 95, 255),
            2.5f);
        drawPixelText(
            window,
            "ALERTA // JEFE FINAL",
            {windowWidth * 0.5f, bannerCenterY},
            2.4f,
            sf::Color(255, 220, 105));
    }
    else if (boss.isStunned())
    {
        drawPixelText(
            window,
            "ESCUDO ROTO // X1.5",
            {windowWidth * 0.5f, barY + barHeight + 22.f},
            2.0f,
            sf::Color(255, 225, 85));
    }
}

