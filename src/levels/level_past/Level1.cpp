#include "levels/level_past/Level1.hpp"
#include "GameConfig.hpp"
#include "Soldier.hpp"
#include "item/Weapon.hpp"
#include <algorithm>
#include "item/Medkit.hpp"
#include <cmath>
#include <cstdint>
#include <stdexcept>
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

LevelEncounter createSoldierArena(
    const GameConfig::Level1::ArenaLayout& layout,
    float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::Wave,
        LevelEncounter::Trigger::AtPosition,
        layout.minimumMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    encounter.arenaBounds = LevelArenaBounds{
        layout.minimumMapX * scale,
        layout.maximumMapX * scale
    };

    const std::size_t columns = std::max<std::size_t>(
        1,
        static_cast<std::size_t>(
            std::ceil(std::sqrt(static_cast<float>(layout.soldierCount)))));
    const std::size_t rows =
        (layout.soldierCount + columns - 1) / columns;
    const float minimumSpawnX = layout.spawnMinimumMapX;
    const float maximumSpawnX = layout.spawnMaximumMapX;
    const float minimumSpawnY = layout.spawnMinimumMapY;
    const float maximumSpawnY = layout.spawnMaximumMapY;

    for (std::size_t index = 0;
         index < layout.soldierCount;
         ++index)
    {
        const std::size_t column = index % columns;
        const std::size_t row = index / columns;
        const float mapX = columns == 1
            ? (minimumSpawnX + maximumSpawnX) / 2.f
            : minimumSpawnX +
                  (maximumSpawnX - minimumSpawnX) *
                      static_cast<float>(column) /
                  static_cast<float>(columns - 1);
        const float mapY = rows == 1
            ? (minimumSpawnY + maximumSpawnY) / 2.f
            : minimumSpawnY +
                  (maximumSpawnY - minimumSpawnY) *
                      static_cast<float>(row) /
                  static_cast<float>(rows - 1);

        encounter.enemies.append({
            "soldier",
            {mapX * scale, mapY * scale}
        });
    }

    return encounter;
}

Designar::DynArray<LevelEncounter> createLevel1Encounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(createSoldierArena(GameConfig::Level1::FirstArena, scale));
    encounters.append(createSoldierArena(GameConfig::Level1::SecondArena, scale));
    encounters.append(createSoldierArena(GameConfig::Level1::ThirdArena, scale));

    LevelEncounter looseEnemies{
        LevelEncounter::Type::LooseEnemies,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::Level1::LooseEnemyTriggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    for (const GameConfig::MapPoint& position :
         GameConfig::Level1::LooseEnemyPositions)
    {
        looseEnemies.enemies.append({
            "soldier",
            {position.x * scale, position.y * scale}
        });
    }
    encounters.append(std::move(looseEnemies));

    LevelEncounter miniBoss{
        LevelEncounter::Type::Boss,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::Level1::MiniBossTriggerMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    miniBoss.arenaBounds = LevelArenaBounds{
        GameConfig::Level1::MiniBossArenaMinimumMapX * scale,
        GameConfig::Level1::MiniBossArenaMaximumMapX * scale
    };
    miniBoss.enemies.append({
        "soldier",
        {
            GameConfig::Level1::MiniBossMapX * scale,
            GameConfig::Level1::MiniBossMapY * scale
        }
    });
    encounters.append(std::move(miniBoss));
    return encounters;
}
}

Level1::Level1(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::Level1::BackgroundPath,
          createLevel1Encounters(window),
          getWorldBounds(window))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    initializeCollisionAreas();
    const float scale = getWorldScale(window);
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

    std::unique_ptr<Item> firstWorldWeapon = std::make_unique<Weapon>();
    firstWorldWeapon->setPosition({
        player.getPosition().x + GameConfig::Level1::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::Level1::WeaponSpawnOffsetY
    });
    worldWeapons.append(std::move(firstWorldWeapon));

    std::unique_ptr<Item> secondWorldWeapon = std::make_unique<Weapon>();
    secondWorldWeapon->setPosition({
        GameConfig::Level1::SecondWeaponSpawnMapX * scale,
        GameConfig::Level1::SecondWeaponSpawnMapY * scale
    });
    worldWeapons.append(std::move(secondWorldWeapon));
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

void Level1::handleLevelEvent(sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr || playerDefeated)
    {
        return;
    }

    if (keyPressed->code == sf::Keyboard::Key::F)
    {
        player.useMedkit();
        return;
    }

    if (keyPressed->code != sf::Keyboard::Key::E ||
        worldWeapons.is_empty() ||
        !player.getInventory().hasSpace())
    {
        return;
    }

    for (std::size_t index = 0; index < worldWeapons.size(); ++index)
    {
        worldWeapons[index]->tryPickup(
            player.getPosition(), GameConfig::Level1::WeaponPickupRadius);
    }
}

void Level1::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const sf::Vector2f previousPlayerPosition = player.getPosition();
    player.update(deltaTime, !playerDefeated);
    resolveMovement(player, previousPlayerPosition, activeArenaBounds);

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

    updateWorldWeapon(deltaTime);
    updatePlayerWeapon(deltaTime);

    for (std::size_t index = 0; index < enemies.size();)
    {
        Enemy& enemy = *enemies[index];
        const sf::Vector2f previousPosition = enemy.getPosition();
        bool entering = false;
        for (std::size_t entranceIndex = 0;
             entranceIndex < enteringEnemies.size();
             ++entranceIndex)
        {
            EnemyEntrance& entrance = enteringEnemies[entranceIndex];
            if (entrance.enemy != &enemy)
            {
                continue;
            }

            if (enemy.getHp() <= 0)
            {
                enteringEnemies.remove_pos_closing_breach(entranceIndex);
                break;
            }

            const sf::Vector2f difference =
                entrance.target - enemy.getPosition();
            const float distance =
                std::sqrt(difference.x * difference.x +
                          difference.y * difference.y);
            if (distance <= GameConfig::Level1::EnemyEntryArrivalDistance)
            {
                enemy.setPosition(entrance.target);
                enemy.move({0.f, 0.f}, deltaTime);
                enteringEnemies.remove_pos_closing_breach(entranceIndex);
            }
            else
            {
                enemy.move(difference / distance, deltaTime);
                resolveMovement(enemy, previousPosition, activeArenaBounds);
                enemy.update(deltaTime);
            }

            entering = true;
            break;
        }

        if (!entering)
        {
            enemy.updateAI(deltaTime, player);
            resolveMovement(enemy, previousPosition, activeArenaBounds);
        }

        if (enemy.isDead())
        {
            if (&enemy == bossEnemy)
            {
                bossEnemy = nullptr;
            }
            spawnEnemyDrop(enemy.getPosition());
            enemies.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }

    updateLooseEnemies(deltaTime);
    updateBossReinforcements(deltaTime);
    updatePlayerBullets(deltaTime);

    if (activeEncounterIndex >= 0 && enemies.is_empty())
    {
        completeEncounter(activeEncounterIndex);
        activeEncounterIndex = -1;
        bossEnemy = nullptr;
        bossReinforcementWavesRemaining = 0;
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

    for (std::size_t index = 0; index < worldWeapons.size(); ++index)
    {
        worldWeapons[index]->draw(*window);
    }

    player.draw(*window);
    if (Weapon* weapon = player.getEquippedWeapon())
    {
        const sf::Vector2f playerPosition = player.getPosition();
        const float facingOffset = player.isFacingRight()
            ? GameConfig::Level1::EquippedWeaponFacingOffset
            : -GameConfig::Level1::EquippedWeaponFacingOffset;
        weapon->setPosition({
            playerPosition.x + facingOffset,
            playerPosition.y + GameConfig::Level1::EquippedWeaponHeightOffset
        });
        weapon->getAnimation().setFacingRight(player.isFacingRight());
        weapon->drawHeld(*window);
    }

    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        enemies[index]->draw(*window);
    }
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        looseEnemies[index]->draw(*window);
    }

    for (const Bullet& bullet : playerBullets)
    {
        bullet.draw(*window);
    }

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
    const auto drawHealthBar = [this](const sf::Vector2f& position, int hp, int maxHp,
                                      const sf::Color& color)
    {
        const sf::Vector2f size(
            GameConfig::Level1::HealthBarWidth,
            GameConfig::Level1::HealthBarHeight);
        sf::RectangleShape background(size);
        background.setPosition(position);
        background.setFillColor(GameConfig::Level1::HealthBarBackground);
        window->draw(background);

        const float fraction = maxHp > 0
            ? std::clamp(static_cast<float>(hp) / static_cast<float>(maxHp), 0.f, 1.f)
            : 0.f;
        sf::RectangleShape fill({size.x * fraction, size.y});
        fill.setPosition(position);
        fill.setFillColor(color);
        window->draw(fill);
    };

    drawHealthBar(
        {GameConfig::Level1::HealthBarMargin, GameConfig::Level1::HealthBarMargin},
        player.getHp(),
        player.getMaxHp(),
        GameConfig::Level1::PlayerHealthBarColor);
    if (!enemies.is_empty())
    {
        drawHealthBar(
            {static_cast<float>(windowSize.x) -
                 GameConfig::Level1::EnemyHealthBarRightOffset,
             GameConfig::Level1::HealthBarMargin},
            enemies[0]->getHp(),
            enemies[0]->getMaxHp(),
            GameConfig::Level1::EnemyHealthBarColor);
    }

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        drawAmmoCounter(weapon->getAmmo());
    }
}

void Level1::updateWorldWeapon(float deltaTime)
{
    for (std::size_t index = 0; index < worldWeapons.size();)
    {
        std::unique_ptr<Item>& worldWeapon = worldWeapons[index];
        worldWeapon->update(deltaTime, player.getPosition());
        if (worldWeapon->isCollected())
        {
            if (!player.addItem(std::move(worldWeapon)))
            {
                throw std::logic_error(
                    "No se pudo transferir el arma al inventario");
            }
            worldWeapons.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }
}

void Level1::updatePlayerWeapon(float deltaTime)
{
    Weapon* weapon = player.getEquippedWeapon();
    if (weapon == nullptr)
    {
        return;
    }

    weapon->updateFireCooldown(deltaTime);
    if (playerDefeated ||
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
        !weapon->tryFire())
    {
        return;
    }

    const sf::Vector2f playerPosition = player.getPosition();
    const float direction = player.isFacingRight() ? 1.f : -1.f;
    playerBullets.append(Bullet(
        sf::Vector2f(
            playerPosition.x +
                direction * GameConfig::Level1::PlayerBulletSpawnOffsetX,
            playerPosition.y + GameConfig::Level1::PlayerBulletSpawnOffsetY),
        direction,
        GameConfig::Level1::PlayerBulletSpeed,
        static_cast<int>(weapon->getDamage()),
        GameConfig::Level1::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        weapon->getRangeMultiplier()));

    if (weapon->getAmmo() == 0)
    {
        Inventory& inventory = player.getInventory();
        for (std::size_t index = 0; index < inventory.capacity(); ++index)
        {
            if (inventory.get(index) == weapon)
            {
                std::unique_ptr<Item> depletedWeapon = inventory.removeAt(index);
                break;
            }
        }
    }
}

void Level1::updateLooseEnemies(float deltaTime)
{
    for (std::size_t index = 0; index < looseEnemies.size();)
    {
        Enemy& enemy = *looseEnemies[index];
        const sf::Vector2f previousPosition = enemy.getPosition();
        enemy.updateAI(deltaTime, player);
        resolveMovement(enemy, previousPosition, std::nullopt);

        if (enemy.isDead())
        {
            looseEnemies.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }
}

void Level1::updateBossReinforcements(float deltaTime)
{
    if (bossEnemy == nullptr || bossReinforcementWavesRemaining == 0)
    {
        return;
    }

    bossReinforcementTimer -= std::max(0.f, deltaTime);
    if (bossReinforcementTimer <= 0.f)
    {
        spawnBossReinforcements();
    }
}

void Level1::spawnBossReinforcements()
{
    const std::size_t reinforcementCount =
        GameConfig::Level1::BossReinforcementsPerWave;
    Designar::DynArray<std::unique_ptr<Enemy>> reinforcements =
        enemyFactory.createEnemies("soldier", reinforcementCount);
    const float scale = getWorldScale(window);
    const float arenaMinimumX =
        GameConfig::Level1::MiniBossArenaMinimumMapX * scale;
    const float arenaMaximumX =
        GameConfig::Level1::MiniBossArenaMaximumMapX * scale;

    for (std::size_t index = 0; index < reinforcements.size(); ++index)
    {
        std::unique_ptr<Enemy>& enemy = reinforcements[index];
        const sf::Vector2f targetPosition{
            std::clamp(
                bossEnemy->getPosition().x +
                    static_cast<float>(index + 1) * 180.f * scale,
                arenaMinimumX + 80.f * scale,
                arenaMaximumX - 100.f * scale),
            (GameConfig::Level1::MiniBossMapY +
             static_cast<float>(index % 2) * 25.f) * scale
        };
        const float entryX = std::min(
            targetPosition.x +
                GameConfig::Level1::BossReinforcementEntryOffsetMapX * scale,
            arenaMaximumX - GameConfig::Level1::BodyHalfWidth);
        enemy->setPosition({entryX, targetPosition.y});
        enemy->setVisualScale(GameConfig::Level1::EnemyVisualScale);

        if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
        {
            soldier->setCollisionGeometry(projectileCollisionAreas, worldBounds);
            soldier->setSquadSlot(index, reinforcementCount);
        }

        enteringEnemies.append({enemy.get(), targetPosition});
        enemies.append(std::move(enemy));
    }

    --bossReinforcementWavesRemaining;
    bossReinforcementTimer = GameConfig::Level1::BossReinforcementInterval;
}

void Level1::updatePlayerBullets(float deltaTime)
{
    Designar::DynArray<Entity*> targets;
    targets.reserve(enemies.size() + looseEnemies.size());
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        targets.append(enemies[index].get());
    }
    for (std::size_t index = 0; index < looseEnemies.size(); ++index)
    {
        targets.append(looseEnemies[index].get());
    }

    for (std::size_t index = 0; index < playerBullets.size();)
    {
        if (!playerBullets[index].update(
                deltaTime,
                targets,
                projectileCollisionAreas,
                worldBounds))
        {
            playerBullets.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }
}

void Level1::drawAmmoCounter(int ammo)
{
    const sf::Vector2f panelPosition(
        GameConfig::Level1::AmmoPanelX,
        GameConfig::Level1::AmmoPanelY);
    sf::RectangleShape panel({
        GameConfig::Level1::AmmoPanelWidth,
        GameConfig::Level1::AmmoPanelHeight
    });
    panel.setPosition(panelPosition);
    panel.setFillColor(GameConfig::Level1::AmmoPanelColor);
    window->draw(panel);

    sf::RectangleShape bulletBody({
        GameConfig::Level1::AmmoIconBodyWidth,
        GameConfig::Level1::AmmoIconBodyHeight
    });
    bulletBody.setPosition({
        GameConfig::Level1::AmmoIconBodyX,
        GameConfig::Level1::AmmoIconBodyY
    });
    bulletBody.setFillColor(GameConfig::Level1::AmmoIconColor);
    window->draw(bulletBody);

    sf::CircleShape bulletTip(GameConfig::Level1::AmmoIconTipRadius);
    bulletTip.setOrigin({
        GameConfig::Level1::AmmoIconTipRadius,
        GameConfig::Level1::AmmoIconTipRadius
    });
    bulletTip.setPosition({
        GameConfig::Level1::AmmoIconTipX,
        GameConfig::Level1::AmmoIconTipY
    });
    bulletTip.setFillColor(GameConfig::Level1::AmmoIconColor);
    window->draw(bulletTip);

    constexpr bool segments[10][7] = {
        {true, true, true, true, true, true, false},
        {false, true, true, false, false, false, false},
        {true, true, false, true, true, false, true},
        {true, true, true, true, false, false, true},
        {false, true, true, false, false, true, true},
        {true, false, true, true, false, true, true},
        {true, false, true, true, true, true, true},
        {true, true, true, false, false, false, false},
        {true, true, true, true, true, true, true},
        {true, true, true, true, false, true, true}
    };
    const auto drawDigit = [&](int digit, const sf::Vector2f& position)
    {
        const auto drawSegment = [&](bool enabled,
                                     const GameConfig::Rect& segment)
        {
            if (!enabled)
            {
                return;
            }

            sf::RectangleShape shape({segment.width, segment.height});
            shape.setPosition({
                position.x + segment.x,
                position.y + segment.y
            });
            shape.setFillColor(GameConfig::Level1::AmmoDigitColor);
            window->draw(shape);
        };

        drawSegment(segments[digit][0], GameConfig::Level1::AmmoSegmentTop);
        drawSegment(
            segments[digit][1],
            GameConfig::Level1::AmmoSegmentUpperRight);
        drawSegment(
            segments[digit][2],
            GameConfig::Level1::AmmoSegmentLowerRight);
        drawSegment(segments[digit][3], GameConfig::Level1::AmmoSegmentBottom);
        drawSegment(
            segments[digit][4],
            GameConfig::Level1::AmmoSegmentLowerLeft);
        drawSegment(
            segments[digit][5],
            GameConfig::Level1::AmmoSegmentUpperLeft);
        drawSegment(segments[digit][6], GameConfig::Level1::AmmoSegmentMiddle);
    };

    const int clampedAmmo =
        std::clamp(ammo, 0, 99);
    drawDigit(
        clampedAmmo / 10,
        {GameConfig::Level1::AmmoFirstDigitX, GameConfig::Level1::AmmoDigitY});
    drawDigit(
        clampedAmmo % 10,
        {GameConfig::Level1::AmmoSecondDigitX, GameConfig::Level1::AmmoDigitY});
}

void Level1::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    const bool isLooseEncounter =
        encounter.type == LevelEncounter::Type::LooseEnemies;
    const bool isBossEncounter =
        encounter.type == LevelEncounter::Type::Boss;
    if (!isLooseEncounter &&
        (activeEncounterIndex >= 0 || !enemies.is_empty()))
    {
        throw std::logic_error("No se puede iniciar otro encuentro mientras haya enemigos activos");
    }

    if (!isLooseEncounter)
    {
        activeEncounterIndex = encounterIndex;
    }

    std::size_t spawnIndex = 0;
    while (spawnIndex < encounter.enemies.size())
    {
        const std::string& enemyType = encounter.enemies[spawnIndex].enemyType;
        std::size_t groupEnd = spawnIndex + 1;
        while (groupEnd < encounter.enemies.size() &&
               encounter.enemies[groupEnd].enemyType == enemyType)
        {
            ++groupEnd;
        }

        Designar::DynArray<std::unique_ptr<Enemy>> createdEnemies =
            enemyFactory.createEnemies(enemyType, groupEnd - spawnIndex);
        for (std::size_t index = 0; index < createdEnemies.size(); ++index)
        {
            std::unique_ptr<Enemy>& enemy = createdEnemies[index];
            const sf::Vector2f targetPosition =
                encounter.enemies[spawnIndex + index].position;
            const float scale = getWorldScale(window);
            enemy->setVisualScale(
                isBossEncounter
                    ? GameConfig::Level1::MiniBossVisualScale
                    : GameConfig::Level1::EnemyVisualScale);

            if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
            {
                soldier->setCollisionGeometry(
                    projectileCollisionAreas, worldBounds);
                if (isBossEncounter)
                {
                    enemy->setMaxHp(GameConfig::Level1::MiniBossHealth);
                    enemy->setHp(GameConfig::Level1::MiniBossHealth);
                    enemy->setCombatStats(
                        GameConfig::Soldier::DetectionRange,
                        GameConfig::Soldier::MeleeRange,
                        GameConfig::Level1::MiniBossMeleeDamage,
                        GameConfig::Level1::MiniBossMeleeCooldown,
                        GameConfig::Level1::MiniBossExperienceReward);
                    enemy->setIsBoss(true);
                    soldier->setRangedCombatStats(
                        GameConfig::Level1::MiniBossRangedCooldown,
                        GameConfig::Level1::MiniBossRangedDamage);
                    soldier->setSquadSlot(0, 1);
                    bossEnemy = enemy.get();
                }
                else if (isLooseEncounter)
                {
                    soldier->setSquadSlot(index % 2, 2);
                }
                else
                {
                    soldier->setSquadSlot(index, groupEnd - spawnIndex);
                }
            }

            if (isLooseEncounter)
            {
                enemy->setPosition(targetPosition);
                enemy->addPatrolPoint({
                    targetPosition.x - 75.f * scale,
                    targetPosition.y
                });
                enemy->addPatrolPoint({
                    targetPosition.x + 75.f * scale,
                    targetPosition.y
                });
                looseEnemies.append(std::move(enemy));
                continue;
            }

            const float entryOffsetMapX = isBossEncounter
                ? GameConfig::Level1::EnemyEntryOffsetMapX
                : encounterIndex == 0
                    ? GameConfig::Level1::FirstWaveEntryOffsetMapX
                    : GameConfig::Level1::EnemyEntryOffsetMapX;
            float entryX = targetPosition.x + entryOffsetMapX * scale;
            if (encounter.arenaBounds.has_value())
            {
                entryX = std::min(
                    entryX,
                    encounter.arenaBounds->maximumX -
                        GameConfig::Level1::BodyHalfWidth);
            }
            enemy->setPosition({entryX, targetPosition.y});
            enteringEnemies.append({enemy.get(), targetPosition});
            enemies.append(std::move(enemy));
        }

        spawnIndex = groupEnd;
    }

    if (isLooseEncounter)
    {
        completeEncounter(encounterIndex);
    }
    else if (isBossEncounter)
    {
        bossReinforcementTimer =
            GameConfig::Level1::BossReinforcementInitialDelay;
        bossReinforcementWavesRemaining =
            GameConfig::Level1::BossReinforcementWaves;
    }
}

void Level1::initializeCollisionAreas()
{
    const float scale = getWorldScale(window);
    movementCollisionAreas.clear();
    projectileCollisionAreas.clear();
    movementCollisionAreas.reserve(
        GameConfig::Level1::CollisionObstacles.size());
    projectileCollisionAreas.reserve(
        GameConfig::Level1::CollisionObstacles.size());

    const auto appendObstacle = [&](const GameConfig::CollisionObstacle& obstacle)
    {
        const GameConfig::Rect& bounds = obstacle.bounds;
        const sf::FloatRect area(
            {bounds.x * scale, bounds.y * scale},
            {bounds.width * scale, bounds.height * scale});
        if (obstacle.blocksMovement)
        {
            movementCollisionAreas.append(area);
        }
        if (obstacle.blocksProjectiles)
        {
            projectileCollisionAreas.append(area);
        }
    };
    for (const GameConfig::CollisionObstacle& obstacle :
         GameConfig::Level1::CollisionObstacles)
    {
        appendObstacle(obstacle);
    }
}

bool Level1::collidesAt(const sf::Vector2f& position) const
{
    constexpr float bodyHalfWidth = GameConfig::Level1::BodyHalfWidth;
    constexpr float bodyHeight = GameConfig::Level1::BodyHeight;
    const float scale = getWorldScale(window);
    const float minimumY = GameConfig::Level1::WalkableMinimumMapY * scale;
    const float maximumY = GameConfig::Level1::WalkableMaximumMapY * scale;
    const float minimumX = worldBounds.position.x + bodyHalfWidth;
    const float maximumX =
        worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;

    if (position.x < minimumX ||
        position.x > maximumX ||
        position.y < minimumY ||
        position.y > maximumY)
    {
        return true;
    }

    const sf::FloatRect body(
        {position.x - bodyHalfWidth, position.y - bodyHeight},
        {bodyHalfWidth * 2.f, bodyHeight});
    for (const sf::FloatRect& area : movementCollisionAreas)
    {
        if (area.findIntersection(body))
        {
            return true;
        }
    }

    return false;
}

void Level1::resolveMovement(
    Entity& entity,
    const sf::Vector2f& previousPosition,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    constexpr float bodyHalfWidth = GameConfig::Level1::BodyHalfWidth;
    const float scale = getWorldScale(window);
    const sf::Vector2f target = entity.getPosition();
    sf::Vector2f resolved = previousPosition;
    float minimumX = worldBounds.position.x + bodyHalfWidth;
    float maximumX =
        worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;
    if (activeArenaBounds.has_value())
    {
        minimumX = std::max(minimumX, activeArenaBounds->minimumX);
        maximumX = std::min(maximumX, activeArenaBounds->maximumX);
    }
    const float minimumY = GameConfig::Level1::WalkableMinimumMapY * scale;
    const float maximumY = GameConfig::Level1::WalkableMaximumMapY * scale;

    sf::Vector2f candidate(
        std::clamp(target.x, minimumX, maximumX),
        resolved.y);
    if (!collidesAt(candidate))
    {
        resolved.x = candidate.x;
    }

    candidate = {
        resolved.x,
        std::clamp(target.y, minimumY, maximumY)
    };
    if (!collidesAt(candidate))
    {
        resolved.y = candidate.y;
    }

    entity.setPosition(resolved);
}
