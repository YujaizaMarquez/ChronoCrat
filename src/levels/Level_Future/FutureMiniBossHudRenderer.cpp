#include "include/levels/Level_future/FutureMiniBossHudRenderer.hpp"

#include "include/GameConfig.hpp"
#include "include/managers/CombatHudRenderer.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>

namespace
{
const std::uint8_t* getGlyph5x7(char rawChar)
{
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t D0[7] = {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
    static constexpr std::uint8_t D1[7] = {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t D2[7] = {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t D3[7] = {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t D4[7] = {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
    static constexpr std::uint8_t D5[7] = {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E};
    static constexpr std::uint8_t D6[7] = {0x0E, 0x10, 0x1E, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t D7[7] = {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08};
    static constexpr std::uint8_t D8[7] = {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t D9[7] = {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E};
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t C[7] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t G[7] = {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t H[7] = {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t J[7] = {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
    static constexpr std::uint8_t K[7] = {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11};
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
    static constexpr std::uint8_t Z[7] = {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t MINUS[7] = {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    static constexpr std::uint8_t DOT[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    static constexpr std::uint8_t COLON[7] = {0x00, 0x04, 0x00, 0x00, 0x00, 0x04, 0x00};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

    switch (c)
    {
        case '0': return D0; case '1': return D1; case '2': return D2;
        case '3': return D3; case '4': return D4; case '5': return D5;
        case '6': return D6; case '7': return D7; case '8': return D8;
        case '9': return D9; case 'A': return A; case 'B': return B;
        case 'C': return C; case 'D': return D; case 'E': return E;
        case 'F': return F; case 'G': return G; case 'H': return H;
        case 'I': return I; case 'J': return J; case 'K': return K;
        case 'L': return L; case 'M': return M; case 'N': return N;
        case 'O': return O; case 'P': return P; case 'R': return R;
        case 'S': return S; case 'T': return T; case 'U': return U;
        case 'V': return V; case 'X': return X; case 'Z': return Z;
        case '-': return MINUS; case '/': return SLASH;
        case '.': return DOT; case ':': return COLON;
        default: return SPACE;
    }
}
}

void FutureMiniBossHudRenderer::drawBossHud(
    sf::RenderWindow& window,
    const Chavezneitor& boss,
    float introTimeRemaining)
{
    const sf::Vector2u windowSize = window.getSize();
    const float windowWidth = static_cast<float>(windowSize.x);
    const float barWidth = std::clamp(windowWidth * 0.46f, 380.f, 640.f);
    const float barHeight = 22.f;
    const float barX = (windowWidth - barWidth) * 0.5f;
    const float barY = 44.f;

    float healthFraction = boss.getMaxHp() > 0
        ? std::clamp(
              static_cast<float>(boss.getHp()) /
                  static_cast<float>(boss.getMaxHp()),
              0.f,
              1.f)
        : 0.f;
    if (introTimeRemaining > 0.f)
    {
        const float introProgress = 1.f -
            (introTimeRemaining / GameConfig::FutureMiniBoss::BossIntroDuration);
        healthFraction *= std::clamp(introProgress * 1.4f, 0.f, 1.f);
    }

    const sf::Color barColor = boss.isPhaseTwo()
        ? sf::Color(235, 45, 55)
        : sf::Color(245, 165, 45);
    const sf::Color outlineColor = boss.isExposed()
        ? sf::Color(255, 220, 75)
        : barColor;

    CombatHudRenderer::drawHealthBar(
        window,
        {barX, barY},
        {barWidth, barHeight},
        healthFraction,
        sf::Color(20, 22, 30, 230),
        barColor,
        outlineColor,
        2.5f);

    const std::string title = boss.isPhaseTwo()
        ? "CHAVEZNEITOR // SOBRECARGA"
        : "CHAVEZNEITOR";
    drawPixelText(
        window,
        title,
        {windowWidth * 0.5f, barY - 16.f},
        2.2f,
        barColor);

    if (introTimeRemaining > 0.f)
    {
        CombatHudRenderer::drawPanel(
            window,
            {windowWidth * 0.5f - 260.f,
             static_cast<float>(windowSize.y) * 0.20f - 22.f},
            {520.f, 44.f},
            sf::Color(20, 12, 18, 225),
            sf::Color(255, 85, 65),
            2.5f);
        drawPixelText(
            window,
            "ALERTA // MINI-JEFE DETECTADO",
            {windowWidth * 0.5f, static_cast<float>(windowSize.y) * 0.20f},
            2.4f,
            sf::Color(255, 215, 95));
    }
    else if (boss.isExposed())
    {
        drawPixelText(
            window,
            "EXPUESTO X1.6",
            {windowWidth * 0.5f, barY + barHeight + 18.f},
            2.0f,
            sf::Color(255, 225, 85));
    }
}

void FutureMiniBossHudRenderer::drawPixelText(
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
