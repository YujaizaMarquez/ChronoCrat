#pragma once

#include "include/State.hpp"
#include <SFML/Graphics.hpp>
#include <string>
#include <array.hpp>

class CreditsState final : public State
{
public:
    CreditsState(sf::RenderWindow* window, Game* game);

    void update(float deltaTime) override;
    void handleEvent(sf::Event& event) override;
    void draw() override;

private:
    struct FloatingClock
    {
        sf::Vector2f baseNormalizedPos;
        float radius;
        float bobAmplitude;
        float bobSpeed;
        float bobPhase;
        float swayAmplitude;
        float swaySpeed;
        float hourAngle;
        float minuteAngle;
        float secondAngle;
        float hourSpeed;
        float minuteSpeed;
        float secondSpeed;
        int depthLayer; // 0: fondo, 1: medio, 2: primer plano
        bool hasPendulum;
        bool hasGear;
        float gearAngle;
        float gearSpeed;
        sf::Color rimColor;
        sf::Color faceColor;
        sf::Color handColor;
    };

    struct DustParticle
    {
        sf::Vector2f normalizedPos;
        float riseSpeed;
        float radius;
        float twinklePhase;
    };

    struct CreditLine
    {
        std::string text;
        float pixelSize;
        float spacingAfter;
        sf::Color color;
    };

    Designar::DynArray<FloatingClock> clocks;
    Designar::DynArray<DustParticle> particles;
    Designar::DynArray<CreditLine> lines;

    float elapsedTime = 0.f;
    float scrollY = 0.f;
    float totalCreditsHeight = 0.f;
    bool ignoreEnterUntilRelease = false;
    bool exitRequested = false;

    void initializeScene();
    void initializeCredits();
    void requestReturnToMenu();
    void startReturnTransition();
    void drawBackground(const sf::Vector2u& winSize);
    void drawClock(const FloatingClock& clock, const sf::Vector2u& winSize);
    void drawPixelText(
        const std::string& text,
        const sf::Vector2f& center,
        float pixelSize,
        const sf::Color& color);
};