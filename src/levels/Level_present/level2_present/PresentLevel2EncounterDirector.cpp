#include "include/levels/Level_present/level2_present/PresentLevel2EncounterDirector.hpp"

#include "include/Player.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace
{
constexpr float Pi = 3.14159265359f;
constexpr float AmbushRingRadiusX = 185.f;
constexpr float AmbushRingRadiusY = 75.f;
constexpr float AmbushWorldMargin = 90.f;
constexpr float ShieldWorldMarginLeft = 80.f;
constexpr float ShieldWorldMarginRight = 48.f;
constexpr float ShieldSpawnOffsetX = 190.f;
constexpr float ShieldSpawnOffsetY = 70.f;
}

PresentLevel2EncounterDirector::PresentLevel2EncounterDirector(
    const Config& newConfig)
    : config(newConfig)
{
    if (newConfig.mapWidth <= 0.f ||
        newConfig.walkableMinimumY > newConfig.walkableMaximumY ||
        newConfig.shieldFormationSlots == 0)
    {
        throw std::invalid_argument(
            "La configuracion del director de encuentros no es valida");
    }

    guardTextures.load();
}

void PresentLevel2EncounterDirector::setShieldGuardProjectileCallback(
    PresentGuard::ProjectileCallback callback)
{
    shieldGuardProjectileCallback = std::move(callback);
}

void PresentLevel2EncounterDirector::spawnAmbushGuards(
    EnemyEncounterManager& enemyManager,
    float worldScale,
    float centerMapX,
    std::size_t count)
{
    if (count == 0)
    {
        return;
    }

    for (std::size_t index = 0; index < count; ++index)
    {
        auto guard = std::make_unique<PresentGuard>(
            PresentGuard::Role::AmbushMelee,
            guardTextures,
            worldScale);

        const float angle =
            (2.f * Pi * static_cast<float>(index)) /
            static_cast<float>(count);
        const float mapX = std::clamp(
            centerMapX + std::cos(angle) * AmbushRingRadiusX,
            AmbushWorldMargin,
            config.mapWidth - AmbushWorldMargin);
        const float mapY = std::clamp(
            config.ambushCenterY + std::sin(angle) * AmbushRingRadiusY,
            config.walkableMinimumY,
            config.walkableMaximumY);
        guard->setPosition({mapX * worldScale, mapY * worldScale});
        enemyManager.addLooseEnemy(std::move(guard));
    }
}

void PresentLevel2EncounterDirector::prepareGuardForUpdate(
    Enemy& enemy,
    const sf::Vector2f& bossPosition,
    float worldScale,
    const sf::FloatRect& worldBounds) const
{
    PresentGuard* guard = dynamic_cast<PresentGuard*>(&enemy);
    if (guard != nullptr &&
        guard->getRole() == PresentGuard::Role::ShieldFormation)
    {
        guard->updateFormationTarget(getMaduroFormationPosition(
            guard->getFormationSlot(),
            bossPosition,
            worldScale,
            worldBounds));
    }
}

std::size_t PresentLevel2EncounterDirector::getActiveShieldGuardCount(
    const EnemyEncounterManager& enemyManager) const
{
    std::size_t activeShieldCount = 0;
    const auto& enemies = enemyManager.getLooseEnemies();
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        const PresentGuard* guard =
            dynamic_cast<const PresentGuard*>(enemies[index].get());
        if (guard != nullptr &&
            guard->getRole() == PresentGuard::Role::ShieldFormation &&
            guard->getHp() > 0)
        {
            ++activeShieldCount;
        }
    }

    return activeShieldCount;
}

void PresentLevel2EncounterDirector::updateMaduroEncounter(
    float worldScale,
    Player& player,
    EnemyEncounterManager& enemyManager,
    const sf::FloatRect& worldBounds)
{
    MaduroBoss* boss =
        dynamic_cast<MaduroBoss*>(enemyManager.getBossEnemy());
    if (boss == nullptr)
    {
        throw std::logic_error(
            "Maduro no está registrado en EnemyEncounterManager");
    }

    const sf::Vector2f difference =
        player.getPosition() - boss->getPosition();
    const float distance = std::hypot(difference.x, difference.y);

    if (!boss->isEncounterActive() &&
        distance <= config.maduroTriggerDistance * worldScale)
    {
        boss->activateEncounter();
        spawnMaduroShieldRing(
            enemyManager,
            *boss,
            worldScale,
            worldBounds,
            false);
    }

    boss->setActiveShieldGuardCount(
        getActiveShieldGuardCount(enemyManager));

    if (boss->consumeReinforcementRequest())
    {
        spawnMaduroShieldRing(
            enemyManager,
            *boss,
            worldScale,
            worldBounds,
            true);
    }

    if (boss->isEscaping())
    {
        enemyManager.clearLooseEnemies();
    }
}

sf::Vector2f PresentLevel2EncounterDirector::getMaduroFormationPosition(
    std::size_t slot,
    const sf::Vector2f& bossPosition,
    float worldScale,
    const sf::FloatRect& worldBounds) const
{
    const float angle =
        Pi + (2.f * Pi * static_cast<float>(slot)) /
                 static_cast<float>(config.shieldFormationSlots);
    return {
        std::clamp(
            bossPosition.x +
                std::cos(angle) * config.shieldRingRadiusX * worldScale,
            worldBounds.position.x + ShieldWorldMarginLeft * worldScale,
            worldBounds.position.x + worldBounds.size.x -
                ShieldWorldMarginRight * worldScale),
        std::clamp(
            bossPosition.y +
                std::sin(angle) * config.shieldRingRadiusY * worldScale,
            config.walkableMinimumY * worldScale,
            config.walkableMaximumY * worldScale)
    };
}

void PresentLevel2EncounterDirector::spawnMaduroShieldRing(
    EnemyEncounterManager& enemyManager,
    const MaduroBoss& boss,
    float worldScale,
    const sf::FloatRect& worldBounds,
    bool fillEmptyOnly)
{
    std::vector<bool> occupied(config.shieldFormationSlots, false);
    if (fillEmptyOnly)
    {
        const auto& enemies = enemyManager.getLooseEnemies();
        for (std::size_t index = 0; index < enemies.size(); ++index)
        {
            const PresentGuard* guard =
                dynamic_cast<const PresentGuard*>(enemies[index].get());
            if (guard != nullptr &&
                guard->getRole() == PresentGuard::Role::ShieldFormation &&
                guard->getHp() > 0 &&
                guard->getFormationSlot() < occupied.size())
            {
                occupied[guard->getFormationSlot()] = true;
            }
        }
    }

    for (std::size_t slot = 0;
         slot < config.shieldFormationSlots;
         ++slot)
    {
        if (fillEmptyOnly && occupied[slot])
        {
            continue;
        }

        const sf::Vector2f target = getMaduroFormationPosition(
            slot,
            boss.getPosition(),
            worldScale,
            worldBounds);
        sf::Vector2f spawnPosition = target;

        if (fillEmptyOnly)
        {
            const sf::Vector2f direction = target - boss.getPosition();
            const float length =
                std::max(1.f, std::hypot(direction.x, direction.y));
            spawnPosition = {
                std::clamp(
                    target.x + direction.x / length *
                        ShieldSpawnOffsetX * worldScale,
                    worldBounds.position.x + ShieldWorldMarginLeft * worldScale,
                    worldBounds.position.x + worldBounds.size.x -
                        32.f * worldScale),
                std::clamp(
                    target.y + direction.y / length *
                        ShieldSpawnOffsetY * worldScale,
                    config.walkableMinimumY * worldScale,
                    config.walkableMaximumY * worldScale)
            };
        }

        auto guard = std::make_unique<PresentGuard>(
            PresentGuard::Role::ShieldFormation,
            guardTextures,
            worldScale);
        guard->setPosition(spawnPosition);
        guard->setFormationSlot(slot, target);
        guard->setStaggerCooldown(
            0.6f + 0.45f * static_cast<float>(slot));
        guard->setProjectileCallback(shieldGuardProjectileCallback);
        enemyManager.addLooseEnemy(std::move(guard));
    }
}
