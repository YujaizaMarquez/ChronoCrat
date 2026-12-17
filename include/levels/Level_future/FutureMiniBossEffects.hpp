#pragma once

#include <array.hpp>
#include <SFML/Graphics.hpp>

class FutureMiniBossEffects
{
public:
    void initializePlayerHealth(int playerHealth);
    void addExplosion(
        const sf::Vector2f& position,
        float duration,
        float maximumRadius);
    void triggerScreenFlash(const sf::Color& color, float duration);
    void update(
        float deltaTime,
        int playerHealth,
        bool detectPlayerDamage);
    void drawWorldEffects(sf::RenderWindow& window) const;
    void drawScreenEffects(sf::RenderWindow& window) const;

private:
    struct ExplosionEffect
    {
        sf::Vector2f position;
        float timer = 0.f;
        float duration = 0.42f;
        float maxRadius = 90.f;
    };

    Designar::DynArray<ExplosionEffect> explosions;
    int previousPlayerHp = 0;
    float damageFlashTimer = 0.f;
    sf::Color damageFlashColor{220, 30, 30};
    float screenFlashTimer = 0.f;
    sf::Color screenFlashColor{255, 240, 200};
};
