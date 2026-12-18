#include "include/levels/Level_present/level2_present/PresentLevel2TearGasSystem.hpp"

#include "include/Player.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>

namespace
{
constexpr char TexturePath[] =
    "assets/level_maduro/bomba_lacrimogena_320x64.png";
constexpr float CloudDuration = 6.f;
constexpr float CloudRadiusMap = 72.f;
constexpr int CloudDamage = 6;
constexpr float DamageTickInterval = 0.8f;
constexpr float Pi = 3.14159265359f;
}

PresentLevel2TearGasSystem::PresentLevel2TearGasSystem(
    const Config& tearGasConfig)
    : config(tearGasConfig)
{
}

void PresentLevel2TearGasSystem::loadAssets()
{
    if (!texture.loadFromFile(TexturePath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar bomba lacrimogena: ") +
            TexturePath);
    }

    texture.setSmooth(false);
    frameSize = std::max(1, static_cast<int>(texture.getSize().y));
    frameCount = std::max(
        1,
        static_cast<int>(texture.getSize().x) / frameSize);
}

void PresentLevel2TearGasSystem::update(
    float deltaTime,
    float worldScale,
    Player& player,
    bool bossEscaping)
{
    if (!bossEscaping)
    {
        spawnTimer -= deltaTime;
        if (spawnTimer <= 0.f)
        {
            static std::mt19937 rng{std::random_device{}()};
            std::uniform_real_distribution<float> nextInterval(2.6f, 4.4f);
            std::uniform_real_distribution<float> xOffset(-220.f, 220.f);
            std::uniform_real_distribution<float> yOffset(-90.f, 90.f);
            std::uniform_real_distribution<float> fallSpeed(215.f, 275.f);

            const float playerMapX = player.getPosition().x / worldScale;
            const float playerMapY = player.getPosition().y / worldScale;
            const float bombX = std::clamp(
                playerMapX + xOffset(rng),
                110.f,
                config.mapWidth - 110.f);
            const float targetY = std::clamp(
                playerMapY + yOffset(rng),
                config.walkableMinimumY,
                config.walkableMaximumY);

            fallingBombs.push_back({
                {bombX * worldScale, -70.f * worldScale},
                {0.f, fallSpeed(rng) * worldScale},
                targetY * worldScale
            });
            spawnTimer = nextInterval(rng);
        }
    }

    for (std::size_t index = 0; index < fallingBombs.size();)
    {
        FallingBomb& bomb = fallingBombs[index];
        bomb.position += bomb.velocity * deltaTime;
        bomb.animationTimer += deltaTime;
        if (bomb.animationTimer >= 0.12f)
        {
            bomb.animationTimer -= 0.12f;
            bomb.frame = (bomb.frame + 1) % std::max(1, frameCount);
        }

        if (bomb.position.y >= bomb.targetY)
        {
            clouds.push_back({{bomb.position.x, bomb.targetY}, 0.f});
            fallingBombs.erase(
                fallingBombs.begin() + static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            ++index;
        }
    }

    damageCooldown = std::max(0.f, damageCooldown - deltaTime);
    const sf::Vector2f playerPosition = player.getPosition();
    const float radius = CloudRadiusMap * worldScale;
    const float radiusSquared = radius * radius;

    for (std::size_t index = 0; index < clouds.size();)
    {
        Cloud& cloud = clouds[index];
        cloud.age += deltaTime;
        if (cloud.age >= CloudDuration)
        {
            clouds.erase(clouds.begin() + static_cast<std::ptrdiff_t>(index));
            continue;
        }

        if (damageCooldown <= 0.f && !player.isDead() && !bossEscaping)
        {
            const sf::Vector2f difference = playerPosition - cloud.position;
            if (difference.x * difference.x + difference.y * difference.y <=
                radiusSquared)
            {
                player.takeHazardDamage(CloudDamage);
                damageCooldown = DamageTickInterval;
            }
        }
        ++index;
    }
}

void PresentLevel2TearGasSystem::clearFallingBombs()
{
    fallingBombs.clear();
}

void PresentLevel2TearGasSystem::drawBombs(
    sf::RenderWindow& window,
    float worldScale) const
{
    sf::Sprite sprite(texture);
    sprite.setTextureRect(sf::IntRect({0, 0}, {frameSize, frameSize}));
    sprite.setOrigin({
        static_cast<float>(frameSize) * 0.5f,
        static_cast<float>(frameSize) * 0.5f
    });
    sprite.setScale({worldScale * 0.9f, worldScale * 0.9f});
    for (const FallingBomb& bomb : fallingBombs)
    {
        sprite.setTextureRect(
            sf::IntRect(
                {bomb.frame * frameSize, 0},
                {frameSize, frameSize}));
        sprite.setPosition(bomb.position);
        window.draw(sprite);
    }
}

const sf::Texture& PresentLevel2TearGasSystem::getTexture() const
{
    return texture;
}

void PresentLevel2TearGasSystem::drawClouds(
    sf::RenderWindow& window,
    float worldScale) const
{
    for (const Cloud& cloud : clouds)
    {
        const float progress =
            std::clamp(cloud.age / CloudDuration, 0.f, 1.f);
        const std::uint8_t alpha =
            static_cast<std::uint8_t>(26.f * (1.f - progress));
        for (int puff = 0; puff < 10; ++puff)
        {
            const float angle = static_cast<float>(puff) * 0.63f;
            const float radius =
                CloudRadiusMap * worldScale *
                (0.48f + static_cast<float>(puff % 3) * 0.14f);
            sf::CircleShape shape(radius);
            shape.setOrigin({radius, radius});
            shape.setPosition({
                cloud.position.x +
                    std::cos(angle) * CloudRadiusMap * worldScale * 0.55f,
                cloud.position.y +
                    std::sin(angle) * CloudRadiusMap * worldScale * 0.28f
            });
            shape.setFillColor(sf::Color(130, 145, 120, alpha));
            window.draw(shape);
        }
    }
}
