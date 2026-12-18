#pragma once

#include <SFML/Graphics.hpp>
#include <string>

struct LevelWorldBounds
{
    sf::Vector2f minimum;
    sf::Vector2f maximum;
};

class LevelSceneSystem
{
public:
    LevelSceneSystem(
        sf::RenderWindow* window,
        const std::string& backgroundPath,
        LevelWorldBounds worldBounds,
        float cameraFollowSpeed);

    void updateCamera(
        float deltaTime,
        const sf::Vector2f& targetPosition);
    void setBackground(
        const std::string& backgroundPath,
        const LevelWorldBounds& newWorldBounds,
        const sf::Vector2f& cameraTarget);
    void drawBackground(sf::RenderWindow& window) const;

    const sf::View& getCameraView() const;
    const LevelWorldBounds& getWorldBounds() const;

private:
    LevelWorldBounds worldBounds;
    sf::View cameraView;
    float cameraFollowSpeed;
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;

    void loadBackground(
        const std::string& backgroundPath,
        const LevelWorldBounds& bounds);
    void clampCameraCenter(sf::Vector2f& center) const;
};
