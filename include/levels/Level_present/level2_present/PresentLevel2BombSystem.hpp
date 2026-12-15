#pragma once

#include <SFML/Graphics.hpp>

#include <vector>

class EnemyEncounterManager;
class MaduroBoss;
class Player;
class PresentLevel2ProjectileSystem;

class PresentLevel2BombSystem
{
public:
    void initialize(float worldScale);
    bool tryPickup(const Player& player, float worldScale);
    void throwBomb(
        const Player& player,
        const sf::Vector2f& playerCenter,
        float worldScale,
        const sf::FloatRect& worldBounds);
    void updateRespawn(
        float deltaTime,
        float worldScale,
        const Player& player,
        bool tankEncounterActive,
        const sf::FloatRect& worldBounds);
    void updateThrownBombs(
        float deltaTime,
        float worldScale,
        MaduroBoss& boss,
        const EnemyEncounterManager& enemyManager,
        PresentLevel2ProjectileSystem& projectileSystem);
    void drawPickups(
        sf::RenderWindow& window,
        const sf::Texture& texture,
        float worldScale) const;
    void drawThrownBombs(
        sf::RenderWindow& window,
        const sf::Texture& texture,
        float worldScale) const;
    int getCarriedCount() const;

private:
    struct Pickup
    {
        sf::Vector2f position;
    };

    struct ThrownBomb
    {
        sf::Vector2f start;
        sf::Vector2f target;
        sf::Vector2f position;
        float elapsed = 0.f;
        float flightDuration = 0.8f;
    };

    std::vector<Pickup> pickups;
    std::vector<ThrownBomb> thrownBombs;
    int carriedCount = 0;
    float respawnTimer = 0.f;
};
