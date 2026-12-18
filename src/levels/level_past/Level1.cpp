#include "include/levels/level_past/Level1.hpp"
#include "include/GameConfig.hpp"
#include "include/levels/level_past/Level1EncounterDirector.hpp"
#include "include/managers/CombatHudRenderer.hpp"
#include "include/item/Weapon.hpp"
#include <algorithm>
#include "include/item/Medkit.hpp"
#include <cmath>
#include <cstdint>
#include <memory>
#include <utility>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::Level1::MapImageHeight;
}
LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::Level1::MapImageWidth * scale,
            GameConfig::Level1::MapImageHeight * scale
        }
    };
}
}

Level1::Level1(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::Level1::BackgroundPath,
          Level1EncounterDirector::createEncounters(window),
          getWorldBounds(window))
{
    enemyEncounterManager.setProjectileHitCallback(
        [this]()
        {
            playSoundEffect("damage");
        });
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    const float scale = getWorldScale(window);
    collisionSystem.configure(
        worldBounds,
        GameConfig::Level1::BodyHalfWidth,
        GameConfig::Level1::BodyHeight,
        GameConfig::Level1::WalkableMinimumMapY * scale,
        GameConfig::Level1::WalkableMaximumMapY * scale);
    collisionSystem.initializeFromObstacles(
        GameConfig::Level1::CollisionObstacles.data(),
        GameConfig::Level1::CollisionObstacles.size(),
        scale);
    player.setPosition({
        GameConfig::Level1::PlayerStartMapX * scale,
        GameConfig::Level1::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::Level1::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::Level1::PlayerAttackDamage,
        GameConfig::Level1::PlayerAttackRange,
        GameConfig::Level1::PlayerAttackCooldown);

    for (const GameConfig::MapPoint& coin : GameConfig::Level1::CoinPositions)
    {
        addWorldCoin({coin.x * scale, coin.y * scale});
    }

    auto firstWorldWeapon = std::make_unique<Weapon>();
    firstWorldWeapon->setPosition({
        player.getPosition().x + GameConfig::Level1::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::Level1::WeaponSpawnOffsetY
    });
    addWorldItem(std::move(firstWorldWeapon));

    auto secondWorldWeapon = std::make_unique<Weapon>();
    secondWorldWeapon->setPosition({
        GameConfig::Level1::SecondWeaponSpawnMapX * scale,
        GameConfig::Level1::SecondWeaponSpawnMapY * scale
    });
    addWorldItem(std::move(secondWorldWeapon));
    setItemPickupRadius(GameConfig::Level1::WeaponPickupRadius);
    addEnemyDropRule(35, []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(15, []() { return std::make_unique<Weapon>(); });
}


Player& Level1::getPlayer()
{
    return player;
}

sf::Vector2f Level1::getPlayerPosition() const
{
    return player.getPosition();
}

void Level1::handleLevelEvent(sf::Event&)
{
}

void Level1::updateLevel(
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
            return;
        }
    updateBattleEffects(deltaTime);
    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
        return;
    }

    playerWeaponSystem.updateWeapon(
        player,
        deltaTime,
        weaponSystemConfig,
        !playerDefeated,
        {},
        [this]()
        {
            playSoundEffect("shoot");
        });

    enemyEncounterManager.updateEncounterEnemies(
        deltaTime,
        player,
        collisionSystem,
        activeArenaBounds,
        {
            GameConfig::Level1::EnemyEntryArrivalDistance,
            false,
            false
        },
        {},
        [this](Enemy& enemy)
        {
            spawnEnemyDrop(enemy.getPosition());
        });
    enemyEncounterManager.updateLooseEnemies(
        deltaTime,
        player,
        collisionSystem);
    encounterDirector.updateBossReinforcements(
        deltaTime,
        enemyEncounterManager,
        collisionSystem,
        window);
    Designar::DynArray<Entity*> projectileTargets;
    const auto& encounterEnemies = enemyEncounterManager.getEncounterEnemies();
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    projectileTargets.reserve(encounterEnemies.size() + looseEnemies.size());
    for (std::size_t index = 0; index < encounterEnemies.size(); ++index)
    {
        projectileTargets.append(encounterEnemies[index].get());
    }
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        projectileTargets.append(looseEnemies[index].get());
    }
    playerWeaponSystem.updateProjectiles(
        deltaTime,
        projectileTargets,
        collisionSystem.getProjectileAreas(),
        collisionSystem.getWorldBounds(),
        {},
        [this]()
        {
            playSoundEffect("damage");
        });

    if (const std::optional<int> completedEncounter =
            enemyEncounterManager.completeEncounterIfEmpty())
    {
        completeEncounter(*completedEncounter);
        encounterDirector.resetReinforcements();
        if (areAllEncountersCompleted() && !levelCompleted)
        {
            levelCompleted = true;
            triggerVictory();
        }
    }
}

void Level1::drawWorld()
{
    drawBackgroundExplosions();

    player.draw(*window);
    playerWeaponSystem.drawEquippedWeapon(
        player,
        *window,
        weaponSystemConfig);

    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        enemies[index]->draw(*window);
    }
    const auto& looseEnemies = enemyEncounterManager.getLooseEnemies();
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        looseEnemies[index]->draw(*window);
    }

    playerWeaponSystem.drawProjectiles(*window);

    drawArtilleryEffects();
    drawWarFog();
}

void Level1::updateBattleEffects(float deltaTime)
{
    const float dt = std::max(0.f, deltaTime);
    const float scale = getWorldScale(window);
    fogTimer += dt;
    backgroundExplosionTimer -= dt;
    artilleryTimer -= dt;

    if (backgroundExplosionTimer <= 0.f)
    {
        std::uniform_real_distribution<float> horizontalOffset(-650.f, 650.f);
        std::uniform_real_distribution<float> backgroundY(
            GameConfig::Level1::BattlefieldEffectMinimumMapY,
            GameConfig::Level1::WalkableMaximumMapY - 18.f);
        const sf::Vector2f playerPosition = player.getPosition();
        backgroundExplosions.append({
            {
                std::clamp(
                    playerPosition.x + horizontalOffset(randomEngine) * scale,
                    worldBounds.position.x,
                    worldBounds.position.x + worldBounds.size.x),
                backgroundY(randomEngine) * scale
            },
            0.f
        });
        playSoundEffect("explosion");

        std::uniform_real_distribution<float> nextExplosionInterval(
            GameConfig::Level1::BackgroundExplosionMinimumInterval,
            GameConfig::Level1::BackgroundExplosionMaximumInterval);
        backgroundExplosionTimer = nextExplosionInterval(randomEngine);
    }

    if (artilleryTimer <= 0.f)
    {
        const sf::Vector2f playerPosition = player.getPosition();
        std::uniform_real_distribution<float> horizontalOffset(-230.f, 230.f);
        std::uniform_real_distribution<float> targetY(
            GameConfig::Level1::BattlefieldEffectMinimumMapY,
            GameConfig::Level1::WalkableMaximumMapY - 18.f);
        incomingShells.append({
            {
                std::clamp(
                    playerPosition.x + horizontalOffset(randomEngine) * scale,
                    worldBounds.position.x + GameConfig::Level1::BodyHalfWidth,
                    worldBounds.position.x + worldBounds.size.x -
                        GameConfig::Level1::BodyHalfWidth),
                targetY(randomEngine) * scale
            },
            0.f
        });

        std::uniform_real_distribution<float> nextArtilleryInterval(
            GameConfig::Level1::ArtilleryMinimumInterval,
            GameConfig::Level1::ArtilleryMaximumInterval);
        artilleryTimer = nextArtilleryInterval(randomEngine);
    }

    for (std::size_t index = 0; index < backgroundExplosions.size();)
    {
        BackgroundExplosion& explosion = backgroundExplosions[index];
        explosion.age += dt;
        if (explosion.age >= GameConfig::Level1::BackgroundExplosionDuration)
        {
            backgroundExplosions.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }

    const float shellDuration =
        GameConfig::Level1::ArtilleryWarningDuration +
        GameConfig::Level1::ArtilleryFallDuration;
    for (std::size_t index = 0; index < incomingShells.size();)
    {
        IncomingShell& shell = incomingShells[index];
        shell.age += dt;
        if (shell.age < shellDuration)
        {
            ++index;
            continue;
        }

        const sf::Vector2f difference = player.getPosition() - shell.target;
        const float distanceSquared =
            difference.x * difference.x + difference.y * difference.y;
        const float impactRadius =
            GameConfig::Level1::ArtilleryImpactRadius * scale;
        if (distanceSquared <= impactRadius * impactRadius)
        {
            player.takeHazardDamage(
                GameConfig::Level1::ArtilleryImpactDamage);
        }

        playSoundEffect("explosion");
        impactSites.append({
            shell.target,
            GameConfig::Level1::ArtilleryFireDuration,
            GameConfig::Level1::ArtilleryScorchDuration,
            GameConfig::Level1::ArtilleryFireDamageInterval
        });
        incomingShells.remove_pos(index);
    }

    for (std::size_t index = 0; index < impactSites.size();)
    {
        ImpactSite& site = impactSites[index];
        site.scorchRemaining -= dt;
        site.fireRemaining = std::max(0.f, site.fireRemaining - dt);
        site.fireDamageTimer -= dt;

        if (site.fireRemaining > 0.f && site.fireDamageTimer <= 0.f)
        {
            const sf::Vector2f difference = player.getPosition() - site.position;
            const float distanceSquared =
                difference.x * difference.x + difference.y * difference.y;
            const float fireRadius =
                GameConfig::Level1::ArtilleryFireRadius * scale;
            if (distanceSquared <= fireRadius * fireRadius)
            {
                player.takeHazardDamage(
                    GameConfig::Level1::ArtilleryFireDamage);
            }
            site.fireDamageTimer =
                GameConfig::Level1::ArtilleryFireDamageInterval;
        }

        if (site.scorchRemaining <= 0.f)
        {
            impactSites.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }
}

void Level1::drawBackgroundExplosions()
{
    const float scale = getWorldScale(window);
    for (std::size_t index = 0; index < backgroundExplosions.size(); ++index)
    {
        const BackgroundExplosion& explosion = backgroundExplosions[index];
        const float progress = std::clamp(
            explosion.age / GameConfig::Level1::BackgroundExplosionDuration,
            0.f,
            1.f);
        const float fade = 1.f - progress;

        if (progress < 0.22f)
        {
            const float flashProgress = progress / 0.22f;
            const float radius = (20.f + 95.f * flashProgress) * scale;
            sf::CircleShape flash(radius);
            flash.setOrigin({radius, radius});
            flash.setPosition(explosion.position);
            flash.setFillColor(sf::Color(
                255,
                166,
                70,
                static_cast<std::uint8_t>(150.f * (1.f - flashProgress))));
            window->draw(flash);
        }

        for (int puffIndex = 0; puffIndex < 4; ++puffIndex)
        {
            const float puffProgress = std::clamp(
                progress * 0.9f + static_cast<float>(puffIndex) * 0.08f,
                0.f,
                1.f);
            const float radius = (24.f + puffProgress * 38.f) * scale;
            const float horizontalOffset =
                (static_cast<float>(puffIndex) - 1.5f) * 34.f * scale;
            const float verticalOffset =
                (-15.f - puffProgress * 72.f +
                 std::sin(explosion.age * 4.f + puffIndex) * 8.f) * scale;
            sf::CircleShape smoke(radius);
            smoke.setOrigin({radius, radius});
            smoke.setPosition({
                explosion.position.x + horizontalOffset,
                explosion.position.y + verticalOffset
            });
            smoke.setFillColor(sf::Color(
                71,
                61,
                55,
                static_cast<std::uint8_t>(std::clamp(
                    85.f * fade * (1.f - puffProgress * 0.35f),
                    0.f,
                    255.f))));
            window->draw(smoke);
        }
    }
}

void Level1::drawArtilleryEffects()
{
    const float scale = getWorldScale(window);
    const float shellDuration =
        GameConfig::Level1::ArtilleryWarningDuration +
        GameConfig::Level1::ArtilleryFallDuration;

    for (const ImpactSite& site : impactSites)
    {
        const float scorchRadius =
            GameConfig::Level1::ArtilleryFireRadius * 0.9f * scale;
        sf::CircleShape scorch(scorchRadius);
        scorch.setOrigin({scorchRadius, scorchRadius});
        scorch.setScale({1.35f, 0.28f});
        scorch.setPosition(site.position);
        scorch.setFillColor(sf::Color(30, 25, 22, 145));
        window->draw(scorch);

        if (site.fireRemaining <= 0.f)
        {
            continue;
        }

        const float flicker = std::sin(fogTimer * 13.f + site.position.x) * 5.f;
        for (int flameIndex = 0; flameIndex < 3; ++flameIndex)
        {
            const float flameHeight =
                (24.f + 5.f * static_cast<float>(flameIndex) + flicker) * scale;
            sf::CircleShape flame(flameHeight * 0.5f);
            flame.setOrigin({flameHeight * 0.5f, flameHeight * 0.5f});
            flame.setScale({0.52f, 1.25f});
            flame.setPosition({
                site.position.x +
                    (static_cast<float>(flameIndex) - 1.f) * 28.f * scale,
                site.position.y - flameHeight * 0.42f
            });
            flame.setFillColor(
                flameIndex == 1
                    ? sf::Color(255, 184, 67, 220)
                    : sf::Color(233, 78, 35, 205));
            window->draw(flame);
        }
    }

    for (const IncomingShell& shell : incomingShells)
    {
        if (shell.age < GameConfig::Level1::ArtilleryWarningDuration)
        {
            const float pulse = 0.72f +
                0.28f * std::sin(shell.age * 15.f);
            const float radius =
                GameConfig::Level1::ArtilleryImpactRadius * scale * pulse;
            sf::CircleShape warning(radius);
            warning.setOrigin({radius, radius});
            warning.setPosition(shell.target);
            warning.setFillColor(sf::Color::Transparent);
            warning.setOutlineThickness(std::max(2.f, 3.f * scale));
            warning.setOutlineColor(sf::Color(255, 72, 35, 205));
            window->draw(warning);
            continue;
        }

        const float fallProgress = std::clamp(
            (shell.age - GameConfig::Level1::ArtilleryWarningDuration) /
                GameConfig::Level1::ArtilleryFallDuration,
            0.f,
            1.f);
        const float shellY =
            shell.target.y - (520.f * (1.f - fallProgress) + 18.f) * scale;
        sf::RectangleShape trail({5.f * scale, 74.f * scale});
        trail.setOrigin({2.5f * scale, 0.f});
        trail.setPosition({shell.target.x, shellY - 67.f * scale});
        trail.setFillColor(sf::Color(255, 105, 35, 135));
        window->draw(trail);

        const float radius = 9.f * scale;
        sf::CircleShape projectile(radius);
        projectile.setOrigin({radius, radius});
        projectile.setPosition({shell.target.x, shellY});
        projectile.setFillColor(sf::Color(255, 205, 107));
        projectile.setOutlineThickness(std::max(1.f, 2.f * scale));
        projectile.setOutlineColor(sf::Color(128, 45, 28));
        window->draw(projectile);
    }
}

void Level1::drawWarFog()
{
    window->setView(window->getDefaultView());
    const sf::Vector2u windowSize = window->getSize();
    const float width = static_cast<float>(windowSize.x);
    const float height = static_cast<float>(windowSize.y);

    sf::RectangleShape colorGrade({width, height});
    colorGrade.setFillColor(sf::Color(40, 35, 30, 20));
    window->draw(colorGrade);

    const auto drawFogBand = [this, width](
                                 float top,
                                 float bottom,
                                 std::uint8_t alpha)
    {
        sf::VertexArray band(sf::PrimitiveType::TriangleStrip, 4);
        band[0].position = {0.f, top};
        band[0].color = sf::Color(116, 108, 99, 0);
        band[1].position = {0.f, bottom};
        band[1].color = sf::Color(116, 108, 99, alpha);
        band[2].position = {width, top};
        band[2].color = sf::Color(116, 108, 99, 0);
        band[3].position = {width, bottom};
        band[3].color = sf::Color(116, 108, 99, alpha);
        window->draw(band);
    };

    drawFogBand(height * 0.20f, height * 0.58f, 24);
    drawFogBand(height * 0.55f, height * 0.95f, 39);

    const float cloudDrift = std::fmod(
        fogTimer * 12.f,
        std::max(1.f, width * 0.25f));
    for (int cloudIndex = 0; cloudIndex < 5; ++cloudIndex)
    {
        const float centerX = std::fmod(
            width * static_cast<float>(cloudIndex) * 0.25f +
                cloudDrift + width,
            std::max(1.f, width));
        const float centerY =
            height * (cloudIndex % 2 == 0 ? 0.13f : 0.20f) +
            std::sin(fogTimer * 0.18f + cloudIndex) * height * 0.012f;
        const float cloudRadius =
            height * (cloudIndex % 2 == 0 ? 0.31f : 0.34f);

        for (int lobeIndex = 0; lobeIndex < 3; ++lobeIndex)
        {
            const float lobeRadius =
                cloudRadius * (lobeIndex == 1 ? 1.f : 0.76f);
            sf::CircleShape cloud(lobeRadius);
            cloud.setOrigin({lobeRadius, lobeRadius});
            cloud.setScale({1.7f, 0.9f});
            cloud.setPosition({
                centerX +
                    (static_cast<float>(lobeIndex) - 1.f) *
                        cloudRadius * 0.82f,
                centerY - (lobeIndex == 1 ? 0.f : cloudRadius * 0.12f)
            });
            cloud.setFillColor(sf::Color(
                177,
                169,
                158,
                static_cast<std::uint8_t>(lobeIndex == 1 ? 24 : 18)));
            window->draw(cloud);
        }
    }

    const float drift = std::fmod(fogTimer * 24.f, std::max(1.f, width));
    for (int particleIndex = 0; particleIndex < 26; ++particleIndex)
    {
        const float baseX =
            static_cast<float>((particleIndex * 173) % 997) / 997.f * width;
        const float x = std::fmod(
            baseX + drift + width,
            std::max(1.f, width));
        const float baseY =
            static_cast<float>((particleIndex * 97) % 101) / 100.f * height;
        const float y = baseY +
            std::sin(fogTimer * 0.7f + particleIndex) * height * 0.018f;
        const float radius = 1.5f + static_cast<float>(particleIndex % 3);

        sf::CircleShape dust(radius);
        dust.setOrigin({radius, radius});
        dust.setScale({2.6f, 0.75f});
        dust.setPosition({x, y});
        dust.setFillColor(sf::Color(
            211,
            194,
            164,
            static_cast<std::uint8_t>(24 + particleIndex % 24)));
        window->draw(dust);
    }

    window->setView(getCameraView());
}

void Level1::drawHud()
{
    const sf::Vector2u windowSize = window->getSize();
    const sf::Vector2f healthBarSize(
        GameConfig::Level1::HealthBarWidth,
        GameConfig::Level1::HealthBarHeight);
    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        GameConfig::Level1::HealthBarBackground,
        GameConfig::Level1::PlayerHealthBarColor);
    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    if (!enemies.is_empty())
    {
        CombatHudRenderer::drawHealthBar(
            *window,
            {static_cast<float>(windowSize.x) -
                 GameConfig::Level1::EnemyHealthBarRightOffset,
             GameConfig::Level1::HealthBarMargin},
            healthBarSize,
            enemies[0]->getHp(),
            enemies[0]->getMaxHp(),
            GameConfig::Level1::HealthBarBackground,
            GameConfig::Level1::EnemyHealthBarColor);
    }

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }
}

void Level1::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (encounterDirector.spawnEncounter(
            encounterIndex,
            encounter,
            enemyEncounterManager,
            collisionSystem,
            window) ==
        Level1EncounterDirector::SpawnResult::CompletedImmediately)
    {
        completeEncounter(encounterIndex);
    }
}
