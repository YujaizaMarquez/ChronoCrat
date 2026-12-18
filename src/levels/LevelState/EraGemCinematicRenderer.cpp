#include "include/levels/LevelState/EraGemCinematicRenderer.hpp"

#include "include/levels/LevelState/EraGemRenderer.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>

namespace
{
const std::uint8_t* getGlyph5x7(char rawChar)
{
    const char c = static_cast<char>(
        std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t D1[7] = {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t D2[7] = {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t D3[7] = {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t G[7] = {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t L[7] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t M[7] = {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t N[7] = {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t O[7] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t P[7] = {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t R[7] = {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
    static constexpr std::uint8_t S[7] = {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t T[7] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t U[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

    switch (c)
    {
        case '1': return D1; case '2': return D2; case '3': return D3;
        case 'A': return A; case 'B': return B; case 'D': return D;
        case 'E': return E; case 'F': return F; case 'G': return G;
        case 'I': return I; case 'L': return L; case 'M': return M;
        case 'N': return N; case 'O': return O; case 'P': return P;
        case 'R': return R; case 'S': return S; case 'T': return T;
        case 'U': return U; case '/': return SLASH;
        default: return SPACE;
    }
}
}

void EraGemCinematicRenderer::drawWorld(
    sf::RenderWindow& window,
    const EraGemRenderState& state,
    bool portalPromptActive,
    const EraGemRenderer& gemRenderer) const
{
    if (state.phase == EraGemCinematicPhase::None)
    {
        return;
    }

    if (state.phase == EraGemCinematicPhase::FragmentAcquired)
    {
        const float progress =
            std::clamp(state.cinematicTimer / 2.10f, 0.f, 1.f);
        const float rise = std::min(1.f, progress * 2.2f);
        const sf::Vector2f fragmentDrawPosition{
            state.cinematicCenter.x,
            state.cinematicCenter.y + 42.f * (1.f - rise) -
                std::sin(progress * 8.f) * 5.f
        };

        sf::Color auraColor(140, 215, 255);
        if (state.fragmentEra == LevelEra::Past)
        {
            auraColor = sf::Color(185, 115, 255);
        }
        else if (state.fragmentEra == LevelEra::Present)
        {
            auraColor = sf::Color(255, 210, 95);
        }
        else if (state.fragmentEra == LevelEra::Future)
        {
            auraColor = sf::Color(95, 235, 255);
        }

        for (int index = 0; index < 8; ++index)
        {
            const float degrees =
                state.cinematicTimer * 75.f + static_cast<float>(index) * 45.f;
            const float length = 110.f + 55.f * rise;
            sf::RectangleShape ray({8.f, length});
            ray.setOrigin({4.f, length * 0.5f});
            ray.setPosition(fragmentDrawPosition);
            ray.setRotation(sf::degrees(degrees));
            ray.setFillColor(sf::Color(255, 255, 255, 130));
            window.draw(ray);
        }

        const float waveProgress = std::fmod(state.cinematicTimer * 0.9f, 1.f);
        const float waveRadius = 32.f + waveProgress * 115.f;
        sf::CircleShape ring(waveRadius, 40);
        ring.setOrigin({waveRadius, waveRadius});
        ring.setPosition(fragmentDrawPosition);
        ring.setFillColor(sf::Color::Transparent);
        ring.setOutlineThickness(3.f);
        ring.setOutlineColor(sf::Color(
            auraColor.r,
            auraColor.g,
            auraColor.b,
            static_cast<std::uint8_t>((1.f - waveProgress) * 220.f)));
        window.draw(ring);

        gemRenderer.drawFragmentVisual(
            window,
            fragmentDrawPosition,
            1.25f + 0.15f * std::sin(state.cinematicTimer * 7.f),
            auraColor,
            std::sin(state.cinematicTimer * 4.f) * 12.f);
        return;
    }

    if (state.phase == EraGemCinematicPhase::Orbiting)
    {
        const float progress =
            std::clamp(state.cinematicTimer / 1.75f, 0.f, 1.f);
        const float eased = progress * progress;
        const float orbitRadius = (1.f - eased) * 145.f + 10.f;
        const float spinAngle = eased * 13.5f;

        const float coreRadius = 18.f + progress * 52.f;
        sf::CircleShape glow(coreRadius);
        glow.setOrigin({coreRadius, coreRadius});
        glow.setPosition(state.cinematicCenter);
        glow.setFillColor(sf::Color(
            240,
            250,
            255,
            static_cast<std::uint8_t>(45.f + progress * 155.f)));
        window.draw(glow);

        const sf::Color eraColors[3] = {
            sf::Color(185, 120, 255),
            sf::Color(255, 215, 110),
            sf::Color(115, 240, 255)
        };

        for (int index = 0; index < 3; ++index)
        {
            const float angle =
                spinAngle + static_cast<float>(index) * 2.094395f;
            const sf::Vector2f position{
                state.cinematicCenter.x + std::cos(angle) * orbitRadius,
                state.cinematicCenter.y +
                    std::sin(angle) * (orbitRadius * 0.72f)
            };
            gemRenderer.drawFragmentVisual(
                window,
                position,
                1.05f + 0.2f * progress,
                eraColors[index],
                angle * 45.f);
        }
        return;
    }

    if (state.phase == EraGemCinematicPhase::Merging)
    {
        const float progress =
            std::clamp(state.cinematicTimer / 0.80f, 0.f, 1.f);
        gemRenderer.drawCompleteVisual(
            window,
            state.cinematicCenter,
            0.85f + 0.65f * progress,
            progress);
        return;
    }

    const float openFactor = state.phase == EraGemCinematicPhase::WhiteFlash
        ? std::clamp(state.cinematicTimer / 0.35f, 0.4f, 1.f)
        : 1.f;
    drawWhitePortal(
        window,
        state.cinematicCenter,
        openFactor,
        state.portalAnimationTimer);

    if (state.phase == EraGemCinematicPhase::PortalOpen)
    {
        const float floatY = std::sin(state.portalAnimationTimer * 5.f) * 5.f;
        const sf::Vector2f promptPosition{
            state.cinematicCenter.x,
            state.cinematicCenter.y - 165.f + floatY
        };

        sf::RectangleShape badge({
            portalPromptActive ? 310.f : 230.f,
            34.f
        });
        badge.setOrigin({
            badge.getSize().x * 0.5f,
            badge.getSize().y * 0.5f
        });
        badge.setPosition(promptPosition);
        badge.setFillColor(sf::Color(
            12,
            16,
            28,
            portalPromptActive ? 230 : 175));
        badge.setOutlineThickness(2.f);
        badge.setOutlineColor(portalPromptActive
            ? sf::Color(255, 245, 170)
            : sf::Color(195, 230, 255, 190));
        window.draw(badge);

        drawBannerText(
            window,
            portalPromptActive ? "PRESIONA E ENTRAR" : "PORTAL FINAL",
            promptPosition,
            2.2f,
            portalPromptActive
                ? sf::Color(255, 248, 195)
                : sf::Color(225, 244, 255));
    }
}

void EraGemCinematicRenderer::drawOverlay(
    sf::RenderWindow& window,
    const EraGemRenderState& state) const
{
    const sf::Vector2u windowSize = window.getSize();
    const float width = static_cast<float>(windowSize.x);
    const float height = static_cast<float>(windowSize.y);

    const bool cinematicActive =
        state.phase != EraGemCinematicPhase::None &&
        state.phase != EraGemCinematicPhase::PortalOpen;
    if (cinematicActive)
    {
        const float barHeight = std::min(58.f, height * 0.065f);
        sf::RectangleShape topBar({width, barHeight});
        topBar.setPosition({0.f, 0.f});
        topBar.setFillColor(sf::Color(8, 10, 18, 220));
        window.draw(topBar);

        sf::RectangleShape bottomBar({width, barHeight});
        bottomBar.setPosition({0.f, height - barHeight});
        bottomBar.setFillColor(sf::Color(8, 10, 18, 220));
        window.draw(bottomBar);

        if (state.phase == EraGemCinematicPhase::FragmentAcquired)
        {
            const std::string label =
                "FRAGMENTO OBTENIDO  " +
                std::to_string(state.collectedCount) + "/3";
            sf::RectangleShape banner({560.f, 52.f});
            banner.setOrigin({280.f, 26.f});
            banner.setPosition({width * 0.5f, height * 0.18f});
            banner.setFillColor(sf::Color(14, 18, 30, 225));
            banner.setOutlineThickness(2.5f);
            banner.setOutlineColor(sf::Color(185, 225, 255));
            window.draw(banner);

            drawBannerText(
                window,
                label,
                {width * 0.5f, height * 0.18f},
                3.f,
                sf::Color(245, 250, 255));
        }
        else if (
            state.phase == EraGemCinematicPhase::Orbiting ||
            state.phase == EraGemCinematicPhase::Merging)
        {
            drawBannerText(
                window,
                "LOS 3 FRAGMENTOS SE UNEN",
                {width * 0.5f, height * 0.16f},
                3.1f,
                sf::Color(255, 248, 215));
        }
    }

    if (state.flashAlpha <= 0.5f)
    {
        return;
    }

    sf::RectangleShape flash({width, height});
    flash.setFillColor(sf::Color(
        255,
        255,
        255,
        static_cast<std::uint8_t>(std::clamp(state.flashAlpha, 0.f, 255.f))));
    window.draw(flash);
}

void EraGemCinematicRenderer::drawBannerText(
    sf::RenderWindow& window,
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color) const
{
    if (text.empty())
    {
        return;
    }

    const float characterAdvance = 6.f * pixelSize;
    const float totalWidth =
        static_cast<float>(text.size()) * characterAdvance - pixelSize;
    const float totalHeight = 7.f * pixelSize;
    const float startX = center.x - totalWidth * 0.5f;
    const float startY = center.y - totalHeight * 0.5f;

    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t index = 0; index < text.size(); ++index)
    {
        const std::uint8_t* glyph = getGlyph5x7(text[index]);
        const float characterX =
            startX + static_cast<float>(index) * characterAdvance;
        for (int row = 0; row < 7; ++row)
        {
            for (int column = 0; column < 5; ++column)
            {
                if ((glyph[row] & (1 << (4 - column))) != 0)
                {
                    pixel.setPosition({
                        characterX + static_cast<float>(column) * pixelSize,
                        startY + static_cast<float>(row) * pixelSize
                    });
                    window.draw(pixel);
                }
            }
        }
    }
}

void EraGemCinematicRenderer::drawWhitePortal(
    sf::RenderWindow& window,
    const sf::Vector2f& center,
    float openFactor,
    float time) const
{
    const float pulse = 1.f + 0.06f * std::sin(time * 9.f);
    const float baseRadius = 92.f * openFactor * pulse;

    const float bloomRadius = baseRadius * 1.95f;
    sf::CircleShape bloom(bloomRadius, 48);
    bloom.setOrigin({bloomRadius, bloomRadius});
    bloom.setScale({0.85f, 1.38f});
    bloom.setPosition(center);
    bloom.setFillColor(sf::Color(225, 246, 255, 92));
    window.draw(bloom);

    for (int index = 0; index < 12; ++index)
    {
        const float angle = time * 42.f + static_cast<float>(index) * 30.f;
        const float rayLength = baseRadius *
            (2.5f + 0.35f * std::sin(time * 6.f + static_cast<float>(index)));
        sf::RectangleShape ray({7.f, rayLength});
        ray.setOrigin({3.5f, rayLength * 0.5f});
        ray.setPosition(center);
        ray.setRotation(sf::degrees(angle));
        ray.setFillColor(sf::Color(255, 255, 255, 115));
        window.draw(ray);
    }

    for (int ringIndex = 0; ringIndex < 2; ++ringIndex)
    {
        const float ringPhase = std::fmod(
            time * 0.85f + static_cast<float>(ringIndex) * 0.5f,
            1.f);
        const float radius = baseRadius * (0.95f + ringPhase * 0.90f);
        sf::CircleShape wave(radius, 48);
        wave.setOrigin({radius, radius});
        wave.setScale({0.72f, 1.36f});
        wave.setPosition(center);
        wave.setFillColor(sf::Color::Transparent);
        wave.setOutlineThickness(3.5f * (1.f - ringPhase) + 1.f);
        wave.setOutlineColor(sf::Color(
            255,
            255,
            255,
            static_cast<std::uint8_t>((1.f - ringPhase) * 210.f)));
        window.draw(wave);
    }

    const float outerRadius = baseRadius * 1.15f;
    sf::CircleShape outer(outerRadius, 48);
    outer.setOrigin({outerRadius, outerRadius});
    outer.setScale({0.70f, 1.38f});
    outer.setPosition(center);
    outer.setFillColor(sf::Color(232, 248, 255, 230));
    outer.setOutlineThickness(5.f);
    outer.setOutlineColor(sf::Color(255, 255, 255, 255));
    window.draw(outer);

    const float coreRadius = baseRadius * 0.88f;
    sf::CircleShape core(coreRadius, 48);
    core.setOrigin({coreRadius, coreRadius});
    core.setScale({0.66f, 1.32f});
    core.setPosition(center);
    core.setFillColor(sf::Color(255, 255, 255, 255));
    window.draw(core);

    for (int index = 0; index < 10; ++index)
    {
        const float angle =
            time * 2.2f + static_cast<float>(index) * 0.6283f;
        const float radius = baseRadius *
            (1.15f + 0.25f * std::sin(time * 4.f + static_cast<float>(index)));
        sf::CircleShape sparkle(4.f);
        sparkle.setOrigin({4.f, 4.f});
        sparkle.setPosition({
            center.x + std::cos(angle) * radius * 0.85f,
            center.y + std::sin(angle) * radius * 1.35f
        });
        sparkle.setFillColor(sf::Color(255, 255, 255, 240));
        window.draw(sparkle);
    }
}
