#pragma once

#include "include/enemies/era2/MaduroBoss.hpp"
#include "include/enemies/era2/PresentGuard.hpp"
#include "include/managers/EnemyEncounterManager.hpp"

#include <cstddef>
#include <functional>

class Player;

class PresentLevel2EncounterDirector
{
public:
    struct Config
    {
        float mapWidth = 0.f;
        float walkableMinimumY = 0.f;
        float walkableMaximumY = 0.f;
        float ambushCenterY = 0.f;
        float maduroTriggerDistance = 0.f;
        float shieldRingRadiusX = 0.f;
        float shieldRingRadiusY = 0.f;
        std::size_t shieldFormationSlots = 0;
    };

    explicit PresentLevel2EncounterDirector(const Config& config);
    void setShieldGuardProjectileCallback(
        PresentGuard::ProjectileCallback callback);
    void spawnAmbushGuards(
        EnemyEncounterManager& enemyManager,
        float worldScale,
        float centerMapX,
        std::size_t count);
    void prepareGuardForUpdate(
        Enemy& enemy,
        const sf::Vector2f& bossPosition,
        float worldScale,
        const sf::FloatRect& worldBounds) const;
    void updateMaduroEncounter(
        float deltaTime,
        float worldScale,
        Player& player,
        MaduroBoss& boss,
        EnemyEncounterManager& enemyManager,
        const sf::FloatRect& worldBounds);

private:
    Config config;
    GuardTextures guardTextures;
    PresentGuard::ProjectileCallback shieldGuardProjectileCallback;

    sf::Vector2f getMaduroFormationPosition(
        std::size_t slot,
        const sf::Vector2f& bossPosition,
        float worldScale,
        const sf::FloatRect& worldBounds) const;
    std::size_t getActiveShieldGuardCount(
        const EnemyEncounterManager& enemyManager) const;
    void spawnMaduroShieldRing(
        EnemyEncounterManager& enemyManager,
        const MaduroBoss& boss,
        float worldScale,
        const sf::FloatRect& worldBounds,
        bool fillEmptyOnly);
};
