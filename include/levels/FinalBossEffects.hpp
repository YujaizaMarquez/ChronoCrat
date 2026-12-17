#pragma once

#include <array.hpp>
#include <SFML/Graphics.hpp>

class FinalBossEffects
{
public:
    void initializePlayerHealth(int playerHealth);
    void addPortal(const sf::Vector2f& position, const sf::Color& color);
    void addShieldDrainPulse(
        const sf::Vector2f& start,
        const sf::Vector2f& end);
    void addExplosion(
        const sf::Vector2f& position,
        float duration,
        float maximumRadius);
    void triggerScreenFlash(const sf::Color& color, float duration);
    void clearPortals();
    void update(
        float deltaTime,
        int playerHealth,
        bool detectPlayerDamage);
    void drawPortals(sf::RenderWindow& window) const;
    void drawWorldEffects(sf::RenderWindow& window) const;
    void drawScreenEffects(sf::RenderWindow& window) const;

private:
    struct TemporalPortal
    {
        sf::Vector2f position;
        float timer = 0.f;
        float duration = 0.f;
        sf::Color color;
    };

    struct ShieldDrainPulse
    {
        sf::Vector2f start;
        sf::Vector2f end;
        float timer = 0.f;
        float duration = 0.35f;
    };

    struct ExplosionEffect
    {
        sf::Vector2f position;
        float timer = 0.f;
        float duration = 0.45f;
        float maxRadius = 105.f;
    };

    Designar::DynArray<TemporalPortal> portals;
    Designar::DynArray<ShieldDrainPulse> shieldPulses;
    Designar::DynArray<ExplosionEffect> explosions;
    int previousPlayerHp = 0;
    float damageFlashTimer = 0.f;
    sf::Color damageFlashColor{220, 30, 30};
    float screenFlashTimer = 0.f;
    sf::Color screenFlashColor{120, 235, 255};
};
