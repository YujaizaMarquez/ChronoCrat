#pragma once

#include "include/levels/LevelState/EraGemRenderState.hpp"
#include <SFML/Graphics.hpp>

class EraGemRenderer
{
public:
    void loadTextures();
    void drawFragment(
        sf::RenderWindow& window,
        const EraGemRenderState& state) const;
    void drawFragmentVisual(
        sf::RenderWindow& window,
        const sf::Vector2f& position,
        float scaleMultiplier,
        const sf::Color& auraColor,
        float rotationDeg) const;
    void drawCompleteVisual(
        sf::RenderWindow& window,
        const sf::Vector2f& position,
        float scaleMultiplier,
        float pulse) const;

private:
    bool texturesAttempted = false;
    bool fragmentTextureLoaded = false;
    bool completeTextureLoaded = false;
    sf::Texture fragmentTexture;
    sf::Texture completeTexture;

};
