#include "include/States/VideoIntroState.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>

VideoIntroState::VideoIntroState(
    sf::RenderWindow* window,
    Game* game)
    : State(window, game),
      frameSprite(frameTexture)
{
    if (!loadCurrentFrame())
    {
        throw std::runtime_error(
            "No se pudo cargar el fotograma inicial de " +
            getFramePath());
    }
}

std::string VideoIntroState::getFramePath() const
{
    std::ostringstream path;
    path << GameConfig::VideoIntro::FrameDirectory
         << "/frame_"
         << std::setfill('0') << std::setw(4)
         << frameIndex
         << ".jpg";
    return path.str();
}

bool VideoIntroState::loadCurrentFrame()
{
    if (!frameTexture.loadFromFile(getFramePath()))
    {
        return false;
    }

    frameTexture.setSmooth(true);
    frameSprite.setTexture(frameTexture, true);

    const sf::Vector2u textureSize = frameTexture.getSize();
    const sf::Vector2u windowSize = window->getSize();
    const float scale = std::min(
        static_cast<float>(windowSize.x) / textureSize.x,
        static_cast<float>(windowSize.y) / textureSize.y);

    frameSprite.setScale({scale, scale});
    frameSprite.setPosition({
        (static_cast<float>(windowSize.x) -
         textureSize.x * scale) * 0.5f,
        (static_cast<float>(windowSize.y) -
         textureSize.y * scale) * 0.5f
    });
    return true;
}

void VideoIntroState::startGame()
{
    if (startingGame)
    {
        return;
    }
    startingGame = true;

    if (game != nullptr)
    {
        game->popState();
        game->startNewGame();
    }
}

void VideoIntroState::update(float deltaTime)
{
    frameTimer += deltaTime;
    while (frameTimer >= GameConfig::VideoIntro::FrameDuration)
    {
        frameTimer -= GameConfig::VideoIntro::FrameDuration;
        ++frameIndex;

        if (frameIndex > GameConfig::VideoIntro::FrameCount)
        {
            startGame();
            return;
        }

        if (!loadCurrentFrame())
        {
            startGame();
            return;
        }
    }
}

void VideoIntroState::handleEvent(sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed != nullptr &&
        (keyPressed->code == sf::Keyboard::Key::Escape ||
         keyPressed->code == sf::Keyboard::Key::Enter ||
         keyPressed->code == sf::Keyboard::Key::Space))
    {
        startGame();
        return;
    }

    const auto* mousePressed =
        event.getIf<sf::Event::MouseButtonPressed>();
    if (mousePressed != nullptr)
    {
        startGame();
    }
}

void VideoIntroState::draw()
{
    window->draw(frameSprite);
}
