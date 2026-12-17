#include "include/levels/Level_future/FutureLevel1.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/managers/CombatHudRenderer.hpp"
#include "include/item/Weapon.hpp"
#include "include/item/Medkit.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <random>
#include <utility>

namespace
{
PlayerWeaponSystem::Config makePlayerWeaponSystemConfig()
{
    return {
        GameConfig::FutureLevel1::PlayerBulletSpawnOffsetX,
        GameConfig::FutureLevel1::PlayerBulletSpawnOffsetY,
        GameConfig::FutureLevel1::PlayerBulletSpeed,
        GameConfig::FutureLevel1::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        GameConfig::FutureLevel1::EquippedWeaponFacingOffset,
        GameConfig::FutureLevel1::EquippedWeaponHeightOffset
    };
}

float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::FutureLevel1::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::FutureLevel1::MapImageWidth * scale,
            GameConfig::FutureLevel1::MapImageHeight * scale
        }
    };
}

}

FutureLevel1::FutureLevel1(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::FutureLevel1::BackgroundPath,
          FutureLevel1EncounterDirector::createEncounters(window),
          getWorldBounds(window))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(
        bounds.minimum,
        bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    std::array<
        GameConfig::CollisionObstacle,
        GameConfig::FutureLevel1::VehicleCollisionAreas.size()> collisionObstacles{};
    for (std::size_t index = 0;
         index < GameConfig::FutureLevel1::VehicleCollisionAreas.size();
         ++index)
    {
        GameConfig::Rect obstacle =
            GameConfig::FutureLevel1::VehicleCollisionAreas[index];
        // WorldCollisionSystem anchors its body at the entity's feet.
        obstacle.y -= GameConfig::FutureLevel1::FootHalfHeightMap;
        collisionObstacles[index] = {obstacle, true, false};
    }

    collisionSystem.configure(
        worldBounds,
        GameConfig::FutureLevel1::BodyHalfWidth * scale,
        GameConfig::FutureLevel1::FootHalfHeightMap * 2.f * scale,
        GameConfig::FutureLevel1::WalkableMinimumMapY * scale,
        GameConfig::FutureLevel1::WalkableMaximumMapY * scale);
    collisionSystem.initializeFromObstacles(
        collisionObstacles.data(),
        collisionObstacles.size(),
        scale);

    for (const GameConfig::MapPoint& coin :
         GameConfig::FutureLevel1::CoinPositions)
    {
        addWorldCoin({coin.x * scale, coin.y * scale});
    }

    player.setPosition({
        GameConfig::FutureLevel1::PlayerStartMapX * scale,
        GameConfig::FutureLevel1::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::FutureLevel1::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::FutureLevel1::PlayerAttackDamage,
        GameConfig::FutureLevel1::PlayerAttackRange,
        GameConfig::FutureLevel1::PlayerAttackCooldown);

    for (const auto& vent : GameConfig::FutureLevel1::RadioactiveVentPositions)
    {
        radioactiveVents.append({vent.mapX * scale, vent.mapY * scale});
    }
    previousPlayerHp = player.getHp();

    auto starterWeapon = std::make_unique<Weapon>();
    starterWeapon->setPosition({
        player.getPosition().x + GameConfig::FutureLevel1::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::FutureLevel1::WeaponSpawnOffsetY
    });
    addWorldItem(std::move(starterWeapon));
    setItemPickupRadius(GameConfig::FutureLevel1::WeaponPickupRadius);
    addEnemyDropRule(
        GameConfig::FutureLevel1::MedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FutureLevel1::WeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

Player& FutureLevel1::getPlayer()
{
    return player;
}

sf::Vector2f FutureLevel1::getPlayerPosition() const
{
    return player.getPosition();
}

void FutureLevel1::handleLevelEvent(sf::Event&)
{
}

void FutureLevel1::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const sf::Vector2f previousPlayerPosition = player.getPosition();
    player.update(deltaTime, !playerDefeated);
    collisionSystem.resolveMovement(
        player,
        previousPlayerPosition,
        activeArenaBounds);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
    }

    playerWeaponSystem.updateWeapon(
        player,
        deltaTime,
        makePlayerWeaponSystemConfig(),
        !playerDefeated);

    enemyEncounterManager.updateEncounterEnemies(
        deltaTime,
        player,
        collisionSystem,
        activeArenaBounds,
        EnemyEncounterManager::EntryBehavior{
            GameConfig::FutureLevel1::EnemyEntryArrivalDistance,
            false,
            false,
            true
        },
        {},
        [this](Enemy& enemy)
        {
            player.addExp(GameConfig::Robot::ExperienceReward);
            spawnEnemyDrop(enemy.getPosition());
        },
        [this](Enemy& enemy, Player& controlledPlayer)
        {
            if (!playerDefeated)
            {
                controlledPlayer.attackTarget(enemy);
            }
        });

    updatePlayerProjectiles(deltaTime);

    const int hpBeforeSteam = player.getHp();
    updateRadioactiveVents(deltaTime);
    const bool damagedBySteam = player.getHp() < hpBeforeSteam;

    if (player.getHp() < previousPlayerHp)
    {
        damageFlashColor = damagedBySteam
            ? sf::Color(90, 230, 70)
            : sf::Color(220, 30, 30);
        damageFlashTimer = 0.22f;
    }

    previousPlayerHp = player.getHp();
    damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);

    if (const std::optional<int> completedEncounter =
            enemyEncounterManager.completeEncounterIfEmpty())
    {
        completeEncounter(*completedEncounter);
        if (areAllEncountersCompleted() && !levelCompleted)
        {
            levelCompleted = true;
            triggerVictory();
        }
    }
}

void FutureLevel1::drawWorld()
{
    drawRadioactiveVents();

    // Ordenar jugador y enemigos de menor Y (fondo) a mayor Y (frente)
    Designar::DynArray<Entity*> renderOrder;
    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    renderOrder.reserve(enemies.size() + 1);
    renderOrder.append(&player);
    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        renderOrder.append(enemies[i].get());
    }

    for (std::size_t i = 1; i < renderOrder.size(); ++i)
    {
        Entity* key = renderOrder[i];
        std::size_t j = i;
        while (j > 0 && renderOrder[j - 1]->getPosition().y > key->getPosition().y)
        {
            renderOrder[j] = renderOrder[j - 1];
            --j;
        }
        renderOrder[j] = key;
    }

    for (std::size_t i = 0; i < renderOrder.size(); ++i)
    {
        renderOrder[i]->draw(*window);
        if (renderOrder[i] == &player)
        {
            playerWeaponSystem.drawEquippedWeapon(
                player,
                *window,
                makePlayerWeaponSystemConfig());
        }
    }

    playerWeaponSystem.drawProjectiles(*window);
}

void FutureLevel1::drawHud()
{
    const sf::Vector2u windowSize = window->getSize();
    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        sf::Color(30, 30, 30, 220),
        sf::Color(55, 190, 85));

    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    if (!enemies.is_empty())
    {
        const sf::Vector2f healthBarSize{
            GameConfig::CombatHud::PlayerHealthBarWidth,
            GameConfig::CombatHud::PlayerHealthBarHeight
        };
        const sf::Vector2f healthBarPosition{
            static_cast<float>(windowSize.x) -
                GameConfig::CombatHud::PlayerHealthBarX -
                healthBarSize.x,
            GameConfig::CombatHud::PlayerHealthBarY
        };
        CombatHudRenderer::drawHealthBar(
            *window,
            healthBarPosition,
            healthBarSize,
            enemies[0]->getHp(),
            enemies[0]->getMaxHp(),
            sf::Color(30, 30, 30, 220),
            sf::Color(200, 55, 45));
    }

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }

    if (damageFlashTimer > 0.f)
    {
        const auto alpha = static_cast<std::uint8_t>((damageFlashTimer / 0.22f) * 110.f);
        sf::RectangleShape flash({
            static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y)
        });
        flash.setFillColor(sf::Color(
            damageFlashColor.r,
            damageFlashColor.g,
            damageFlashColor.b,
            alpha));
        window->draw(flash);
    }
}

void FutureLevel1::updatePlayerProjectiles(float deltaTime)
{
    Designar::DynArray<Entity*> targets;
    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    targets.reserve(enemies.size());
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        targets.append(enemies[index].get());
    }

    playerWeaponSystem.updateProjectiles(
        deltaTime,
        targets,
        collisionSystem.getProjectileAreas(),
        worldBounds);
}

void FutureLevel1::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    encounterDirector.spawnEncounter(
        encounterIndex,
        encounter,
        enemyEncounterManager,
        collisionSystem,
        window);
}

void FutureLevel1::updateRadioactiveVents(float deltaTime)
{
    steamAnimTime += deltaTime;
    steamDamageTimer = std::max(0.f, steamDamageTimer - deltaTime);

    const float scale = getWorldScale(window);
    const float radiusX =
        GameConfig::FutureLevel1::SteamHazardRadiusXMap * scale;
    const float radiusY =
        GameConfig::FutureLevel1::SteamHazardRadiusYMap * scale;

    if (!playerDefeated && steamDamageTimer <= 0.f)
    {
        for (std::size_t i = 0; i < radioactiveVents.size(); ++i)
        {
            const sf::Vector2f diff = player.getPosition() - radioactiveVents[i];
            const float normX = diff.x / radiusX;
            const float normY = diff.y / radiusY;
            if (normX * normX + normY * normY <= 1.f)
            {
                player.takeHazardDamage(GameConfig::FutureLevel1::SteamDamage);
                steamDamageTimer = GameConfig::FutureLevel1::SteamDamageInterval;
                break;
            }
        }
    }

    for (std::size_t i = 0; i < steamParticles.size();)
    {
        SteamParticle& p = steamParticles[i];
        p.life += deltaTime;
        p.offset.y += p.velocityY * deltaTime;
        p.offset.x += (p.velocityX +
                       std::sin(steamAnimTime * 3.5f + p.phase) * 14.f * scale) *
                      deltaTime;

        if (p.life >= p.maxLife)
        {
            steamParticles.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }

    const std::size_t maxParticles = radioactiveVents.size() * 10;
    if (steamParticles.size() < maxParticles && !radioactiveVents.is_empty())
    {
        const std::size_t ventIndex = steamParticles.size() % radioactiveVents.size();
        const float seed =
            steamAnimTime * 19.7f + static_cast<float>(steamParticles.size()) * 2.3f;
        const float spread = std::sin(seed);
        const float variation = std::abs(std::cos(seed * 1.3f));

        steamParticles.append(SteamParticle{
            radioactiveVents[ventIndex],
            {spread * 28.f * scale, -4.f * scale},
            spread * 10.f * scale,
            -(42.f + variation * 36.f) * scale,
            (10.f + variation * 8.f) * scale,
            0.f,
            1.1f + variation * 0.7f,
            seed
        });
    }
}

void FutureLevel1::drawRadioactiveVents()
{
    const float scale = getWorldScale(window);

    for (std::size_t i = 0; i < radioactiveVents.size(); ++i)
    {
        const sf::Vector2f& pos = radioactiveVents[i];
        const float pulse =
            0.5f + 0.5f * std::sin(steamAnimTime * 4.5f + static_cast<float>(i) * 1.7f);

        const float outerRadius = (56.f + pulse * 10.f) * scale;
        sf::CircleShape outerGlow(outerRadius);
        outerGlow.setOrigin({outerRadius, outerRadius});
        outerGlow.setScale({1.f, 0.36f});
        outerGlow.setPosition(pos);
        outerGlow.setFillColor(sf::Color(
            90,
            235,
            65,
            static_cast<std::uint8_t>(45.f + pulse * 30.f)));
        window->draw(outerGlow);

        const float innerRadius = (32.f + pulse * 6.f) * scale;
        sf::CircleShape innerGlow(innerRadius);
        innerGlow.setOrigin({innerRadius, innerRadius});
        innerGlow.setScale({1.f, 0.35f});
        innerGlow.setPosition(pos);
        innerGlow.setFillColor(sf::Color(
            175,
            255,
            110,
            static_cast<std::uint8_t>(65.f + pulse * 35.f)));
        window->draw(innerGlow);
    }

    for (std::size_t i = 0; i < steamParticles.size(); ++i)
    {
        const SteamParticle& p = steamParticles[i];
        const float progress = std::clamp(p.life / p.maxLife, 0.f, 1.f);
        const float fadeIn = std::min(1.f, progress / 0.18f);
        const float fadeOut = 1.f - progress;
        const float alpha = fadeIn * fadeOut * 145.f;
        const float radius = p.baseRadius * (0.75f + progress * 1.25f);

        sf::CircleShape puff(radius);
        puff.setOrigin({radius, radius});
        puff.setPosition(p.origin + p.offset);
        puff.setFillColor(sf::Color(
            static_cast<std::uint8_t>(145.f - progress * 65.f),
            static_cast<std::uint8_t>(245.f - progress * 55.f),
            static_cast<std::uint8_t>(90.f - progress * 25.f),
            static_cast<std::uint8_t>(std::clamp(alpha, 0.f, 255.f))));
        window->draw(puff);
    }
}
