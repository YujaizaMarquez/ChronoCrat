#include "include/levels/Level_future/FutureLevel2.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/era3/Infected.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>

namespace
{
const Designar::DynArray<sf::FloatRect>& getNoCollisionAreas()
{
    static const Designar::DynArray<sf::FloatRect> emptyAreas;
    return emptyAreas;
}

float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::FutureLevel2::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::FutureLevel2::MapImageWidth * scale,
            GameConfig::FutureLevel2::MapImageHeight * scale
        }
    };
}

LevelEncounter createInfectedArena(
    const GameConfig::FutureLevel2::ArenaLayout& layout,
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

    const std::size_t totalEnemies = layout.biterCount + layout.macheteCount;
    const std::size_t columns = std::max<std::size_t>(
        1,
        static_cast<std::size_t>(
            std::ceil(std::sqrt(static_cast<float>(totalEnemies)))));
    const std::size_t rows = (totalEnemies + columns - 1) / columns;

    const float minX = layout.spawnMinimumMapX;
    const float maxX = layout.spawnMaximumMapX;
    const float minY = GameConfig::FutureLevel2::EnemyMinimumSpawnMapY;
    const float maxY = GameConfig::FutureLevel2::EnemyMaximumSpawnMapY;

    for (std::size_t index = 0; index < totalEnemies; ++index)
    {
        const std::size_t column = index % columns;
        const std::size_t row = index / columns;
        const float mapX = columns == 1
            ? (minX + maxX) * 0.5f
            : minX + (maxX - minX) *
                  static_cast<float>(column) / static_cast<float>(columns - 1);
        const float mapY = rows == 1
            ? (minY + maxY) * 0.5f
            : minY + (maxY - minY) *
                  static_cast<float>(row) / static_cast<float>(rows - 1);

        const std::string enemyType =
            index < layout.biterCount ? "mordedor" : "machetero";
        encounter.enemies.append({
            enemyType,
            {mapX * scale, mapY * scale}
        });
    }

    return encounter;
}

Designar::DynArray<LevelEncounter> createFutureLevel2Encounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(createInfectedArena(GameConfig::FutureLevel2::FirstArena, scale));
    encounters.append(createInfectedArena(GameConfig::FutureLevel2::SecondArena, scale));
    encounters.append(createInfectedArena(GameConfig::FutureLevel2::ThirdArena, scale));
    return encounters;
}
}

FutureLevel2::FutureLevel2(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::FutureLevel2::BackgroundPath,
          createFutureLevel2Encounters(window),
          getWorldBounds(window))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(
        bounds.minimum,
        bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    for (const GameConfig::MapPoint& coin :
         GameConfig::FutureLevel2::CoinPositions)
    {
        addWorldCoin({coin.x * scale, coin.y * scale});
    }
    player.setPosition({
        GameConfig::FutureLevel2::PlayerStartMapX * scale,
        GameConfig::FutureLevel2::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::FutureLevel2::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::FutureLevel2::PlayerAttackDamage,
        GameConfig::FutureLevel2::PlayerAttackRange,
        GameConfig::FutureLevel2::PlayerAttackCooldown);

    for (const GameConfig::Rect& area :
         GameConfig::FutureLevel2::VehicleCollisionAreas)
    {
        vehicleCollisionAreas.append(sf::FloatRect(
            {area.x * scale, area.y * scale},
            {area.width * scale, area.height * scale}));
    }

    for (const auto& barrelPos : GameConfig::FutureLevel2::ExplosiveBarrelPositions)
    {
        explosiveBarrels.append(ExplosiveBarrel{
            {barrelPos.mapX * scale, barrelPos.mapY * scale},
            GameConfig::FutureLevel2::BarrelMaxHp,
            false,
            0.f
        });
    }

    for (std::size_t i = 0; i < GameConfig::FutureLevel2::SandWormPositions.size(); ++i)
    {
        const auto& wormPos = GameConfig::FutureLevel2::SandWormPositions[i];
        sandWorms.append(SandWorm{
            {wormPos.mapX * scale, wormPos.mapY * scale},
            static_cast<float>(i) * GameConfig::FutureLevel2::WormPhaseStagger,
            0.f
        });
    }

    previousPlayerHp = player.getHp();

    auto starterWeapon = std::make_unique<Weapon>();
    starterWeapon->setPosition({
        player.getPosition().x + GameConfig::FutureLevel2::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::FutureLevel2::WeaponSpawnOffsetY
    });
    worldWeapons.append(std::move(starterWeapon));
    setItemPickupRadius(GameConfig::FutureLevel2::WeaponPickupRadius);
    addEnemyDropRule(
        GameConfig::FutureLevel2::MedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FutureLevel2::WeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

Player& FutureLevel2::getPlayer()
{
    return player;
}

sf::Vector2f FutureLevel2::getPlayerPosition() const
{
    return player.getPosition();
}

void FutureLevel2::handleLevelEvent(sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr || playerDefeated)
    {
        return;
    }

    if (keyPressed->code != sf::Keyboard::Key::E ||
        !player.getInventory().hasSpace())
    {
        return;
    }

    for (std::size_t i = 0; i < worldWeapons.size(); ++i)
    {
        if (worldWeapons[i]->tryPickup(
                player.getPosition(),
                GameConfig::FutureLevel2::WeaponPickupRadius))
        {
            break;
        }
    }
}

void FutureLevel2::onMedkitUsed()
{
    bleedRemainingTimer = 0.f;
    bleedTickTimer = 0.f;
}

void FutureLevel2::updateWorldWeapons(float deltaTime)
{
    for (std::size_t i = 0; i < worldWeapons.size();)
    {
        worldWeapons[i]->update(deltaTime, player.getPosition());
        if (worldWeapons[i]->isCollected() && player.getInventory().hasSpace())
        {
            if (player.addItem(std::move(worldWeapons[i])))
            {
                worldWeapons.remove_pos_closing_breach(i);
            }
            else
            {
                ++i;
            }
        }
        else
        {
            ++i;
        }
    }
}

void FutureLevel2::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    player.update(deltaTime, !playerDefeated);
    clampToWalkableArea(player, activeArenaBounds);

    updateWorldWeapons(deltaTime);
    updatePlayerWeapon(deltaTime);

    for (std::size_t index = 0; index < enemies.size();)
    {
        Enemy& enemy = *enemies[index];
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

            const sf::Vector2f difference = entrance.target - enemy.getPosition();
            const float distance =
                std::sqrt(difference.x * difference.x + difference.y * difference.y);
            if (distance <= GameConfig::FutureLevel2::EnemyEntryArrivalDistance)
            {
                enemy.setPosition(entrance.target);
                enemy.move({0.f, 0.f}, deltaTime);
                enteringEnemies.remove_pos_closing_breach(entranceIndex);
            }
            else
            {
                enemy.move(difference / distance, deltaTime);
                clampToWalkableArea(enemy, activeArenaBounds);
                enemy.update(deltaTime);
            }

            entering = true;
            break;
        }

        if (!entering)
        {
            enemy.updateAI(deltaTime, player);
            clampToWalkableArea(enemy, activeArenaBounds);
        }

        if (auto* infected = dynamic_cast<Infected*>(&enemy))
        {
            if (infected->consumeBleedInflicted())
            {
                bleedRemainingTimer = GameConfig::FutureLevel2::BleedDuration;
                if (bleedTickTimer <= 0.f)
                {
                    bleedTickTimer = GameConfig::FutureLevel2::BleedTickInterval;
                }
            }
        }

        if (!playerDefeated)
        {
            player.attackTarget(enemy);
        }

        if (enemy.isDead())
        {
            int reward = GameConfig::Infected::BiterExperienceReward;
            if (const auto* infected = dynamic_cast<const Infected*>(&enemy))
            {
                reward = infected->getExperienceReward();
            }
            player.addExp(reward);
            spawnEnemyDrop(enemy.getPosition());
            enemies.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }

    updatePlayerBullets(deltaTime);
    updateExplosions(deltaTime);

    const int hpBeforeWorm = player.getHp();
    updateSandWorms(deltaTime);
    const bool damagedByWorm = player.getHp() < hpBeforeWorm;

    const int hpBeforeBleed = player.getHp();
    updateBleedEffect(deltaTime);
    const bool damagedByBleed = player.getHp() < hpBeforeBleed;

   if (player.getHp() < previousPlayerHp)
    {
        if (damagedByWorm)
        {
            damageFlashColor = sf::Color(150, 75, 35);
        }
        else if (damagedByBleed)
        {
            damageFlashColor = sf::Color(185, 35, 130);
        }
        else
        {
            damageFlashColor = sf::Color(220, 30, 30);
        }
        damageFlashTimer = 0.22f;
    }

    previousPlayerHp = player.getHp();
    damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
    }

    if (activeEncounterIndex >= 0 && enemies.is_empty())
    {
        enteringEnemies.clear();
        completeEncounter(activeEncounterIndex);
        activeEncounterIndex = -1;
        if (areAllEncountersCompleted() && !levelCompleted)
        {
            levelCompleted = true;
            triggerVictory();
        }
    }
}

void FutureLevel2::drawWorld()
{
    drawSandWormBurrows();
    drawBarrelsAndExplosions();

    for (std::size_t i = 0; i < worldWeapons.size(); ++i)
    {
        worldWeapons[i]->draw(*window);
    }

    struct RenderItem
    {
        float sortY;
        Entity* entity;
        const SandWorm* worm;
    };

    Designar::DynArray<RenderItem> renderOrder;
    renderOrder.reserve(enemies.size() + sandWorms.size() + 1);
    renderOrder.append({player.getPosition().y, &player, nullptr});
    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        renderOrder.append({enemies[i]->getPosition().y, enemies[i].get(), nullptr});
    }
    for (std::size_t i = 0; i < sandWorms.size(); ++i)
    {
        renderOrder.append({sandWorms[i].position.y, nullptr, &sandWorms[i]});
    }

    for (std::size_t i = 1; i < renderOrder.size(); ++i)
    {
        const RenderItem key = renderOrder[i];
        std::size_t j = i;
        while (j > 0 && renderOrder[j - 1].sortY > key.sortY)
        {
            renderOrder[j] = renderOrder[j - 1];
            --j;
        }
        renderOrder[j] = key;
    }

    for (std::size_t i = 0; i < renderOrder.size(); ++i)
    {
        if (renderOrder[i].worm != nullptr)
        {
            drawSandWorm(*renderOrder[i].worm);
            continue;
        }

        renderOrder[i].entity->draw(*window);
        if (renderOrder[i].entity == &player)
        {
            if (Weapon* weapon = player.getEquippedWeapon())
            {
                const sf::Vector2f playerPosition = player.getPosition();
                const float facingOffset = player.isFacingRight()
                    ? GameConfig::FutureLevel2::EquippedWeaponFacingOffset
                    : -GameConfig::FutureLevel2::EquippedWeaponFacingOffset;
                weapon->setPosition({
                    playerPosition.x + facingOffset,
                    playerPosition.y + GameConfig::FutureLevel2::EquippedWeaponHeightOffset
                });
                weapon->getAnimation().setFacingRight(player.isFacingRight());
                weapon->drawHeld(*window);
            }
        }
    }

    for (const Bullet& bullet : playerBullets)
    {
        bullet.draw(*window);
    }
}

void FutureLevel2::drawHud()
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

    if (bleedRemainingTimer > 0.f)
    {
        drawBleedIndicator();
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

void FutureLevel2::updatePlayerWeapon(float deltaTime)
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
    const sf::Vector2f spawnPos(
        playerPosition.x +
            direction * GameConfig::FutureLevel2::PlayerBulletSpawnOffsetX,
        playerPosition.y + GameConfig::FutureLevel2::PlayerBulletSpawnOffsetY);
    const int bulletDamage = static_cast<int>(weapon->getDamage());

    playerBullets.append(Bullet(
        spawnPos,
        direction,
        GameConfig::FutureLevel2::PlayerBulletSpeed,
        bulletDamage,
        GameConfig::FutureLevel2::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        weapon->getRangeMultiplier()));
    playerBulletTrackers.append(BulletTracker{
        spawnPos,
        direction,
        GameConfig::FutureLevel2::PlayerBulletSpeed,
        bulletDamage
    });

    Inventory& inventory = player.getInventory();
    const bool weaponDepleted = weapon->getAmmo() == 0;
    if (weaponDepleted)
    {
        inventory.removeItem(weapon);
        inventory.refreshPriorities();
        player.selectInventorySlot(0);
    }
}

void FutureLevel2::updatePlayerBullets(float deltaTime)
{
    const float scale = getWorldScale(window);
    const float barrelHalfW = GameConfig::FutureLevel2::BarrelHitHalfWidthMap * scale;
    const float barrelHeight = GameConfig::FutureLevel2::BarrelHitHeightMap * scale;

    Designar::DynArray<Entity*> targets;
    targets.reserve(enemies.size());
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        targets.append(enemies[index].get());
    }

    for (std::size_t index = 0; index < playerBullets.size();)
    {
        BulletTracker& tracker = playerBulletTrackers[index];
        const float startX = tracker.position.x;
        const float endX = startX + tracker.direction * tracker.speed * deltaTime;
        const sf::FloatRect sweptBullet(
            {std::min(startX, endX) - GameConfig::Bullet::Radius,
             tracker.position.y - GameConfig::Bullet::Radius},
            {std::abs(endX - startX) + GameConfig::Bullet::Radius * 2.f,
             GameConfig::Bullet::Radius * 2.f});

        bool hitBarrel = false;
        for (std::size_t barrelIdx = 0; barrelIdx < explosiveBarrels.size(); ++barrelIdx)
        {
            ExplosiveBarrel& barrel = explosiveBarrels[barrelIdx];
            if (barrel.exploded)
            {
                continue;
            }

            const sf::FloatRect barrelRect(
                {barrel.position.x - barrelHalfW, barrel.position.y - barrelHeight},
                {barrelHalfW * 2.f, barrelHeight + 12.f * scale});
            if (sweptBullet.findIntersection(barrelRect))
            {
                barrel.hp -= tracker.damage;
                barrel.hitFlashTimer = 0.16f;
                if (barrel.hp <= 0)
                {
                    detonateBarrel(barrelIdx);
                }
                hitBarrel = true;
                break;
            }
        }

        if (hitBarrel)
        {
            playerBullets.remove_pos(index);
            playerBulletTrackers.remove_pos(index);
            continue;
        }

        tracker.position.x = endX;
        if (!playerBullets[index].update(
                deltaTime,
                targets,
                getNoCollisionAreas(),
                worldBounds))
        {
            playerBullets.remove_pos(index);
            playerBulletTrackers.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }
}

void FutureLevel2::detonateBarrel(std::size_t barrelIndex)
{
    if (barrelIndex >= explosiveBarrels.size() || explosiveBarrels[barrelIndex].exploded)
    {
        return;
    }

    ExplosiveBarrel& barrel = explosiveBarrels[barrelIndex];
    barrel.exploded = true;
    barrel.hp = 0;

    const float scale = getWorldScale(window);
    const float radius = GameConfig::FutureLevel2::BarrelExplosionRadiusMap * scale;
    const sf::Vector2f center = barrel.position;

    explosions.append(ExplosionEffect{center, 0.f, 0.36f, radius});

    // Daño en área a los infectados
    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        const sf::Vector2f diff = enemies[i]->getPosition() - center;
        const float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        if (dist <= radius && enemies[i]->getHp() > 0)
        {
            enemies[i]->setHp(std::max(
                0,
                enemies[i]->getHp() - GameConfig::FutureLevel2::BarrelEnemyDamage));
        }
    }

    // Daño al jugador si está demasiado cerca de la explosión
    if (!playerDefeated)
    {
        const sf::Vector2f diff = player.getPosition() - center;
        const float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        if (dist <= radius * 0.75f)
        {
            player.takeHazardDamage(GameConfig::FutureLevel2::BarrelPlayerDamage);
        }
    }

    // Reacción en cadena si hay otro barril dentro del radio
    for (std::size_t other = 0; other < explosiveBarrels.size(); ++other)
    {
        if (other == barrelIndex || explosiveBarrels[other].exploded)
        {
            continue;
        }
        const sf::Vector2f diff = explosiveBarrels[other].position - center;
        const float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        if (dist <= radius)
        {
            detonateBarrel(other);
        }
    }
}

void FutureLevel2::updateExplosions(float deltaTime)
{
    for (std::size_t i = 0; i < explosiveBarrels.size(); ++i)
    {
        explosiveBarrels[i].hitFlashTimer =
            std::max(0.f, explosiveBarrels[i].hitFlashTimer - deltaTime);
    }

    for (std::size_t i = 0; i < explosions.size();)
    {
        explosions[i].timer += deltaTime;
        if (explosions[i].timer >= explosions[i].duration)
        {
            explosions.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }
}

float FutureLevel2::getSandWormExtension(float cycleTime) const
{
    const float tWarning = GameConfig::FutureLevel2::WormHiddenDuration;
    const float tEmerge = tWarning + GameConfig::FutureLevel2::WormWarningDuration;
    const float tHold = tEmerge + GameConfig::FutureLevel2::WormEmergeDuration;
    const float tRetract = tHold + GameConfig::FutureLevel2::WormHoldDuration;

    if (cycleTime < tEmerge)
    {
        return 0.f;
    }
    if (cycleTime < tHold)
    {
        const float u = std::clamp(
            (cycleTime - tEmerge) / GameConfig::FutureLevel2::WormEmergeDuration,
            0.f,
            1.f);
        const float inv = 1.f - u;
        return 1.f - inv * inv * inv;
    }
    if (cycleTime < tRetract)
    {
        return 1.f;
    }

    const float u = std::clamp(
        (cycleTime - tRetract) / GameConfig::FutureLevel2::WormRetractDuration,
        0.f,
        1.f);
    return std::max(0.f, 1.f - u * u);
}

void FutureLevel2::updateSandWorms(float deltaTime)
{
    const float scale = getWorldScale(window);
    const float hitHalfW = GameConfig::FutureLevel2::WormHitHalfWidthMap * scale;
    const float hitHalfY = GameConfig::FutureLevel2::WormHitHalfDepthMap * scale;
    const float fullCycle =
        GameConfig::FutureLevel2::WormHiddenDuration +
        GameConfig::FutureLevel2::WormWarningDuration +
        GameConfig::FutureLevel2::WormEmergeDuration +
        GameConfig::FutureLevel2::WormHoldDuration +
        GameConfig::FutureLevel2::WormRetractDuration;

    for (std::size_t i = 0; i < sandWorms.size(); ++i)
    {
        SandWorm& worm = sandWorms[i];
        worm.cycleTime = std::fmod(worm.cycleTime + deltaTime, fullCycle);
        worm.playerDamageTimer = std::max(0.f, worm.playerDamageTimer - deltaTime);

        const float extension = getSandWormExtension(worm.cycleTime);
        if (playerDefeated || extension < 0.22f || worm.playerDamageTimer > 0.f)
        {
            continue;
        }

        const sf::Vector2f diff = player.getPosition() - worm.position;
        if (std::abs(diff.x) <= hitHalfW && std::abs(diff.y) <= hitHalfY)
        {
            player.takeHazardDamage(GameConfig::FutureLevel2::WormPlayerDamage);
            worm.playerDamageTimer = GameConfig::FutureLevel2::WormDamageCooldown;
        }
    }
}

void FutureLevel2::drawSandWormBurrows()
{
    const float scale = getWorldScale(window);
    const float burrowRx = GameConfig::FutureLevel2::WormBurrowRadiusXMap * scale;
    const float burrowRy = GameConfig::FutureLevel2::WormBurrowRadiusYMap * scale;
    const float warningStart = GameConfig::FutureLevel2::WormHiddenDuration;
    const float emergeStart = warningStart + GameConfig::FutureLevel2::WormWarningDuration;

    for (std::size_t i = 0; i < sandWorms.size(); ++i)
    {
        const SandWorm& worm = sandWorms[i];
        const bool isWarning =
            worm.cycleTime >= warningStart && worm.cycleTime < emergeStart;

        if (!isWarning)
        {
            continue;
        }

        const float t = (worm.cycleTime - warningStart) /
                        GameConfig::FutureLevel2::WormWarningDuration;

        // Pulso oscuro dentro del cráter del mapa antes de emerger
        sf::CircleShape rumble(burrowRx * (0.88f + 0.12f * t));
        rumble.setOrigin({rumble.getRadius(), rumble.getRadius()});
        rumble.setScale({1.f, burrowRy / burrowRx});
        rumble.setPosition(worm.position);
        rumble.setFillColor(sf::Color(48, 24, 12, static_cast<std::uint8_t>(65.f + 95.f * t)));
        window->draw(rumble);

        // Tierra y piedras saltando a lo ancho del cráter
        for (int p = -4; p <= 4; ++p)
        {
            const float phase = worm.cycleTime * 24.f + static_cast<float>(p) * 1.15f;
            const float offsetX = static_cast<float>(p) * burrowRx * 0.20f +
                                  std::sin(phase) * 5.f * scale;
            const float jumpY = std::abs(std::sin(phase)) * (18.f + 16.f * t) * scale;
            const float pebbleR = (4.5f + (p % 2 == 0 ? 2.5f : 0.f)) * scale;

            sf::CircleShape pebble(pebbleR);
            pebble.setOrigin({pebbleR, pebbleR});
            pebble.setPosition({
                worm.position.x + offsetX,
                worm.position.y - jumpY
            });
            pebble.setFillColor(sf::Color(92, 50, 26, 225));
            window->draw(pebble);
        }
    }
}

void FutureLevel2::drawSandWorm(const SandWorm& worm)
{
    const float extension = getSandWormExtension(worm.cycleTime);
    if (extension <= 0.02f)
    {
        return;
    }

    const float scale = getWorldScale(window);
    const float baseRadius = GameConfig::FutureLevel2::WormBodyRadiusMap * scale;
    const float maxHeight = GameConfig::FutureLevel2::WormMaxHeightMap * scale;
    const float currentHeight = maxHeight * extension;
    constexpr int SegmentCount = 10;

    float tipX = worm.position.x;
    float tipY = worm.position.y - currentHeight;

    // Segmentos blindados en marrón chocolate oscuro y siena tostado
    for (int s = 0; s < SegmentCount; ++s)
    {
        const float frac = static_cast<float>(s) / static_cast<float>(SegmentCount - 1);
        const float sway = std::sin(worm.cycleTime * 7.5f + frac * 3.4f) *
                           (9.f * scale) * frac * extension;
        const float segX = worm.position.x + sway;
        const float segY = worm.position.y - currentHeight * frac;
        const float segRx = baseRadius * (1.06f - 0.16f * frac);
        const float segRy = segRx * 0.50f;

        if (s == SegmentCount - 1)
        {
            tipX = segX;
            tipY = segY;
        }

        // Espinas laterales de quitina (estilo Goam)
        for (int side : {-1, 1})
        {
            sf::ConvexShape spine(3);
            spine.setPoint(0, {0.f, -segRy * 0.48f});
            spine.setPoint(1, {static_cast<float>(side) * segRx * 0.45f, -segRy * 0.08f});
            spine.setPoint(2, {0.f, segRy * 0.42f});
            spine.setPosition({segX + static_cast<float>(side) * segRx * 0.80f, segY});
            spine.setFillColor(sf::Color(46, 22, 13));
            window->draw(spine);
        }

        // Anillo principal del cuerpo
        sf::CircleShape segment(segRx);
        segment.setOrigin({segRx, segRx});
        segment.setScale({1.f, segRy / segRx});
        segment.setPosition({segX, segY});
        segment.setFillColor(
            (s % 2 == 0) ? sf::Color(68, 34, 20) : sf::Color(96, 48, 26));
        segment.setOutlineThickness(2.5f);
        segment.setOutlineColor(sf::Color(30, 14, 8));
        window->draw(segment);

        // Placa dorsal ligeramente más clara para dar volumen
        const float plateRx = segRx * 0.48f;
        sf::CircleShape plate(plateRx);
        plate.setOrigin({plateRx, plateRx});
        plate.setScale({1.f, 0.42f});
        plate.setPosition({segX, segY - segRy * 0.16f});
        plate.setFillColor(sf::Color(124, 68, 38, 195));
        window->draw(plate);
    }

    // Boca oscura y mandíbulas color hueso que muerden en la punta
    const float headR = baseRadius * 0.86f;
    const float bite = 0.5f + 0.5f * std::sin(worm.cycleTime * 14.f);

    sf::CircleShape maw(headR * 0.62f);
    maw.setOrigin({headR * 0.62f, headR * 0.62f});
    maw.setScale({1.f, 0.68f});
    maw.setPosition({tipX, tipY - headR * 0.28f});
    maw.setFillColor(sf::Color(22, 9, 9));
    window->draw(maw);

    for (int side : {-1, 1})
    {
        const float fSide = static_cast<float>(side);
        const float spread = (0.34f + 0.24f * bite) * headR;
        sf::ConvexShape fang(3);
        fang.setPoint(0, {0.f, 0.f});
        fang.setPoint(1, {fSide * headR * 0.50f, -headR * 0.18f});
        fang.setPoint(2, {fSide * headR * 0.16f, -headR * 0.88f});
        fang.setPosition({tipX + fSide * spread * 0.55f, tipY - headR * 0.22f});
        fang.setFillColor(sf::Color(228, 214, 182));
        fang.setOutlineThickness(2.f);
        fang.setOutlineColor(sf::Color(55, 28, 16));
        window->draw(fang);
    }

    // Polvo y tierra en el borde inferior para que se vea saliendo desde dentro del cráter
    const float lipRx = GameConfig::FutureLevel2::WormBurrowRadiusXMap * scale * 0.92f;
    const float lipRy = GameConfig::FutureLevel2::WormBurrowRadiusYMap * scale * 0.45f;
    sf::CircleShape frontLip(lipRx);
    frontLip.setOrigin({lipRx, lipRx});
    frontLip.setScale({1.f, lipRy / lipRx});
    frontLip.setPosition({worm.position.x, worm.position.y + lipRy * 0.85f});
    frontLip.setFillColor(sf::Color(74, 43, 25, 195));
    window->draw(frontLip);
}

void FutureLevel2::updateBleedEffect(float deltaTime)
{
    if (bleedRemainingTimer <= 0.f || playerDefeated)
    {
        return;
    }

    bleedRemainingTimer = std::max(0.f, bleedRemainingTimer - deltaTime);
    bleedTickTimer -= deltaTime;

    if (bleedTickTimer <= 0.f)
    {
        player.setHp(std::max(
            0,
            player.getHp() - GameConfig::FutureLevel2::BleedDamagePerTick));
        bleedTickTimer = GameConfig::FutureLevel2::BleedTickInterval;
    }
}

void FutureLevel2::drawBarrelsAndExplosions()
{
    const float scale = getWorldScale(window);
    const float barrelWidth = 34.f * scale;
    const float barrelHeight = 50.f * scale;

    for (std::size_t i = 0; i < explosiveBarrels.size(); ++i)
    {
        const ExplosiveBarrel& barrel = explosiveBarrels[i];
        if (barrel.exploded)
        {
            continue;
        }

        const bool damaged = barrel.hp < GameConfig::FutureLevel2::BarrelMaxHp;
        sf::RectangleShape body({barrelWidth, barrelHeight});
        body.setOrigin({barrelWidth * 0.5f, barrelHeight});
        body.setPosition(barrel.position);
        if (barrel.hitFlashTimer > 0.f)
        {
            body.setFillColor(sf::Color(255, 240, 140));
        }
        else if (damaged)
        {
            body.setFillColor(sf::Color(235, 75, 35));
        }
        else
        {
            body.setFillColor(sf::Color(190, 42, 35));
        }
        body.setOutlineThickness(2.f);
        body.setOutlineColor(sf::Color(55, 18, 16));
        window->draw(body);

        // Franja amarilla de material inflamable
        sf::RectangleShape hazardBand({barrelWidth, 10.f * scale});
        hazardBand.setOrigin({barrelWidth * 0.5f, barrelHeight * 0.58f});
        hazardBand.setPosition(barrel.position);
        hazardBand.setFillColor(sf::Color(245, 200, 50));
        window->draw(hazardBand);
    }

    for (std::size_t i = 0; i < explosions.size(); ++i)
    {
        const ExplosionEffect& exp = explosions[i];
        const float progress = std::clamp(exp.timer / exp.duration, 0.f, 1.f);
        const float currentRadius = exp.maxRadius * (0.25f + 0.75f * progress);
        const auto outerAlpha = static_cast<std::uint8_t>((1.f - progress) * 195.f);

        sf::CircleShape shockwave(currentRadius);
        shockwave.setOrigin({currentRadius, currentRadius});
        shockwave.setPosition(exp.position);
        shockwave.setFillColor(sf::Color(255, 130, 35, outerAlpha));
        window->draw(shockwave);

        const float coreRadius = currentRadius * 0.55f;
        sf::CircleShape core(coreRadius);
        core.setOrigin({coreRadius, coreRadius});
        core.setPosition(exp.position);
        core.setFillColor(sf::Color(255, 245, 150, outerAlpha));
        window->draw(core);
    }
}

void FutureLevel2::drawAmmoCounter(int ammo)
{
    sf::RectangleShape panel({
        GameConfig::Level1::AmmoPanelWidth,
        GameConfig::Level1::AmmoPanelHeight
    });
    panel.setPosition({
        GameConfig::Level1::AmmoPanelX,
        GameConfig::Level1::AmmoPanelY
    });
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
        const auto drawSegment = [&](bool enabled, const GameConfig::Rect& segment)
        {
            if (!enabled)
            {
                return;
            }

            sf::RectangleShape shape({segment.width, segment.height});
            shape.setPosition({position.x + segment.x, position.y + segment.y});
            shape.setFillColor(GameConfig::Level1::AmmoDigitColor);
            window->draw(shape);
        };

        drawSegment(segments[digit][0], GameConfig::Level1::AmmoSegmentTop);
        drawSegment(segments[digit][1], GameConfig::Level1::AmmoSegmentUpperRight);
        drawSegment(segments[digit][2], GameConfig::Level1::AmmoSegmentLowerRight);
        drawSegment(segments[digit][3], GameConfig::Level1::AmmoSegmentBottom);
        drawSegment(segments[digit][4], GameConfig::Level1::AmmoSegmentLowerLeft);
        drawSegment(segments[digit][5], GameConfig::Level1::AmmoSegmentUpperLeft);
        drawSegment(segments[digit][6], GameConfig::Level1::AmmoSegmentMiddle);
    };

    const int clampedAmmo = std::clamp(ammo, 0, 99);
    drawDigit(
        clampedAmmo / 10,
        {GameConfig::Level1::AmmoFirstDigitX, GameConfig::Level1::AmmoDigitY});
    drawDigit(
        clampedAmmo % 10,
        {GameConfig::Level1::AmmoSecondDigitX, GameConfig::Level1::AmmoDigitY});
}

void FutureLevel2::drawBleedIndicator()
{
    const float fraction = std::clamp(
        bleedRemainingTimer / GameConfig::FutureLevel2::BleedDuration,
        0.f,
        1.f);
    const sf::Vector2f pos{138.f, 58.f};
    const sf::Vector2f size{102.f, 16.f};

    sf::RectangleShape bg(size);
    bg.setPosition(pos);
    bg.setFillColor(sf::Color(35, 15, 28, 225));
    bg.setOutlineThickness(1.5f);
    bg.setOutlineColor(sf::Color(220, 60, 140));
    window->draw(bg);

    sf::RectangleShape fill({size.x * fraction, size.y});
    fill.setPosition(pos);
    fill.setFillColor(sf::Color(215, 40, 125));
    window->draw(fill);
}

void FutureLevel2::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (activeEncounterIndex >= 0 || !enemies.is_empty())
    {
        throw std::logic_error("No se puede iniciar otra oleada mientras haya enemigos activos");
    }

    activeEncounterIndex = encounterIndex;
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
            float entryX = targetPosition.x +
                GameConfig::FutureLevel2::EnemyEntryOffsetMapX * scale;
            if (encounter.arenaBounds.has_value())
            {
                entryX = std::min(
                    entryX,
                    encounter.arenaBounds->maximumX -
                        GameConfig::FutureLevel2::BodyHalfWidth);
            }
            enemy->setPosition({entryX, targetPosition.y});
            enemy->setVisualScale(GameConfig::FutureLevel2::EnemyVisualScale);

            enteringEnemies.append({enemy.get(), targetPosition});
            enemies.append(std::move(enemy));
        }

        spawnIndex = groupEnd;
    }
}

void FutureLevel2::clampToWalkableArea(
    Entity& entity,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    const float scale = getWorldScale(window);
    const float bodyHalfWidth =
        GameConfig::FutureLevel2::BodyHalfWidth * scale;
    const float footHalfHeight = GameConfig::FutureLevel2::FootHalfHeightMap * scale;
    sf::Vector2f pos = entity.getPosition();

    for (std::size_t i = 0; i < vehicleCollisionAreas.size(); ++i)
    {
        const sf::FloatRect& obstacle = vehicleCollisionAreas[i];
        const sf::FloatRect entityFoot(
            {pos.x - bodyHalfWidth, pos.y - footHalfHeight},
            {bodyHalfWidth * 2.f, footHalfHeight * 2.f});

        if (const auto overlap = entityFoot.findIntersection(obstacle))
        {
            if (overlap->size.x < overlap->size.y)
            {
                const float obstacleCenterX =
                    obstacle.position.x + obstacle.size.x * 0.5f;
                pos.x += pos.x < obstacleCenterX
                    ? -overlap->size.x
                    : overlap->size.x;
            }
            else
            {
                const float obstacleCenterY =
                    obstacle.position.y + obstacle.size.y * 0.5f;
                pos.y += pos.y < obstacleCenterY
                    ? -overlap->size.y
                    : overlap->size.y;
            }
        }
    }

    float minimumX = worldBounds.position.x + bodyHalfWidth;
    float maximumX =
        worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;
    if (activeArenaBounds.has_value())
    {
        minimumX = std::max(minimumX, activeArenaBounds->minimumX);
        maximumX = std::min(maximumX, activeArenaBounds->maximumX);
    }

    const float minimumY = GameConfig::FutureLevel2::WalkableMinimumMapY * scale;
    const float maximumY = GameConfig::FutureLevel2::WalkableMaximumMapY * scale;

    entity.setPosition({
        std::clamp(pos.x, minimumX, maximumX),
        std::clamp(pos.y, minimumY, maximumY)
    });
}
