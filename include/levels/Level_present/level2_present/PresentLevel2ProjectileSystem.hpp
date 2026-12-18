#pragma once

#include <SFML/Graphics.hpp>

#include <functional>
#include <vector>

class EnemyEncounterManager;
class MaduroBoss;
class Player;
class Weapon;

class PresentLevel2ProjectileSystem
{
public:
    inline static constexpr char RocketLauncherId[] = "rocket_launcher";

    void setExplosionCallback(std::function<void()> callback);
    void setProjectileHitCallback(std::function<void()> callback);
    static bool isRocketLauncher(const Weapon& weapon);

    void spawnRocket(const sf::Vector2f& position, float direction);
    void spawnEnemyProjectile(
        const sf::Vector2f& start,
        const sf::Vector2f& target,
        float speedMap,
        float radiusMap,
        int damage,
        bool homesIn,
        const sf::Color& color,
        float worldScale,
        float lifetime = 2.5f,
        bool glowing = false);
    void addExplosion(
        const sf::Vector2f& position,
        float duration,
        float radiusMap);

    void updateRockets(
        float deltaTime,
        float worldScale,
        const sf::FloatRect& worldBounds,
        MaduroBoss& boss,
        const EnemyEncounterManager& enemyManager);
    void updateEnemyProjectiles(
        float deltaTime,
        Player& player,
        const sf::FloatRect& playerHurtbox,
        const sf::Vector2f& playerCenter,
        const sf::FloatRect& worldBounds);
    void updateExplosions(float deltaTime);
    void clearEnemyProjectiles();
    void drawEnemyProjectiles(sf::RenderWindow& window) const;
    void draw(sf::RenderWindow& window, float worldScale) const;

private:
    struct Rocket
    {
        sf::Vector2f position;
        float velocityX = 0.f;
        float remainingLifetime = 1.6f;
    };

    struct EnemyProjectile
    {
        sf::Vector2f position;
        sf::Vector2f velocity;
        float remainingLifetime = 2.5f;
        float radius = 6.f;
        int damage = 8;
        bool homesIn = false;
        sf::Color color = sf::Color(255, 220, 90);
        bool glowing = false;
    };

    struct Explosion
    {
        sf::Vector2f position;
        float age = 0.f;
        float duration = 0.45f;
        float radiusMap = 120.f;
    };

    std::vector<Rocket> rockets;
    std::vector<EnemyProjectile> enemyProjectiles;
    std::vector<Explosion> explosions;
    std::function<void()> explosionCallback;
    std::function<void()> projectileHitCallback;
};
