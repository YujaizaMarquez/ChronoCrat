#pragma once

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

class Player;

class PresentLevel2TearGasSystem
{
public:
    struct Config
    {
        float mapWidth = 0.f;
        float walkableMinimumY = 0.f;
        float walkableMaximumY = 0.f;
    };

    explicit PresentLevel2TearGasSystem(const Config& config);

    void loadAssets();
    void update(
        float deltaTime,
        float worldScale,
        Player& player,
        bool bossEscaping);
    void clearFallingBombs();
    void drawBombs(
        sf::RenderWindow& window,
        float worldScale) const;
    void drawClouds(sf::RenderWindow& window, float worldScale) const;
    const sf::Texture& getTexture() const;

private:
    struct FallingBomb
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float targetY = 0.f;
        float animationTimer = 0.f;
        int frame = 0;
    };

    struct Cloud
    {
        sf::Vector2f position;
        float age = 0.f;
    };

    Config config;
    sf::Texture texture;
    int frameSize = 1;
    int frameCount = 1;
    std::vector<FallingBomb> fallingBombs;
    std::vector<Cloud> clouds;
    float spawnTimer = 2.4f;
    float damageCooldown = 0.f;
};
