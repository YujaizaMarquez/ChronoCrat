#pragma once

#include "include/State.hpp"
#include <string>
#include <vector>

class VideoIntroState final : public State
{
public:
    enum class Completion
    {
        StartNewGame,
        Credits
    };

    VideoIntroState(sf::RenderWindow* window, Game* game);
    VideoIntroState(
        sf::RenderWindow* window,
        Game* game,
        const std::string& imageDirectory,
        Completion completion);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    sf::Texture frameTexture;
    sf::Sprite frameSprite;
    sf::Texture nextTexture;
    sf::Sprite nextSprite;
    std::vector<std::string> imagePaths;
    std::size_t currentImageIndex = 0;
    Completion completion = Completion::StartNewGame;
    float transitionTimer = 0.f;
    bool transitioning = false;
    bool advanceQueued = false;
    bool startingGame = false;

    bool loadCurrentImage();
    void fitSprite(sf::Sprite& sprite, const sf::Texture& texture) const;
    void beginPageTurn();
    void advanceImage();
    void finishSequence();
};
