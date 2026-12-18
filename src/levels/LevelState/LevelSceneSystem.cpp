#include "include/levels/LevelState/LevelSceneSystem.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

LevelSceneSystem::LevelSceneSystem(
    sf::RenderWindow* window,
    const std::string& backgroundPath,
    LevelWorldBounds initialWorldBounds,
    float cameraFollowSpeed)
    : worldBounds(initialWorldBounds),
      cameraView(window->getDefaultView()),
      cameraFollowSpeed(std::max(0.f, cameraFollowSpeed)),
      backgroundSprite(backgroundTexture)
{
    loadBackground(backgroundPath, worldBounds);
}

void LevelSceneSystem::updateCamera(
    float deltaTime,
    const sf::Vector2f& targetPosition)
{
    sf::Vector2f center = cameraView.getCenter();
    const float interpolation = 1.f - std::exp(-cameraFollowSpeed * deltaTime);

    center.x += (targetPosition.x - center.x) * interpolation;
    center.y = targetPosition.y;
    clampCameraCenter(center);
    cameraView.setCenter(center);
}

void LevelSceneSystem::setBackground(
    const std::string& backgroundPath,
    const LevelWorldBounds& newWorldBounds,
    const sf::Vector2f& cameraTarget)
{
    loadBackground(backgroundPath, newWorldBounds);
    worldBounds = newWorldBounds;

    sf::Vector2f center = cameraTarget;
    clampCameraCenter(center);
    cameraView.setCenter(center);
}

void LevelSceneSystem::drawBackground(sf::RenderWindow& window) const
{
    window.draw(backgroundSprite);
}

const sf::View& LevelSceneSystem::getCameraView() const
{
    return cameraView;
}

const LevelWorldBounds& LevelSceneSystem::getWorldBounds() const
{
    return worldBounds;
}

void LevelSceneSystem::loadBackground(
    const std::string& backgroundPath,
    const LevelWorldBounds& bounds)
{
    if (!backgroundTexture.loadFromFile(backgroundPath))
    {
        throw std::runtime_error(
            "No se pudo cargar el fondo del nivel: " + backgroundPath);
    }

    backgroundTexture.setSmooth(false);
    const sf::Vector2u textureSize = backgroundTexture.getSize();
    backgroundSprite.setTextureRect(sf::IntRect(
        {0, 0},
        {static_cast<int>(textureSize.x), static_cast<int>(textureSize.y)}));

    const sf::Vector2f worldSize(
        bounds.maximum.x - bounds.minimum.x,
        bounds.maximum.y - bounds.minimum.y);
    backgroundSprite.setPosition(bounds.minimum);
    backgroundSprite.setScale({
        worldSize.x / static_cast<float>(textureSize.x),
        worldSize.y / static_cast<float>(textureSize.y)
    });
}

void LevelSceneSystem::clampCameraCenter(sf::Vector2f& center) const
{
    const sf::Vector2f halfView = cameraView.getSize() / 2.f;

    if (worldBounds.maximum.x - worldBounds.minimum.x <= cameraView.getSize().x)
    {
        center.x = (worldBounds.minimum.x + worldBounds.maximum.x) / 2.f;
    }
    else
    {
        center.x = std::clamp(
            center.x,
            worldBounds.minimum.x + halfView.x,
            worldBounds.maximum.x - halfView.x);
    }

    if (worldBounds.maximum.y - worldBounds.minimum.y <= cameraView.getSize().y)
    {
        center.y = (worldBounds.minimum.y + worldBounds.maximum.y) / 2.f;
    }
    else
    {
        center.y = std::clamp(
            center.y,
            worldBounds.minimum.y + halfView.y,
            worldBounds.maximum.y - halfView.y);
    }
}
