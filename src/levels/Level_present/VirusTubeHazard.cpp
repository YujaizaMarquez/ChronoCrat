#include "include/levels/Level_present/VirusTubeHazard.hpp"
#include "include/GameConfig.hpp"

#include <algorithm>
#include <stdexcept>

void VirusTubeHazard::initialize(float worldScale)
{
    if (!texture.loadFromFile(GameConfig::Level2::VirusTubeImagePath))
    {
        throw std::runtime_error(
            "No se pudo cargar tubo_virus_transparente.png");
    }

    texture.setSmooth(false);
    tubes.reserve(GameConfig::Level2::VirusTubePositions.size());
    for (const GameConfig::Level2::VirusTubePosition& position :
         GameConfig::Level2::VirusTubePositions)
    {
        tubes.emplace_back(texture);
        sf::Sprite& tube = tubes.back();
        tube.setTextureRect(sf::IntRect(
            {0, 0},
            {
                GameConfig::Level2::VirusTubeFrameWidth,
                GameConfig::Level2::VirusTubeFrameHeight
            }));
        tube.setPosition({
            position.x * worldScale,
            position.y * worldScale
        });
        tube.setScale({
            GameConfig::Level2::VirusTubeVisualScale,
            GameConfig::Level2::VirusTubeVisualScale
        });
    }
}

void VirusTubeHazard::updateAnimation(float deltaTime)
{
    animationTimer += deltaTime;
    if (animationTimer < GameConfig::Level2::VirusTubeFrameDuration)
    {
        return;
    }

    animationTimer = 0.f;
    currentFrame =
        (currentFrame + 1) % GameConfig::Level2::VirusTubeFrameCount;
    for (sf::Sprite& tube : tubes)
    {
        tube.setTextureRect(sf::IntRect(
            {
                currentFrame * GameConfig::Level2::VirusTubeFrameWidth,
                0
            },
            {
                GameConfig::Level2::VirusTubeFrameWidth,
                GameConfig::Level2::VirusTubeFrameHeight
            }));
    }
}

void VirusTubeHazard::applyDamageToPlayer(
    float deltaTime,
    Player& player,
    bool damageEnabled)
{
    damageTimer = std::max(0.f, damageTimer - deltaTime);
    if (tubes.empty() ||
        !damageEnabled ||
        player.isDead() ||
        damageTimer > 0.f)
    {
        return;
    }

    for (const sf::Sprite& tube : tubes)
    {
        const sf::FloatRect tubeBounds = tube.getGlobalBounds();
        const sf::Vector2f hazardCenter{
            tubeBounds.position.x + tubeBounds.size.x / 2.f,
            tubeBounds.position.y + tubeBounds.size.y * 0.8f
        };
        const sf::Vector2f difference =
            player.getPosition() - hazardCenter;
        const float radiusX =
            tubeBounds.size.x / 2.f + GameConfig::Level2::BodyHalfWidth;
        const float radiusY =
            tubeBounds.size.y * 0.45f + GameConfig::Level2::BodyHeight / 2.f;
        const float normalizedX = difference.x / radiusX;
        const float normalizedY = difference.y / radiusY;

        if (normalizedX * normalizedX + normalizedY * normalizedY <= 1.f)
        {
            if (!player.blockVirusHazard())
            {
                player.takeHazardDamage(
                    GameConfig::Level2::VirusTubeDamage);
            }
            damageTimer = GameConfig::Level2::VirusTubeDamageInterval;
            return;
        }
    }
}

void VirusTubeHazard::drawBehindPlayer(sf::RenderWindow& window) const
{
    for (const sf::Sprite& tube : tubes)
    {
        window.draw(tube);
    }
}

void VirusTubeHazard::drawInFrontOfPlayer(
    sf::RenderWindow& window,
    float playerWorldY) const
{
    for (const sf::Sprite& tube : tubes)
    {
        const sf::FloatRect tubeBounds = tube.getGlobalBounds();
        const float tubeBaseY =
            tubeBounds.position.y + tubeBounds.size.y;
        if (playerWorldY < tubeBaseY)
        {
            window.draw(tube);
        }
    }
}
