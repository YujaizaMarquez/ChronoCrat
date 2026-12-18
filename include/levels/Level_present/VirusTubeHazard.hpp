#pragma once

#include "include/Player.hpp"

#include <SFML/Graphics.hpp>
#include <vector>

class VirusTubeHazard
{
public:
    void initialize(float worldScale);
    void updateAnimation(float deltaTime);
    void applyDamageToPlayer(
        float deltaTime,
        Player& player,
        bool damageEnabled);
    void drawBehindPlayer(sf::RenderWindow& window) const;
    void drawInFrontOfPlayer(
        sf::RenderWindow& window,
        float playerWorldY) const;

private:
    sf::Texture texture;
    std::vector<sf::Sprite> tubes;
    int currentFrame = 0;
    float animationTimer = 0.f;
    float damageTimer = 0.f;
};
