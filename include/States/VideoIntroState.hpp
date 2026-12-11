#pragma once

#include "include/State.hpp"
#include <string>

class VideoIntroState final : public State
{
public:
    VideoIntroState(sf::RenderWindow* window, Game* game);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    sf::Texture frameTexture;
    sf::Sprite frameSprite;
    int frameIndex = 1;
    float frameTimer = 0.f;
    bool startingGame = false;

    std::string getFramePath() const;
    bool loadCurrentFrame();
    void startGame();
};
