#pragma once

#include "include/State.hpp"
#include "include/levels/LevelTree.hpp"
#include <array>
#include <optional>
#include <SFML/Graphics.hpp>
#include <string>

class LevelSelectionMenu : public State
{
private:
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    std::optional<LevelEra> focusedEra;
    float animationTimer = 0.f;
    float pulseTimer = 0.f;
    int currentFrame = 0;

    sf::CircleShape root;
    std::array<sf::RectangleShape, 3> eraLabels;
    std::array<std::array<sf::CircleShape, 3>, 3> levels;
    std::array<sf::Vector2f, 3> eraPositions;
    std::array<std::array<sf::Vector2f, 3>, 3> levelPositions;

    void updateBackgroundScale();
    void updateNodePulse();
    void initializeTree();
    void updateHover();
    void updateNodeColors();
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);

    int getSelectedNode(sf::Vector2f mousePosition) const;
    void drawConnection(sf::Vector2f start, sf::Vector2f end);

public:
    LevelSelectionMenu(
        sf::RenderWindow* window,
        Game* game,
        std::optional<LevelEra> focusedEra = std::nullopt);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;
};
