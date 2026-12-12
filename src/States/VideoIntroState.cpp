#include "include/States/VideoIntroState.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/States/CreditsState.hpp"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <memory>
#include <stdexcept>

VideoIntroState::VideoIntroState(
    sf::RenderWindow* window,
    Game* game)
    : VideoIntroState(
          window,
          game,
          GameConfig::StoryIntro::ImageDirectory,
          Completion::StartNewGame)
{
}

VideoIntroState::VideoIntroState(
    sf::RenderWindow* window,
    Game* game,
    const std::string& imageDirectory,
    Completion completion)
    : State(window, game),
      frameSprite(frameTexture),
      nextSprite(nextTexture),
      completion(completion)
{
    for (const auto& entry :
         std::filesystem::directory_iterator(imageDirectory))
    {
        if (entry.is_regular_file() &&
            entry.path().extension() == ".png")
        {
            imagePaths.push_back(entry.path().string());
        }
    }

    std::sort(imagePaths.begin(), imagePaths.end());
    if (imagePaths.empty())
    {
        throw std::runtime_error(
            "No se encontraron imagenes PNG en " + imageDirectory);
    }

    if (!loadCurrentImage())
    {
        throw std::runtime_error(
            "No se pudo cargar la imagen inicial de " +
            imagePaths[currentImageIndex]);
    }
}

bool VideoIntroState::loadCurrentImage()
{
    if (!frameTexture.loadFromFile(imagePaths[currentImageIndex]))
    {
        return false;
    }

    frameTexture.setSmooth(true);
    frameSprite.setTexture(frameTexture, true);
    fitSprite(frameSprite, frameTexture);
    return true;
}

void VideoIntroState::fitSprite(
    sf::Sprite& sprite,
    const sf::Texture& texture) const
{
    const sf::Vector2u textureSize = texture.getSize();
    const sf::Vector2u windowSize = window->getSize();
    const float scale = std::min(
        static_cast<float>(windowSize.x) / textureSize.x,
        static_cast<float>(windowSize.y) / textureSize.y);

    sprite.setScale({scale, scale});
    sprite.setPosition({
        (static_cast<float>(windowSize.x) -
         textureSize.x * scale) * 0.5f,
        (static_cast<float>(windowSize.y) -
         textureSize.y * scale) * 0.5f
    });
}

void VideoIntroState::beginPageTurn()
{
    const std::string& nextImagePath =
        imagePaths[currentImageIndex + 1];
    if (!nextTexture.loadFromFile(nextImagePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la imagen de historia " + nextImagePath);
    }

    nextTexture.setSmooth(true);
    nextSprite.setTexture(nextTexture, true);
    fitSprite(nextSprite, nextTexture);
    transitionTimer = 0.f;
    transitioning = true;
}

void VideoIntroState::advanceImage()
{
    if (currentImageIndex + 1 == imagePaths.size())
    {
        finishSequence();
        return;
    }

    beginPageTurn();
}

void VideoIntroState::finishSequence()
{
    if (startingGame)
    {
        return;
    }
    startingGame = true;

    if (game != nullptr)
    {
        if (completion == Completion::Credits)
        {
            game->pushState(std::make_shared<CreditsState>(window, game));
        }
        else
        {
            game->popState();
            game->startNewGame();
        }
    }
}

void VideoIntroState::update(float deltaTime)
{
    if (!transitioning)
    {
        return;
    }

    transitionTimer += deltaTime;
    if (transitionTimer >= GameConfig::StoryIntro::PageTurnDuration)
    {
        ++currentImageIndex;
        if (!loadCurrentImage())
        {
            throw std::runtime_error(
                "No se pudo cargar la imagen de historia " +
                imagePaths[currentImageIndex]);
        }
        transitioning = false;

        if (advanceQueued)
        {
            advanceQueued = false;
            advanceImage();
        }
    }
}

void VideoIntroState::handleEvent(sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr ||
        keyPressed->code != sf::Keyboard::Key::Enter)
    {
        return;
    }

    if (transitioning)
    {
        advanceQueued = true;
        return;
    }

    advanceImage();
}

void VideoIntroState::draw()
{
    if (!transitioning)
    {
        window->draw(frameSprite);
        return;
    }

    const float progress = std::clamp(
        transitionTimer / GameConfig::StoryIntro::PageTurnDuration,
        0.f,
        1.f);
    const float easedProgress = progress * progress * (3.f - 2.f * progress);
    const sf::Vector2u textureSize = frameTexture.getSize();
    const sf::Vector2f scale = frameSprite.getScale();
    const int visibleWidth = std::max(
        1,
        static_cast<int>(
            static_cast<float>(textureSize.x) * (1.f - easedProgress)));

    window->draw(nextSprite);

    frameSprite.setTextureRect(sf::IntRect(
        {0, 0},
        {visibleWidth, static_cast<int>(textureSize.y)}));
    window->draw(frameSprite);

    const float imageHeight =
        static_cast<float>(textureSize.y) * scale.y;
    const float imageTop = frameSprite.getPosition().y;
    const float pageEdge =
        frameSprite.getPosition().x + static_cast<float>(visibleWidth) * scale.x;
    const float foldWidth = 22.f;
    constexpr std::size_t FoldSegments = 24;
    sf::VertexArray fold(sf::PrimitiveType::TriangleStrip, (FoldSegments + 1) * 2);

    for (std::size_t i = 0; i <= FoldSegments; ++i)
    {
        const float yRatio =
            static_cast<float>(i) / static_cast<float>(FoldSegments);
        const float y = imageTop + imageHeight * yRatio;
        const float curve = std::sin(yRatio * 3.14159265f) * 5.f;
        const float edge = pageEdge + curve;
        const std::size_t vertex = i * 2;

        fold[vertex].position = {edge - foldWidth, y};
        fold[vertex].color = sf::Color(0, 0, 0, 0);
        fold[vertex + 1].position = {edge + 2.f, y};
        fold[vertex + 1].color = sf::Color(35, 25, 20, 150);
    }

    window->draw(fold);
}
