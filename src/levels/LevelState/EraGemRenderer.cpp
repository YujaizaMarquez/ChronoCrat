#include "include/levels/LevelState/EraGemRenderer.hpp"

#include "include/GameConfig.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>

void EraGemRenderer::drawFragment(
    sf::RenderWindow& window,
    const EraGemRenderState& state) const
{
    if (!state.fragmentSpawned || state.fragmentCollected)
    {
        return;
    }

    constexpr float RevealDuration = 0.90f;
    const float revealProgress =
        std::clamp(state.fragmentPulseTimer / RevealDuration, 0.f, 1.f);
    const float inverseProgress = 1.f - revealProgress;
    const float dropOffset = inverseProgress * inverseProgress * 190.f;
    const float bobY = revealProgress >= 1.f
        ? std::sin((state.fragmentPulseTimer - RevealDuration) * 4.2f) * 10.f
        : 0.f;
    const sf::Vector2f drawPosition{
        state.fragmentPosition.x,
        state.fragmentPosition.y - 54.f - dropOffset + bobY
    };

    sf::Color auraColor(140, 215, 255);
    if (state.fragmentEra == LevelEra::Past)
    {
        auraColor = sf::Color(175, 110, 255);
    }
    else if (state.fragmentEra == LevelEra::Present)
    {
        auraColor = sf::Color(255, 205, 95);
    }
    else if (state.fragmentEra == LevelEra::Future)
    {
        auraColor = sf::Color(95, 235, 255);
    }

    const float beamWidth =
        revealProgress < 1.f ? (64.f - 32.f * revealProgress) : 28.f;
    const auto beamAlpha = static_cast<std::uint8_t>(
        revealProgress < 1.f
            ? (155.f - 85.f * revealProgress)
            : 48.f);
    sf::RectangleShape beam({beamWidth, 950.f});
    beam.setOrigin({beamWidth * 0.5f, 950.f});
    beam.setPosition(state.fragmentPosition);
    beam.setFillColor(sf::Color(
        auraColor.r,
        auraColor.g,
        auraColor.b,
        beamAlpha));
    window.draw(beam);

    const float groundRadius =
        36.f + 6.f * std::sin(state.fragmentPulseTimer * 5.f);
    sf::CircleShape groundRing(groundRadius);
    groundRing.setOrigin({groundRadius, groundRadius});
    groundRing.setScale({1.f, 0.35f});
    groundRing.setPosition(state.fragmentPosition);
    groundRing.setFillColor(sf::Color(
        auraColor.r,
        auraColor.g,
        auraColor.b,
        90));
    groundRing.setOutlineThickness(2.5f);
    groundRing.setOutlineColor(sf::Color(255, 255, 255, 220));
    window.draw(groundRing);

    const float pulse = 1.f + 0.08f * std::sin(state.fragmentPulseTimer * 5.f);
    drawFragmentVisual(
        window,
        drawPosition,
        pulse,
        auraColor,
        std::sin(state.fragmentPulseTimer * 2.5f) * 8.f);

    for (int index = 0; index < 4; ++index)
    {
        const float angle =
            state.fragmentPulseTimer * 2.4f + static_cast<float>(index) * 1.5708f;
        sf::CircleShape sparkle(3.5f);
        sparkle.setOrigin({3.5f, 3.5f});
        sparkle.setPosition({
            drawPosition.x + std::cos(angle) * 34.f,
            drawPosition.y + std::sin(angle) * 38.f
        });
        sparkle.setFillColor(sf::Color(255, 255, 255, 235));
        window.draw(sparkle);
    }
}

void EraGemRenderer::loadTextures()
{
    if (texturesAttempted)
    {
        return;
    }

    texturesAttempted = true;
    if (std::filesystem::exists(GameConfig::Gem::FragmentImagePath) &&
        fragmentTexture.loadFromFile(GameConfig::Gem::FragmentImagePath))
    {
        fragmentTexture.setSmooth(false);
        fragmentTextureLoaded = true;
    }

    if (std::filesystem::exists(GameConfig::Gem::CompleteImagePath) &&
        completeTexture.loadFromFile(GameConfig::Gem::CompleteImagePath))
    {
        completeTexture.setSmooth(false);
        completeTextureLoaded = true;
    }
}

void EraGemRenderer::drawFragmentVisual(
    sf::RenderWindow& window,
    const sf::Vector2f& position,
    float scaleMultiplier,
    const sf::Color& auraColor,
    float rotationDeg) const
{
    const float auraRadius =
        GameConfig::Gem::FragmentVisualSize * 0.68f * scaleMultiplier;
    sf::CircleShape aura(auraRadius);
    aura.setOrigin({auraRadius, auraRadius});
    aura.setPosition(position);
    aura.setFillColor(sf::Color(
        auraColor.r,
        auraColor.g,
        auraColor.b,
        95));
    window.draw(aura);

    if (fragmentTextureLoaded)
    {
        sf::Sprite sprite(fragmentTexture);
        const sf::Vector2u textureSize = fragmentTexture.getSize();
        const float maxDimension = static_cast<float>(
            std::max(1u, std::max(textureSize.x, textureSize.y)));
        const float scale =
            (GameConfig::Gem::FragmentVisualSize / maxDimension) *
            scaleMultiplier;
        sprite.setOrigin({
            static_cast<float>(textureSize.x) * 0.5f,
            static_cast<float>(textureSize.y) * 0.5f
        });
        sprite.setScale({scale, scale});
        sprite.setRotation(sf::degrees(rotationDeg));
        sprite.setPosition(position);
        window.draw(sprite);
        return;
    }

    const float size = 24.f * scaleMultiplier;
    sf::ConvexShape shard(5);
    shard.setPoint(0, {0.f, -size});
    shard.setPoint(1, {size * 0.62f, -size * 0.15f});
    shard.setPoint(2, {size * 0.35f, size * 0.85f});
    shard.setPoint(3, {-size * 0.30f, size * 0.65f});
    shard.setPoint(4, {-size * 0.55f, -size * 0.25f});
    shard.setPosition(position);
    shard.setRotation(sf::degrees(rotationDeg));
    shard.setFillColor(sf::Color(
        auraColor.r,
        auraColor.g,
        auraColor.b,
        240));
    shard.setOutlineThickness(2.5f);
    shard.setOutlineColor(sf::Color(245, 252, 255));
    window.draw(shard);
}

void EraGemRenderer::drawCompleteVisual(
    sf::RenderWindow& window,
    const sf::Vector2f& position,
    float scaleMultiplier,
    float pulse) const
{
    for (int index = 0; index < 8; ++index)
    {
        const float degrees =
            pulse * 120.f + static_cast<float>(index) * 45.f;
        const float length = (95.f + 120.f * pulse) * scaleMultiplier;
        sf::RectangleShape ray({10.f + 8.f * pulse, length});
        ray.setOrigin({ray.getSize().x * 0.5f, length * 0.5f});
        ray.setPosition(position);
        ray.setRotation(sf::degrees(degrees));
        ray.setFillColor(sf::Color(
            255,
            255,
            255,
            static_cast<std::uint8_t>(120.f + 115.f * pulse)));
        window.draw(ray);
    }

    const float haloRadius =
        GameConfig::Gem::CompleteVisualSize *
        (0.75f + 0.55f * pulse) *
        scaleMultiplier;
    sf::CircleShape halo(haloRadius);
    halo.setOrigin({haloRadius, haloRadius});
    halo.setPosition(position);
    halo.setFillColor(sf::Color(245, 252, 255, 195));
    window.draw(halo);

    if (completeTextureLoaded)
    {
        sf::Sprite sprite(completeTexture);
        const sf::Vector2u textureSize = completeTexture.getSize();
        const float maxDimension = static_cast<float>(
            std::max(1u, std::max(textureSize.x, textureSize.y)));
        const float scale =
            (GameConfig::Gem::CompleteVisualSize / maxDimension) *
            scaleMultiplier;
        sprite.setOrigin({
            static_cast<float>(textureSize.x) * 0.5f,
            static_cast<float>(textureSize.y) * 0.5f
        });
        sprite.setScale({scale, scale});
        sprite.setPosition(position);
        window.draw(sprite);
        return;
    }

    const float size = 42.f * scaleMultiplier;
    sf::ConvexShape gem(6);
    gem.setPoint(0, {0.f, -size});
    gem.setPoint(1, {size * 0.72f, -size * 0.25f});
    gem.setPoint(2, {size * 0.58f, size * 0.52f});
    gem.setPoint(3, {0.f, size});
    gem.setPoint(4, {-size * 0.58f, size * 0.52f});
    gem.setPoint(5, {-size * 0.72f, -size * 0.25f});
    gem.setPosition(position);
    gem.setFillColor(sf::Color(245, 252, 255));
    gem.setOutlineThickness(4.f);
    gem.setOutlineColor(sf::Color(165, 235, 255));
    window.draw(gem);
}

