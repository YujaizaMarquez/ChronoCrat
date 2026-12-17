#pragma once

#include <SFML/Graphics.hpp>

class Player;

class GiantWorm
{
public:
    GiantWorm(
        const sf::Vector2f& position,
        float initialCycleTime,
        float worldScale);

    const sf::Vector2f& getPosition() const;
    bool update(float deltaTime, Player& player, bool canDamagePlayer);
    void drawBurrow(sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window) const;

private:
    sf::Vector2f position;
    float cycleTime;
    float playerDamageTimer = 0.f;
    float worldScale;

    float getExtension() const;
};
