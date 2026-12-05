#include "levels/Level_present/level2_present.hpp"

#include "GameConfig.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::PresentLevel2::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::PresentLevel2::MapImageWidth * scale,
            GameConfig::PresentLevel2::MapImageHeight * scale
        }
    };
}
}

Level2Present::Level2Present(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::PresentLevel2::BackgroundPath,
          Designar::DynArray<LevelEncounter>(),
          getWorldBounds(window))
{
    const float scale = getWorldScale(window);
    player.setPosition({
        GameConfig::PresentLevel2::PlayerStartMapX * scale,
        GameConfig::PresentLevel2::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::PresentLevel2::PlayerVisualScale);
}

Player& Level2Present::getPlayer()
{
    return player;
}

sf::Vector2f Level2Present::getPlayerPosition() const
{
    return player.getPosition();
}

void Level2Present::printMapCoordinates(
    const sf::Vector2i& pixelPosition) const
{
    const sf::Vector2f worldPosition =
        window->mapPixelToCoords(pixelPosition, getCameraView());
    const float scale = getWorldScale(window);

    std::cout << std::fixed << std::setprecision(1)
              << "Coordenadas del mapa: X="
              << worldPosition.x / scale
              << ", Y=" << worldPosition.y / scale
              << '\n';
}

void Level2Present::handleLevelEvent(sf::Event& event)
{
    if (const auto* mousePressed =
            event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mousePressed->button == sf::Mouse::Button::Left)
        {
            printMapCoordinates(mousePressed->position);
        }
        return;
    }
}

void Level2Present::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds>)
{
    if (playerDefeated || levelCompleted)
    {
        return;
    }

    player.update(deltaTime);

    const LevelWorldBounds bounds = getWorldBounds(window);
    const float scale = getWorldScale(window);
    sf::Vector2f position = player.getPosition();
    position.x = std::clamp(position.x, bounds.minimum.x, bounds.maximum.x);
    position.y = std::clamp(
        position.y,
        GameConfig::PresentLevel2::WalkableMinimumMapY * scale,
        GameConfig::PresentLevel2::WalkableMaximumMapY * scale);
    player.setPosition(position);

    if (player.isDead())
    {
        playerDefeated = true;
        triggerDefeat();
    }
    else if (position.x >= bounds.maximum.x - 100.f * getWorldScale(window))
    {
        levelCompleted = true;
        triggerVictory();
    }
}

void Level2Present::drawWorld()
{
    player.draw(*window);
}

void Level2Present::drawHud()
{
}

void Level2Present::spawnEncounter(int, const LevelEncounter&)
{
}
