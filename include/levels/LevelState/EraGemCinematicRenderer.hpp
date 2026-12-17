#pragma once

#include "include/levels/LevelState/EraGemRenderState.hpp"
#include <SFML/Graphics.hpp>
#include <string>

class EraGemRenderer;

class EraGemCinematicRenderer
{
public:
    void drawWorld(
        sf::RenderWindow& window,
        const EraGemRenderState& state,
        bool portalPromptActive,
        const EraGemRenderer& gemRenderer) const;
    void drawOverlay(
        sf::RenderWindow& window,
        const EraGemRenderState& state) const;

private:
    void drawBannerText(
        sf::RenderWindow& window,
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color) const;
    void drawWhitePortal(
        sf::RenderWindow& window,
        const sf::Vector2f& center,
        float openFactor,
        float time) const;
};
