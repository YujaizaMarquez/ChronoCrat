#include "levels/Level_present/level2_present.hpp"

#include "GameConfig.hpp"
#include "Soldier.hpp"
#include "item/ExplosiveBombItem.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>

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
           GameConfig::PresentLevel2::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::PresentLevel2::MapImageWidth * scale,
            GameConfig::PresentLevel2::MapImageHeight * scale
        }
    };
}
}

Level2Present::Level2Present(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::PresentLevel2::BackgroundPath,
          Designar::DynArray<LevelEncounter>(),
          getWorldBounds(window))
{
    const float scale = getWorldScale(window);
    player.setPosition({
        GameConfig::PresentLevel2::PlayerStartMapX * scale,
        GameConfig::PresentLevel2::PlayerStartMapY * scale
    });
    explosiveBombPickups.reserve(
        GameConfig::PresentLevel2::ExplosiveBombPickupPositions.size());
    for (const GameConfig::MapPoint& pickup :
         GameConfig::PresentLevel2::ExplosiveBombPickupPositions)
    {
        explosiveBombPickups.push_back({
            {pickup.x * scale, pickup.y * scale}
        });
    }
    player.setVisualScale(GameConfig::PresentLevel2::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::Level1::PlayerAttackDamage,
        GameConfig::Level1::PlayerAttackRange,
        GameConfig::Level1::PlayerAttackCooldown);

    sniperTarget.setPosition({
        GameConfig::PresentLevel2::SniperMapX * scale,
        (GameConfig::PresentLevel2::SniperMapY +
         GameConfig::PresentLevel2::SniperFrameSize) * scale
    });
    sniperTarget.setMaxHp(GameConfig::PresentLevel2::SniperHealth);
    sniperTarget.setHp(GameConfig::PresentLevel2::SniperHealth);

    if (!sniperTexture.loadFromFile(
            GameConfig::PresentLevel2::SniperSpritePath))
    {
        throw std::runtime_error(
            "No se pudo cargar el sprite del francotirador: " +
            std::string(GameConfig::PresentLevel2::SniperSpritePath));
    }
    sniperTexture.setSmooth(false);
    sniperSprite.emplace(sniperTexture);
    sniperSprite->setTextureRect(sf::IntRect(
        {0, 0},
        {
            GameConfig::PresentLevel2::SniperFrameSize,
            GameConfig::PresentLevel2::SniperFrameSize
        }));
    sniperSprite->setOrigin({
        static_cast<float>(GameConfig::PresentLevel2::SniperFrameSize),
        0.f
    });
    sniperSprite->setScale(
        {-scale * GameConfig::PresentLevel2::SniperVisualScale,
         scale * GameConfig::PresentLevel2::SniperVisualScale});
    sniperSprite->setPosition({
        GameConfig::PresentLevel2::SniperMapX * scale,
        GameConfig::PresentLevel2::SniperMapY * scale
    });

    if (!tankTexture.loadFromFile(
            GameConfig::PresentLevel2::TankSpritePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la animacion del tanque: " +
            std::string(GameConfig::PresentLevel2::TankSpritePath));
    }
    tankTexture.setSmooth(false);
    tankSprite.emplace(tankTexture);
    tankSprite->setTextureRect(sf::IntRect(
        {0, 0},
        {
            GameConfig::PresentLevel2::TankFrameWidth,
            GameConfig::PresentLevel2::TankFrameHeight
        }));
    tankAnimation.emplace(
        GameConfig::PresentLevel2::TankFrameWidth,
        GameConfig::PresentLevel2::TankFrameHeight);
    tankAnimation->attachSprite(*tankSprite);
    tankAnimation->addClip(
        "tank_disparando",
        0,
        GameConfig::PresentLevel2::TankFrameCount,
        GameConfig::PresentLevel2::TankFrameDuration,
        true);
    tankAnimation->play("tank_disparando");
    tankWorldPosition = {
        (GameConfig::PresentLevel2::TankMapX +
         GameConfig::PresentLevel2::TankFrameWidth * 0.5f) * scale,
        GameConfig::PresentLevel2::TankMapY * scale
    };
    tankSprite->setScale({
        -GameConfig::PresentLevel2::TankVisualScale,
        GameConfig::PresentLevel2::TankVisualScale
    });
    tankSprite->setPosition(tankWorldPosition);

    sf::Image maduroImage;
    if (!maduroImage.loadFromFile(
            GameConfig::PresentLevel2::MaduroSpritePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la animacion de Maduro: " +
            std::string(GameConfig::PresentLevel2::MaduroSpritePath));
    }
    maduroImage.createMaskFromColor(sf::Color::Black);
    if (!maduroTexture.loadFromImage(maduroImage))
    {
        throw std::runtime_error(
            "No se pudo crear la textura de Maduro");
    }
    maduroTexture.setSmooth(false);
    maduroSprite.emplace(maduroTexture);
    maduroAnimation.emplace(
        GameConfig::PresentLevel2::MaduroFrameSize,
        GameConfig::PresentLevel2::MaduroFrameSize);
    maduroAnimation->attachSprite(*maduroSprite);
    maduroAnimation->addClip(
        "maduro",
        0,
        GameConfig::PresentLevel2::MaduroFrameCount,
        GameConfig::PresentLevel2::MaduroFrameDuration,
        true);
    maduroAnimation->play("maduro");
    maduroSprite->setScale({
        -scale * GameConfig::PresentLevel2::MaduroVisualScale,
        scale * GameConfig::PresentLevel2::MaduroVisualScale
    });
    maduroSprite->setPosition({
        GameConfig::PresentLevel2::MaduroMapX * scale,
        GameConfig::PresentLevel2::MaduroMapY * scale
    });

    if (!firingGuardTexture.loadFromFile(
            GameConfig::PresentLevel2::FiringGuardSpritePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la animacion de guardias disparando: " +
            std::string(GameConfig::PresentLevel2::FiringGuardSpritePath));
    }
    firingGuardTexture.setSmooth(false);

    if (!tearGasBombTexture.loadFromFile(
            GameConfig::PresentLevel2::TearGasBombSpritePath))
    {
        throw std::runtime_error(
            "No se pudo cargar la bomba lacrimogena: " +
            std::string(GameConfig::PresentLevel2::TearGasBombSpritePath));
    }
    tearGasBombTexture.setSmooth(false);
    tearGasBombSprite.emplace(tearGasBombTexture);
    tearGasBombSprite->setTextureRect(sf::IntRect(
        {0, 0},
        {
            GameConfig::PresentLevel2::TearGasBombFrameSize,
            GameConfig::PresentLevel2::TearGasBombFrameSize
        }));
    tearGasBombSprite->setOrigin({
        GameConfig::PresentLevel2::TearGasBombFrameSize * 0.5f,
        GameConfig::PresentLevel2::TearGasBombFrameSize * 0.5f
    });

    const LevelWorldBounds bounds = getWorldBounds(window);
    const sf::FloatRect worldBounds(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    auto createdGuards = enemyFactory.createEnemies(
        "guardia_emboscada",
        GameConfig::PresentLevel2::AmbushGuardCount);
    for (std::size_t index = 0; index < createdGuards.size(); ++index)
    {
        std::unique_ptr<Enemy>& guard = createdGuards[index];
        const float angle =
            GameConfig::Soldier::FlankStartAngleRadians +
            GameConfig::Soldier::FullCircleRadians *
                static_cast<float>(index) /
                static_cast<float>(
                    GameConfig::PresentLevel2::AmbushGuardCount);
        const float mapX = std::clamp(
            GameConfig::PresentLevel2::PlayerStartMapX +
                std::cos(angle) *
                    GameConfig::PresentLevel2::AmbushGuardSpawnRadiusMap,
            64.f,
            GameConfig::PresentLevel2::MapImageWidth - 64.f);
        const float mapY = std::clamp(
            GameConfig::PresentLevel2::PlayerStartMapY +
                std::sin(angle) *
                    GameConfig::PresentLevel2::AmbushGuardSpawnRadiusMap,
            GameConfig::PresentLevel2::WalkableMinimumMapY,
            GameConfig::PresentLevel2::WalkableMaximumMapY);
        guard->setPosition({mapX * scale, mapY * scale});
        guard->setVisualScale(
            GameConfig::PresentLevel2::AmbushGuardVisualScale);

        Soldier* soldier = dynamic_cast<Soldier*>(guard.get());
        if (soldier == nullptr)
        {
            throw std::logic_error(
                "El tipo guardia_emboscada debe crear un Soldier");
        }
        soldier->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
        soldier->setEncirclementSlot(
            index,
            GameConfig::PresentLevel2::AmbushGuardCount,
            GameConfig::PresentLevel2::AmbushGuardFlankRadiusMap * scale,
            GameConfig::PresentLevel2::AmbushGuardVisualScale);
        ambushGuards.append(std::move(guard));
    }
}

Player& Level2Present::getPlayer()
{
    return player;
}

sf::Vector2f Level2Present::getPlayerPosition() const
{
    return player.getPosition();
}

void Level2Present::printMapCoordinates(
    const sf::Vector2i& pixelPosition) const
{
    const sf::Vector2f worldPosition =
        window->mapPixelToCoords(pixelPosition, getCameraView());
    const float scale = getWorldScale(window);

    std::cout << std::fixed << std::setprecision(1)
              << "Coordenadas del mapa: X="
              << worldPosition.x / scale
              << ", Y=" << worldPosition.y / scale
              << '\n';
}

void Level2Present::handleLevelEvent(sf::Event& event)
{
    if (const auto* mousePressed =
            event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mousePressed->button == sf::Mouse::Button::Left)
        {
            printMapCoordinates(mousePressed->position);
        }
        return;
    }

    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr || playerDefeated)
    {
        return;
    }

    if (keyPressed->code == sf::Keyboard::Key::E)
    {
        tryPickupExplosiveBomb();
    }
    else if (keyPressed->code == sf::Keyboard::Key::G)
    {
        launchExplosiveBomb(getWorldScale(window));
    }
    else if (keyPressed->code == sf::Keyboard::Key::F)
    {
        player.useMedkit();
    }
}

bool Level2Present::isInsideBusCollisionArea(
    const sf::Vector2f& position) const
{
    const float scale = getWorldScale(window);
    return position.x >=
               GameConfig::PresentLevel2::BusCollisionMinimumMapX * scale &&
           position.x <=
               GameConfig::PresentLevel2::BusCollisionMaximumMapX * scale &&
           position.y >=
               GameConfig::PresentLevel2::BusCollisionMinimumMapY * scale &&
           position.y <=
               GameConfig::PresentLevel2::BusCollisionMaximumMapY * scale;
}

void Level2Present::updateSniper(float deltaTime)
{
    sniperAnimationTimer += std::max(0.f, deltaTime);
    while (sniperAnimationTimer >=
           GameConfig::PresentLevel2::SniperFrameDuration)
    {
        sniperAnimationTimer -=
            GameConfig::PresentLevel2::SniperFrameDuration;
        sniperFrame =
            (sniperFrame + 1) % GameConfig::PresentLevel2::SniperFrameCount;
        sniperSprite->setTextureRect(sf::IntRect(
            {
                sniperFrame * GameConfig::PresentLevel2::SniperFrameSize,
                0
            },
            {
                GameConfig::PresentLevel2::SniperFrameSize,
                GameConfig::PresentLevel2::SniperFrameSize
            }));
    }

    sniperShotTimer -= std::max(0.f, deltaTime);
    if (sniperShotTimer <= 0.f)
    {
        fireSniperProjectile(getWorldScale(window));
        sniperShotTimer = GameConfig::PresentLevel2::SniperShotInterval;
    }
}

void Level2Present::fireSniperProjectile(float scale)
{
    ++sniperShotsFired;
    const bool homesIn = sniperShotsFired % 6 == 0;
    const sf::Vector2f start{
        GameConfig::PresentLevel2::SniperMapX * scale,
        (GameConfig::PresentLevel2::SniperMapY + 34.f) * scale
    };
    const sf::Vector2f target =
        player.getPosition() +
        sf::Vector2f{
            GameConfig::Animation::DefaultFrameWidth *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f,
            GameConfig::Animation::DefaultFrameHeight *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f
        };
    const sf::Vector2f offset = target - start;
    const float distance = std::sqrt(
        offset.x * offset.x + offset.y * offset.y);
    if (distance <= 0.f)
    {
        return;
    }

    const float speed =
        GameConfig::PresentLevel2::SniperProjectileSpeed * scale;
    sniperProjectiles.push_back({
        start,
        {offset.x / distance * speed, offset.y / distance * speed},
        GameConfig::PresentLevel2::SniperProjectileLifetime,
        homesIn
    });
}

void Level2Present::updateSniperProjectiles(float deltaTime)
{
    const float dt = std::max(0.f, deltaTime);
    const float scale = getWorldScale(window);
    const float speed =
        GameConfig::PresentLevel2::SniperProjectileSpeed * scale;
    const sf::Vector2f playerSize{
        GameConfig::Animation::DefaultFrameWidth *
            GameConfig::PresentLevel2::PlayerVisualScale,
        GameConfig::Animation::DefaultFrameHeight *
            GameConfig::PresentLevel2::PlayerVisualScale
    };
    const sf::FloatRect playerBounds(player.getPosition(), playerSize);

    for (std::size_t index = 0; index < sniperProjectiles.size();)
    {
        SniperProjectile& projectile = sniperProjectiles[index];
        projectile.remainingLifetime -= dt;
        const float radius =
            (projectile.homesIn
                 ? GameConfig::PresentLevel2::SniperSpecialProjectileRadius
                 : GameConfig::PresentLevel2::SniperProjectileRadius) *
            scale;
        const int steps = std::max(
            1,
            static_cast<int>(std::ceil(speed * dt / radius)));
        const float stepDuration = dt / static_cast<float>(steps);
        bool hitPlayer = false;

        for (int step = 0; step < steps; ++step)
        {
            if (projectile.homesIn)
            {
                const sf::Vector2f target =
                    player.getPosition() +
                    sf::Vector2f{
                        playerSize.x * 0.5f,
                        playerSize.y * 0.5f
                    };
                const sf::Vector2f offset = target - projectile.position;
                const float distance = std::sqrt(
                    offset.x * offset.x + offset.y * offset.y);
                if (distance > 0.f)
                {
                    projectile.velocity = {
                        offset.x / distance * speed,
                        offset.y / distance * speed
                    };
                }
            }

            projectile.position += projectile.velocity * stepDuration;
            const sf::FloatRect projectileBounds(
                {
                    projectile.position.x - radius,
                    projectile.position.y - radius
                },
                {radius * 2.f, radius * 2.f});

            if (!player.isDead() &&
                playerBounds.findIntersection(projectileBounds))
            {
                player.takeHazardDamage(
                    projectile.homesIn
                        ? GameConfig::PresentLevel2::
                              SniperSpecialProjectileDamage
                        : GameConfig::PresentLevel2::SniperProjectileDamage);
                hitPlayer = true;
                break;
            }
        }

        if (projectile.remainingLifetime <= 0.f || hitPlayer)
        {
            sniperProjectiles.erase(sniperProjectiles.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void Level2Present::drawSniperProjectiles()
{
    for (const SniperProjectile& projectile : sniperProjectiles)
    {
        const float radius =
            (projectile.homesIn
                 ? GameConfig::PresentLevel2::SniperSpecialProjectileRadius
                 : GameConfig::PresentLevel2::SniperProjectileRadius) *
            getWorldScale(window);
        sf::CircleShape shape(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition(projectile.position);
        shape.setFillColor(
            projectile.homesIn
                ? sf::Color(255, 75, 120)
                : sf::Color(255, 220, 90));
        window->draw(shape);
    }
}

void Level2Present::updateTank(float deltaTime, float scale)
{
    if (!tankActivated || tankHp <= 0 || !tankSprite)
    {
        return;
    }

    const float dt = std::max(0.f, deltaTime);
    const sf::Vector2f playerTarget =
        player.getPosition() +
        sf::Vector2f{
            GameConfig::Animation::DefaultFrameWidth *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f,
            GameConfig::Animation::DefaultFrameHeight *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f
        };
    const bool facingRight = playerTarget.x >= tankWorldPosition.x;
    const float horizontalScale =
        facingRight
            ? GameConfig::PresentLevel2::TankVisualScale
            : -GameConfig::PresentLevel2::TankVisualScale;
    tankSprite->setScale({
        horizontalScale,
        GameConfig::PresentLevel2::TankVisualScale
    });
    tankSprite->setPosition(tankWorldPosition);

    tankBombTimer -= dt;
    if (tankBombTimer <= 0.f)
    {
        launchTankBomb(scale);
        tankBombTimer = GameConfig::PresentLevel2::TankBombInterval;
    }
}

void Level2Present::activateTank(float mapX, float scale)
{
    tankWorldPosition = {
        (mapX + GameConfig::PresentLevel2::TankFrameWidth * 0.5f) * scale,
        GameConfig::PresentLevel2::TankMapY * scale
    };
    tankHp = GameConfig::PresentLevel2::TankHealth;
    tankBombTimer = 1.f;
    tankActivated = true;
    if (tankSprite)
    {
        tankSprite->setPosition(tankWorldPosition);
    }
    if (tankAnimation)
    {
        tankAnimation->play("tank_disparando", true);
    }
}

void Level2Present::launchTankBomb(float scale)
{
    const sf::Vector2f target =
        player.getPosition() +
        sf::Vector2f{
            GameConfig::Animation::DefaultFrameWidth *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f,
            GameConfig::Animation::DefaultFrameHeight *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f
        };
    const float direction =
        target.x < tankWorldPosition.x ? -1.f : 1.f;
    const sf::Vector2f start{
        tankWorldPosition.x +
            direction *
                GameConfig::PresentLevel2::TankFrameWidth *
                GameConfig::PresentLevel2::TankVisualScale * 0.35f,
        tankWorldPosition.y -
            GameConfig::PresentLevel2::TankFrameHeight *
                GameConfig::PresentLevel2::TankVisualScale * 0.58f
    };
    const sf::Vector2f difference = target - start;
    const float distance = std::sqrt(
        difference.x * difference.x + difference.y * difference.y);
    const float speed =
        GameConfig::PresentLevel2::TankBombSpeedMap * scale;
    const float flightDuration = std::clamp(
        distance / speed,
        0.65f,
        2.5f);
    tankBombs.push_back({
        start,
        target,
        start,
        0.f,
        flightDuration
    });
}

void Level2Present::updateTankBombs(float deltaTime, float scale)
{
    const float dt = std::max(0.f, deltaTime);
    const float arcHeight =
        GameConfig::PresentLevel2::TankBombArcHeightMap * scale;
    const float explosionRadius =
        GameConfig::PresentLevel2::TankBombExplosionRadiusMap * scale;
    const sf::Vector2f playerSize{
        GameConfig::Animation::DefaultFrameWidth *
            GameConfig::PresentLevel2::PlayerVisualScale,
        GameConfig::Animation::DefaultFrameHeight *
            GameConfig::PresentLevel2::PlayerVisualScale
    };

    for (std::size_t index = 0; index < tankBombs.size();)
    {
        TankBomb& bomb = tankBombs[index];
        bomb.elapsed += dt;
        const float progress = std::clamp(
            bomb.elapsed / bomb.flightDuration,
            0.f,
            1.f);
        bomb.position = bomb.start +
            (bomb.target - bomb.start) * progress;
        bomb.position.y -=
            std::sin(progress * 3.14159265359f) * arcHeight;

        if (progress >= 1.f)
        {
            const sf::Vector2f playerPosition = player.getPosition();
            const sf::Vector2f closestPoint{
                std::clamp(
                    bomb.target.x,
                    playerPosition.x,
                    playerPosition.x + playerSize.x),
                std::clamp(
                    bomb.target.y,
                    playerPosition.y,
                    playerPosition.y + playerSize.y)
            };
            const sf::Vector2f distance = bomb.target - closestPoint;
            if (!player.isDead() &&
                distance.x * distance.x + distance.y * distance.y <=
                    explosionRadius * explosionRadius)
            {
                player.takeHazardDamage(
                    GameConfig::PresentLevel2::TankBombDamage);
            }

            tankExplosions.push_back({bomb.target, 0.f});
            tankBombs.erase(tankBombs.begin() + index);
        }
        else
        {
            ++index;
        }
    }

    for (std::size_t index = 0; index < tankExplosions.size();)
    {
        tankExplosions[index].age += dt;
        if (tankExplosions[index].age >= tankExplosions[index].duration)
        {
            tankExplosions.erase(tankExplosions.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void Level2Present::drawTankBombs(float scale)
{
    const float bombRadius =
        GameConfig::PresentLevel2::TankBombVisualRadius * scale;
    for (const TankBomb& bomb : tankBombs)
    {
        sf::CircleShape shape(bombRadius);
        shape.setOrigin({bombRadius, bombRadius});
        shape.setPosition(bomb.position);
        shape.setFillColor(sf::Color(47, 43, 35));
        shape.setOutlineColor(sf::Color(210, 156, 63));
        shape.setOutlineThickness(2.f * scale);
        window->draw(shape);

        sf::CircleShape fuse(bombRadius * 0.3f);
        fuse.setOrigin({bombRadius * 0.3f, bombRadius * 0.3f});
        fuse.setPosition({
            bomb.position.x + bombRadius * 0.35f,
            bomb.position.y - bombRadius * 0.6f
        });
        fuse.setFillColor(sf::Color(255, 195, 55));
        window->draw(fuse);
    }

    for (const TankExplosion& explosion : tankExplosions)
    {
        const float progress = std::clamp(
            explosion.age / explosion.duration,
            0.f,
            1.f);
        const float radius =
            explosion.radiusMap * scale * (0.25f + 0.75f * progress);
        const std::uint8_t alpha =
            static_cast<std::uint8_t>(255.f * (1.f - progress));

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(explosion.position);
        outer.setFillColor(sf::Color(225, 75, 24, alpha));
        outer.setOutlineColor(sf::Color(255, 175, 45, alpha));
        outer.setOutlineThickness(4.f * scale);
        window->draw(outer);

        const float innerRadius = radius * 0.55f;
        sf::CircleShape inner(innerRadius);
        inner.setOrigin({innerRadius, innerRadius});
        inner.setPosition(explosion.position);
        inner.setFillColor(sf::Color(255, 208, 68, alpha));
        window->draw(inner);
    }
}

bool Level2Present::tryPickupExplosiveBomb()
{
    const float scale = getWorldScale(window);
    const sf::Vector2f playerPosition =
        player.getPosition() +
        sf::Vector2f{
            GameConfig::Animation::DefaultFrameWidth *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f,
            GameConfig::Animation::DefaultFrameHeight *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f
        };
    const float pickupRadius =
        GameConfig::PresentLevel2::ExplosiveBombPickupRadiusMap * scale;
    const float pickupRadiusSquared = pickupRadius * pickupRadius;

    for (std::size_t index = 0; index < explosiveBombPickups.size(); ++index)
    {
        const sf::Vector2f difference =
            explosiveBombPickups[index].position - playerPosition;
        if (difference.x * difference.x + difference.y * difference.y <=
            pickupRadiusSquared)
        {
            if (!player.addItem(std::make_unique<ExplosiveBombItem>()))
            {
                return false;
            }
            player.selectInventorySlot(0);
            explosiveBombPickups.erase(
                explosiveBombPickups.begin() + index);
            return true;
        }
    }
    return false;
}

void Level2Present::launchExplosiveBomb(float scale)
{
    Inventory& inventory = player.getInventory();
    Item* inventoryBomb = inventory.findFirst(ItemType::ExplosiveBomb);
    if (inventoryBomb == nullptr)
    {
        return;
    }

    const sf::Vector2f start =
        player.getPosition() +
        sf::Vector2f{
            GameConfig::Animation::DefaultFrameWidth *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f,
            GameConfig::Animation::DefaultFrameHeight *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f
        };
    const float direction = player.isFacingRight() ? 1.f : -1.f;
    const LevelWorldBounds bounds = getWorldBounds(window);
    const sf::Vector2f target{
        std::clamp(
            start.x +
                direction *
                    GameConfig::PresentLevel2::ExplosiveBombThrowRangeMap *
                    scale,
            bounds.minimum.x,
            bounds.maximum.x),
        start.y
    };
    const sf::Vector2f difference = target - start;
    const float distance = std::sqrt(
        difference.x * difference.x + difference.y * difference.y);
    const float flightDuration = std::clamp(
        distance /
            (GameConfig::PresentLevel2::ExplosiveBombFlightSpeedMap * scale),
        0.45f,
        1.5f);

    playerBombs.push_back({
        start,
        target,
        start,
        0.f,
        flightDuration
    });
    std::unique_ptr<Item> usedBomb = inventory.removeItem(inventoryBomb);
    if (!usedBomb)
    {
        playerBombs.pop_back();
        return;
    }

    usedBomb->use();
    player.selectInventorySlot(player.getSelectedInventorySlot());
}

void Level2Present::updatePlayerBombs(float deltaTime, float scale)
{
    const float dt = std::max(0.f, deltaTime);
    const float arcHeight =
        GameConfig::PresentLevel2::ExplosiveBombArcHeightMap * scale;
    const float explosionRadius =
        GameConfig::PresentLevel2::ExplosiveBombExplosionRadiusMap * scale;
    const float tankHalfWidth =
        GameConfig::PresentLevel2::TankFrameWidth *
        GameConfig::PresentLevel2::TankVisualScale * scale * 0.5f;
    const float tankHeight =
        GameConfig::PresentLevel2::TankFrameHeight *
        GameConfig::PresentLevel2::TankVisualScale * scale;
    const sf::Vector2f tankTopLeft{
        tankWorldPosition.x - tankHalfWidth,
        tankWorldPosition.y - tankHeight
    };
    const sf::Vector2f tankBottomRight{
        tankWorldPosition.x + tankHalfWidth,
        tankWorldPosition.y
    };

    for (std::size_t index = 0; index < playerBombs.size();)
    {
        PlayerBomb& bomb = playerBombs[index];
        bomb.elapsed += dt;
        const float progress = std::clamp(
            bomb.elapsed / bomb.flightDuration,
            0.f,
            1.f);
        bomb.position = bomb.start +
            (bomb.target - bomb.start) * progress;
        bomb.position.y -=
            std::sin(progress * 3.14159265359f) * arcHeight;

        if (progress >= 1.f)
        {
            tankExplosions.push_back({bomb.target, 0.f});
            if (tankActivated && tankHp > 0)
            {
                const sf::Vector2f closestPoint{
                    std::clamp(
                        bomb.target.x,
                        tankTopLeft.x,
                        tankBottomRight.x),
                    std::clamp(
                        bomb.target.y,
                        tankTopLeft.y,
                        tankBottomRight.y)
                };
                const sf::Vector2f difference =
                    bomb.target - closestPoint;
                if (difference.x * difference.x +
                        difference.y * difference.y <=
                    explosionRadius * explosionRadius)
                {
                    tankHp = std::max(
                        0,
                        tankHp -
                            GameConfig::PresentLevel2::ExplosiveBombDamage);
                    if (tankHp == 0)
                    {
                        tankBombs.clear();
                        tankExplosions.push_back({
                            {
                                tankWorldPosition.x,
                                tankWorldPosition.y -
                                    tankHeight * 0.5f
                            },
                            0.f,
                            GameConfig::PresentLevel2::
                                TankDestructionExplosionRadiusMap,
                            GameConfig::PresentLevel2::
                                TankDestructionExplosionDuration
                        });
                        tankActivated = false;
                        if (tankStage == 0)
                        {
                            tankStage = 1;
                            tankReinforcementTimer =
                                GameConfig::PresentLevel2::
                                    TankReinforcementSpawnDelay;
                            tankReinforcementWavePending = true;
                        }
                        else
                        {
                            tankStage = 2;
                        }
                    }
                }
            }
            playerBombs.erase(playerBombs.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void Level2Present::drawExplosiveBombPickups(float scale)
{
    if (!tearGasBombSprite)
    {
        return;
    }

    tearGasBombSprite->setTextureRect(sf::IntRect(
        {0, 0},
        {
            GameConfig::PresentLevel2::TearGasBombFrameSize,
            GameConfig::PresentLevel2::TearGasBombFrameSize
        }));
    tearGasBombSprite->setScale({scale * 0.9f, scale * 0.9f});
    for (const ExplosiveBombPickup& pickup : explosiveBombPickups)
    {
        tearGasBombSprite->setPosition({
            pickup.position.x,
            pickup.position.y - 10.f * scale
        });
        window->draw(*tearGasBombSprite);
    }
}

void Level2Present::drawPlayerBombs(float scale)
{
    if (!tearGasBombSprite)
    {
        return;
    }

    tearGasBombSprite->setScale({scale * 0.9f, scale * 0.9f});
    for (const PlayerBomb& bomb : playerBombs)
    {
        tearGasBombSprite->setPosition(bomb.position);
        window->draw(*tearGasBombSprite);
    }
}

void Level2Present::spawnMaduroDefenders(float scale)
{
    const std::size_t totalGuardCount =
        GameConfig::PresentLevel2::MaduroDefenderCount;
    firingGuards.reserve(firingGuards.size() + totalGuardCount);

    const float mapX =
        GameConfig::PresentLevel2::MaduroMapX -
        GameConfig::PresentLevel2::MaduroDefenderFrontOffsetMapX;
    for (std::size_t index = 0; index < totalGuardCount; ++index)
    {
        const float centeredIndex =
            static_cast<float>(index) -
            static_cast<float>(totalGuardCount - 1) * 0.5f;
        const float mapY = std::clamp(
            GameConfig::PresentLevel2::MaduroMapY +
                centeredIndex *
                    GameConfig::PresentLevel2::MaduroDefenderSpacingMapY,
            GameConfig::PresentLevel2::WalkableMinimumMapY,
            GameConfig::PresentLevel2::WalkableMaximumMapY);
        spawnFiringGuard(
            scale,
            {mapX, mapY},
            index,
            totalGuardCount);
    }

    maduroDefendersSpawned = true;
}

void Level2Present::spawnTankReinforcements(float scale)
{
    if (tankReinforcementsSpawned)
    {
        return;
    }

    const std::size_t guardCount =
        GameConfig::PresentLevel2::TankReinforcementGuardCount;
    auto createdGuards = enemyFactory.createEnemies(
        "guardia_emboscada",
        guardCount);
    const LevelWorldBounds bounds = getWorldBounds(window);
    const sf::FloatRect worldBounds(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    const sf::Vector2f playerPosition = player.getPosition();
    const float playerCenterMapX =
        playerPosition.x / scale +
        GameConfig::Animation::DefaultFrameWidth *
            GameConfig::PresentLevel2::PlayerVisualScale * 0.5f;
    const float playerCenterMapY =
        playerPosition.y / scale +
        GameConfig::Animation::DefaultFrameHeight *
            GameConfig::PresentLevel2::PlayerVisualScale * 0.5f;

    for (std::size_t index = 0; index < createdGuards.size(); ++index)
    {
        std::unique_ptr<Enemy>& guard = createdGuards[index];
        const float centeredIndex =
            static_cast<float>(index) -
            static_cast<float>(guardCount - 1) * 0.5f;
        const float mapX = std::clamp(
            playerCenterMapX +
                GameConfig::PresentLevel2::
                    TankReinforcementEntryOffsetMapX +
                static_cast<float>(index) *
                    GameConfig::PresentLevel2::
                        TankReinforcementEntrySpacingMapX,
            64.f,
            GameConfig::PresentLevel2::MapImageWidth - 64.f);
        const float mapY = std::clamp(
            playerCenterMapY +
                centeredIndex *
                    GameConfig::PresentLevel2::
                        TankReinforcementSpreadMapY,
            GameConfig::PresentLevel2::WalkableMinimumMapY,
            GameConfig::PresentLevel2::WalkableMaximumMapY);
        guard->setPosition({mapX * scale, mapY * scale});
        guard->setVisualScale(
            GameConfig::PresentLevel2::AmbushGuardVisualScale);

        Soldier* soldier = dynamic_cast<Soldier*>(guard.get());
        if (soldier == nullptr)
        {
            throw std::logic_error(
                "El tipo guardia_emboscada debe crear un Soldier");
        }
        soldier->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
        soldier->setEncirclementSlot(
            index,
            guardCount,
            GameConfig::PresentLevel2::AmbushGuardFlankRadiusMap * scale,
            GameConfig::PresentLevel2::AmbushGuardVisualScale);
        ambushGuards.append(std::move(guard));
    }

    tankReinforcementsSpawned = true;
}

void Level2Present::spawnFiringGuard(
    float scale,
    const sf::Vector2f& mapPosition,
    std::size_t staggerIndex,
    std::size_t totalGuardCount)
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    const sf::FloatRect worldBounds(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    auto guard = std::make_unique<Soldier>();
    guard->setFiringAnimation(
        firingGuardTexture,
        GameConfig::PresentLevel2::FiringGuardFrameSize,
        GameConfig::PresentLevel2::FiringGuardFrameSize,
        GameConfig::PresentLevel2::FiringGuardFrameCount,
        GameConfig::PresentLevel2::FiringGuardFrameDuration,
        GameConfig::PresentLevel2::FiringGuardVisualScale);
    guard->setRangedCombatStats(
        GameConfig::PresentLevel2::FiringGuardShotInterval,
        GameConfig::PresentLevel2::FiringGuardProjectileDamage,
        GameConfig::PresentLevel2::FiringGuardProjectileSpeed,
        GameConfig::PresentLevel2::FiringGuardShotInterval *
            static_cast<float>(staggerIndex) /
            static_cast<float>(totalGuardCount));
    guard->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
    guard->setPosition({
        mapPosition.x * scale,
        mapPosition.y * scale
    });
    firingGuards.push_back(std::move(guard));
}

void Level2Present::fireSecurityProjectile(
    const sf::Vector2f& position,
    float scale,
    int damage,
    bool firedByMaduro)
{
    const sf::Vector2f playerTarget =
        player.getPosition() +
        sf::Vector2f{
            GameConfig::Animation::DefaultFrameWidth *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f,
            GameConfig::Animation::DefaultFrameHeight *
                GameConfig::PresentLevel2::PlayerVisualScale * 0.5f
        };
    const sf::Vector2f offset = playerTarget - position;
    const float distance = std::sqrt(
        offset.x * offset.x + offset.y * offset.y);
    if (distance <= 0.f)
    {
        return;
    }

    const float speed =
        GameConfig::PresentLevel2::FiringGuardProjectileSpeed * scale;
    securityProjectiles.push_back({
        position,
        {offset.x / distance * speed, offset.y / distance * speed},
        GameConfig::PresentLevel2::FiringGuardProjectileLifetime,
        GameConfig::PresentLevel2::FiringGuardProjectileRadius * scale,
        damage,
        firedByMaduro
    });
}

void Level2Present::updateSecurityEncounter(float deltaTime, float scale)
{
    const float dt = std::max(0.f, deltaTime);
    const sf::Vector2f playerPosition = player.getPosition();
    const sf::Vector2f maduroPosition{
        GameConfig::PresentLevel2::MaduroMapX * scale,
        GameConfig::PresentLevel2::MaduroMapY * scale
    };
    const sf::Vector2f offset = playerPosition - maduroPosition;
    const float distanceSquared =
        offset.x * offset.x + offset.y * offset.y;

    const float maduroTriggerDistance =
        GameConfig::PresentLevel2::MaduroTriggerDistanceMap * scale;
    if (!maduroEncounterActivated &&
        distanceSquared <= maduroTriggerDistance * maduroTriggerDistance)
    {
        maduroEncounterActivated = true;
    }

    const float ringTriggerDistance =
        GameConfig::PresentLevel2::FiringGuardTriggerDistanceMap * scale;
    if (!maduroDefendersSpawned &&
        distanceSquared <= ringTriggerDistance * ringTriggerDistance)
    {
        spawnMaduroDefenders(scale);
    }

    if (!maduroEncounterActivated)
    {
        return;
    }

    maduroShotTimer -= dt;
    if (maduroShotTimer <= 0.f)
    {
        const sf::Vector2f muzzlePosition{
            (GameConfig::PresentLevel2::MaduroMapX - 38.f) * scale,
            (GameConfig::PresentLevel2::MaduroMapY + 36.f) * scale
        };
        fireSecurityProjectile(
            muzzlePosition,
            scale,
            GameConfig::PresentLevel2::MaduroShotDamage,
            true);
        maduroShotTimer =
            GameConfig::PresentLevel2::MaduroShotInterval;
    }

}

void Level2Present::updateSecurityProjectiles(float deltaTime)
{
    const float dt = std::max(0.f, deltaTime);
    const LevelWorldBounds bounds = getWorldBounds(window);
    const sf::FloatRect worldBounds(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    const sf::Vector2f playerSize{
        GameConfig::Animation::DefaultFrameWidth *
            GameConfig::PresentLevel2::PlayerVisualScale,
        GameConfig::Animation::DefaultFrameHeight *
            GameConfig::PresentLevel2::PlayerVisualScale
    };
    const sf::FloatRect playerBounds(player.getPosition(), playerSize);

    for (std::size_t index = 0; index < securityProjectiles.size();)
    {
        SecurityProjectile& projectile = securityProjectiles[index];
        projectile.remainingLifetime -= dt;
        const float speed = std::sqrt(
            projectile.velocity.x * projectile.velocity.x +
            projectile.velocity.y * projectile.velocity.y);
        const int steps = std::max(
            1,
            static_cast<int>(std::ceil(
                speed * dt /
                std::max(1.f, projectile.radius))));
        const float stepDuration = dt / static_cast<float>(steps);
        bool removeProjectile =
            projectile.remainingLifetime <= 0.f;

        for (int step = 0; step < steps && !removeProjectile; ++step)
        {
            projectile.position +=
                projectile.velocity * stepDuration;
            const sf::FloatRect projectileBounds(
                {
                    projectile.position.x - projectile.radius,
                    projectile.position.y - projectile.radius
                },
                {projectile.radius * 2.f, projectile.radius * 2.f});

            if (projectile.position.x < worldBounds.position.x ||
                projectile.position.x >
                    worldBounds.position.x + worldBounds.size.x ||
                projectile.position.y < worldBounds.position.y ||
                projectile.position.y >
                    worldBounds.position.y + worldBounds.size.y)
            {
                removeProjectile = true;
            }
            else if (!player.isDead() &&
                     playerBounds.findIntersection(projectileBounds))
            {
                player.takeHazardDamage(projectile.damage);
                removeProjectile = true;
            }
        }

        if (removeProjectile)
        {
            securityProjectiles.erase(
                securityProjectiles.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void Level2Present::drawSecurityProjectiles()
{
    for (const SecurityProjectile& projectile : securityProjectiles)
    {
        sf::CircleShape shape(projectile.radius);
        shape.setOrigin({projectile.radius, projectile.radius});
        shape.setPosition(projectile.position);
        shape.setFillColor(
            projectile.firedByMaduro
                ? sf::Color(255, 75, 120)
                : sf::Color(255, 220, 90));
        window->draw(shape);
    }
}

void Level2Present::updateTearGasBombs(float deltaTime)
{
    const float dt = std::max(0.f, deltaTime);
    const float scale = getWorldScale(window);

    tearGasBombTimer -= dt;
    if (tearGasBombTimer <= 0.f)
    {
        static std::mt19937 randomEngine{std::random_device{}()};
        std::uniform_real_distribution<float> interval(
            GameConfig::PresentLevel2::TearGasBombMinimumInterval,
            GameConfig::PresentLevel2::TearGasBombMaximumInterval);
        std::uniform_real_distribution<float> horizontalOffset(-220.f, 220.f);
        std::uniform_real_distribution<float> targetOffset(-100.f, 100.f);
        std::uniform_real_distribution<float> fallSpeed(210.f, 270.f);
        std::uniform_real_distribution<float> horizontalSpeed(-35.f, 35.f);

        const float playerMapX =
            player.getPosition().x / scale;
        const float playerMapY =
            player.getPosition().y / scale;
        const float bombMapX = std::clamp(
            playerMapX + horizontalOffset(randomEngine),
            100.f,
            GameConfig::PresentLevel2::MapImageWidth - 100.f);
        const float targetMapY = std::clamp(
            playerMapY + targetOffset(randomEngine),
            GameConfig::PresentLevel2::WalkableMinimumMapY,
            GameConfig::PresentLevel2::WalkableMaximumMapY);

        tearGasBombs.push_back({
            {bombMapX * scale, -80.f * scale},
            {
                horizontalSpeed(randomEngine) * scale,
                fallSpeed(randomEngine) * scale
            },
            targetMapY * scale
        });
        tearGasBombTimer = interval(randomEngine);
    }

    for (std::size_t index = 0; index < tearGasBombs.size();)
    {
        TearGasBomb& bomb = tearGasBombs[index];
        bomb.position += bomb.velocity * dt;
        bomb.animationTimer += dt;
        if (bomb.animationTimer >=
            GameConfig::PresentLevel2::TearGasBombFrameDuration)
        {
            bomb.animationTimer -=
                GameConfig::PresentLevel2::TearGasBombFrameDuration;
            bomb.frame =
                (bomb.frame + 1) %
                GameConfig::PresentLevel2::TearGasBombFrameCount;
        }

        if (bomb.position.y >= bomb.targetY)
        {
            tearGasClouds.push_back({
                {bomb.position.x, bomb.targetY},
                0.f
            });
            tearGasBombs.erase(tearGasBombs.begin() + index);
        }
        else
        {
            ++index;
        }
    }

    for (std::size_t index = 0; index < tearGasClouds.size();)
    {
        tearGasClouds[index].age += dt;
        if (tearGasClouds[index].age >=
            GameConfig::PresentLevel2::TearGasCloudDuration)
        {
            tearGasClouds.erase(tearGasClouds.begin() + index);
        }
        else
        {
            ++index;
        }
    }
}

void Level2Present::drawTearGasBombs()
{
    const float scale = getWorldScale(window);

    if (tearGasBombSprite)
    {
        for (const TearGasBomb& bomb : tearGasBombs)
        {
            tearGasBombSprite->setTextureRect(sf::IntRect(
                {
                    bomb.frame *
                        GameConfig::PresentLevel2::TearGasBombFrameSize,
                    0
                },
                {
                    GameConfig::PresentLevel2::TearGasBombFrameSize,
                    GameConfig::PresentLevel2::TearGasBombFrameSize
                }));
            tearGasBombSprite->setScale({
                scale * 0.9f,
                scale * 0.9f
            });
            tearGasBombSprite->setPosition(bomb.position);
            window->draw(*tearGasBombSprite);
        }
    }

    for (const TearGasCloud& cloud : tearGasClouds)
    {
        const float progress =
            cloud.age /
            GameConfig::PresentLevel2::TearGasCloudDuration;
        const std::uint8_t alpha =
            static_cast<std::uint8_t>(18.f * (1.f - progress));

        for (int puff = 0; puff < 14; ++puff)
        {
            const float angle =
                static_cast<float>(puff) * 0.72f;
            const float puffRadius =
                GameConfig::PresentLevel2::TearGasCloudRadius *
                scale * (0.48f + (puff % 4) * 0.12f);
            sf::CircleShape shape(puffRadius);
            shape.setOrigin({puffRadius, puffRadius});
            shape.setPosition({
                cloud.position.x +
                    std::cos(angle) *
                        GameConfig::PresentLevel2::TearGasCloudRadius *
                        scale * 0.65f,
                cloud.position.y +
                    std::sin(angle) *
                        GameConfig::PresentLevel2::TearGasCloudRadius *
                        scale * 0.32f
            });
            shape.setFillColor(sf::Color(120, 130, 115, alpha));
            window->draw(shape);
        }
    }
}

void Level2Present::updatePlayerWeapon(float deltaTime)
{
    Weapon* weapon = player.getEquippedWeapon();
    if (weapon == nullptr)
    {
        return;
    }

    weapon->updateFireCooldown(deltaTime);
    if (playerDefeated ||
        sniperTarget.getHp() <= 0 ||
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
        !weapon->tryFire())
    {
        return;
    }

    const sf::Vector2f playerPosition = player.getPosition();
    const float direction = player.isFacingRight() ? 1.f : -1.f;
    playerBullets.append(Bullet(
        {
            playerPosition.x +
                direction * GameConfig::Level1::PlayerBulletSpawnOffsetX,
            playerPosition.y + GameConfig::Level1::PlayerBulletSpawnOffsetY
        },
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
                inventory.removeAt(index);
                player.selectInventorySlot(0);
                break;
            }
        }
    }
}

void Level2Present::updatePlayerBullets(float deltaTime)
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    const sf::FloatRect worldBounds(
        bounds.minimum,
        bounds.maximum - bounds.minimum);
    const Designar::DynArray<sf::FloatRect> noCollisionAreas;
    Designar::DynArray<Entity*> targets;
    if (sniperTarget.getHp() > 0)
    {
        targets.append(&sniperTarget);
    }
    for (std::size_t index = 0; index < ambushGuards.size(); ++index)
    {
        const std::unique_ptr<Enemy>& guard = ambushGuards[index];
        if (guard->getHp() > 0)
        {
            targets.append(guard.get());
        }
    }
    for (const std::unique_ptr<Soldier>& guard : firingGuards)
    {
        if (guard->getHp() > 0)
        {
            targets.append(guard.get());
        }
    }

    for (std::size_t index = 0; index < playerBullets.size();)
    {
        if (!playerBullets[index].update(
                deltaTime,
                targets,
                noCollisionAreas,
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

void Level2Present::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds>)
{
    if (playerDefeated || levelCompleted)
    {
        return;
    }

    if (maduroAnimation)
    {
        maduroAnimation->update(deltaTime);
    }
    if (tankActivated && tankHp > 0 && tankAnimation)
    {
        tankAnimation->update(deltaTime);
    }
    const sf::Vector2f previousPosition = player.getPosition();
    player.update(deltaTime);

    const LevelWorldBounds bounds = getWorldBounds(window);
    const float scale = getWorldScale(window);
    sf::Vector2f position = player.getPosition();
    position.x = std::clamp(position.x, bounds.minimum.x, bounds.maximum.x);
    position.y = std::clamp(
        position.y,
        GameConfig::PresentLevel2::WalkableMinimumMapY * scale,
        GameConfig::PresentLevel2::WalkableMaximumMapY * scale);

    if (isInsideBusCollisionArea(position))
    {
        sf::Vector2f resolvedPosition = previousPosition;
        if (!isInsideBusCollisionArea(
                {position.x, previousPosition.y}))
        {
            resolvedPosition.x = position.x;
        }
        if (!isInsideBusCollisionArea(
                {resolvedPosition.x, position.y}))
        {
            resolvedPosition.y = position.y;
        }
        position = resolvedPosition;
    }
    player.setPosition(position);
    if (tankReinforcementWavePending)
    {
        tankReinforcementTimer -= std::max(0.f, deltaTime);
        if (tankReinforcementTimer <= 0.f)
        {
            spawnTankReinforcements(scale);
            tankReinforcementWavePending = false;
        }
    }
    if (!tankActivated &&
        tankStage == 0 &&
        position.x >=
            GameConfig::PresentLevel2::TankActivationAfterSniperMapX * scale)
    {
        activateTank(GameConfig::PresentLevel2::TankMapX, scale);
    }
    else if (
        !tankActivated &&
        tankStage == 1 &&
        position.x >=
            GameConfig::PresentLevel2::SecondTankActivationMapX * scale)
    {
        activateTank(GameConfig::PresentLevel2::SecondTankMapX, scale);
    }
    updateTank(deltaTime, scale);
    updateTankBombs(deltaTime, scale);
    updatePlayerBombs(deltaTime, scale);
    updateSecurityEncounter(deltaTime, scale);

    for (std::size_t index = 0; index < ambushGuards.size();)
    {
        Enemy& guard = *ambushGuards[index];
        guard.updateAI(deltaTime, player);

        sf::Vector2f guardPosition = guard.getPosition();
        guardPosition.x = std::clamp(
            guardPosition.x,
            bounds.minimum.x,
            bounds.maximum.x);
        guardPosition.y = std::clamp(
            guardPosition.y,
            GameConfig::PresentLevel2::WalkableMinimumMapY * scale,
            GameConfig::PresentLevel2::WalkableMaximumMapY * scale);
        guard.setPosition(guardPosition);

        if (!playerDefeated)
        {
            player.attackTarget(guard);
        }

        if (guard.isDead())
        {
            spawnEnemyDrop(guard.getPosition());
            ambushGuards.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }

    for (std::size_t index = 0; index < firingGuards.size();)
    {
        Soldier& guard = *firingGuards[index];
        guard.updateAI(deltaTime, player);

        sf::Vector2f guardPosition = guard.getPosition();
        guardPosition.x = std::clamp(
            guardPosition.x,
            bounds.minimum.x,
            bounds.maximum.x);
        guardPosition.y = std::clamp(
            guardPosition.y,
            GameConfig::PresentLevel2::WalkableMinimumMapY * scale,
            GameConfig::PresentLevel2::WalkableMaximumMapY * scale);
        guard.setPosition(guardPosition);

        if (guard.isDead())
        {
            spawnEnemyDrop(guard.getPosition());
            firingGuards.erase(firingGuards.begin() + index);
        }
        else
        {
            ++index;
        }
    }

    if (!sniperActivated &&
        (position.x != previousPosition.x ||
         position.y != previousPosition.y))
    {
        sniperActivated = true;
    }
    if (sniperActivated)
    {
        if (sniperTarget.getHp() > 0)
        {
            updateSniper(deltaTime);
        }
    }
    updateSniperProjectiles(deltaTime);
    updateSecurityProjectiles(deltaTime);
    updateTearGasBombs(deltaTime);

    if (!playerDefeated && sniperTarget.getHp() > 0)
    {
        player.attackTarget(sniperTarget);
    }

    if (!playerDefeated)
    {
        updatePlayerWeapon(deltaTime);
        updatePlayerBullets(deltaTime);
    }

    if (sniperTarget.getHp() <= 0 && !sniperDropSpawned)
    {
        spawnEnemyDrop(sniperTarget.getPosition());
        sniperDropSpawned = true;
    }

    const sf::Vector2f offsetToMaduro =
        position -
        sf::Vector2f{
            GameConfig::PresentLevel2::MaduroMapX * scale,
            GameConfig::PresentLevel2::MaduroMapY * scale
        };
    const float distanceToMaduroSquared =
        offsetToMaduro.x * offsetToMaduro.x +
        offsetToMaduro.y * offsetToMaduro.y;
    const float completionDistance =
        GameConfig::PresentLevel2::MaduroCompletionDistanceMap * scale;

    if (player.isDead())
    {
        playerDefeated = true;
        triggerDefeat();
    }
    else if (
        maduroDefendersSpawned &&
        firingGuards.empty() &&
        distanceToMaduroSquared <=
            completionDistance * completionDistance)
    {
        levelCompleted = true;
        triggerVictory();
    }
}

void Level2Present::drawWorld()
{
    if (sniperSprite && sniperTarget.getHp() > 0)
    {
        window->draw(*sniperSprite);
    }
    drawSniperProjectiles();
    drawTearGasBombs();
    drawExplosiveBombPickups(getWorldScale(window));

    struct CharacterDrawItem
    {
        float y;
        Entity* entity;
        sf::Sprite* sprite;
    };

    std::vector<CharacterDrawItem> renderOrder;
    renderOrder.reserve(
        ambushGuards.size() + firingGuards.size() + 3);
    renderOrder.push_back({player.getPosition().y, &player, nullptr});
    for (std::size_t index = 0; index < ambushGuards.size(); ++index)
    {
        Enemy* guard = ambushGuards[index].get();
        renderOrder.push_back({guard->getPosition().y, guard, nullptr});
    }
    if (tankActivated && tankHp > 0 && tankSprite)
    {
        renderOrder.push_back({
            tankSprite->getPosition().y,
            nullptr,
            &*tankSprite
        });
    }
    if (maduroSprite)
    {
        renderOrder.push_back({
            maduroSprite->getPosition().y,
            nullptr,
            &*maduroSprite
        });
    }
    for (const std::unique_ptr<Soldier>& guard : firingGuards)
    {
        renderOrder.push_back({
            guard->getPosition().y,
            guard.get(),
            nullptr
        });
    }
    std::sort(
        renderOrder.begin(),
        renderOrder.end(),
        [](const CharacterDrawItem& left, const CharacterDrawItem& right)
        {
            return left.y < right.y;
        });

    for (const CharacterDrawItem& item : renderOrder)
    {
        if (item.entity != nullptr)
        {
            item.entity->draw(*window);
        }
        else if (item.sprite != nullptr)
        {
            window->draw(*item.sprite);
        }

        if (item.entity == &player)
        {
            if (Weapon* weapon = player.getEquippedWeapon())
            {
                const sf::Vector2f playerPosition = player.getPosition();
                const float facingOffset = player.isFacingRight()
                    ? GameConfig::Level1::EquippedWeaponFacingOffset
                    : -GameConfig::Level1::EquippedWeaponFacingOffset;
                weapon->setPosition({
                    playerPosition.x + facingOffset,
                    playerPosition.y +
                        GameConfig::Level1::EquippedWeaponHeightOffset
                });
                weapon->getAnimation().setFacingRight(
                    player.isFacingRight());
                weapon->drawHeld(*window);
            }
        }
    }

    for (const Bullet& bullet : playerBullets)
    {
        bullet.draw(*window);
    }
    drawSecurityProjectiles();
    drawTankBombs(getWorldScale(window));
    drawPlayerBombs(getWorldScale(window));
}

void Level2Present::drawHud()
{
    const sf::Vector2u windowSize = window->getSize();
    const auto drawHealthBar =
        [this](const sf::Vector2f& position,
               int hp,
               int maxHp,
               const sf::Color& color)
    {
        const sf::Vector2f size{
            GameConfig::Level2::HealthBarWidth,
            GameConfig::Level2::HealthBarHeight
        };
        sf::RectangleShape background(size);
        background.setPosition(position);
        background.setFillColor(GameConfig::Level2::HealthBarBackground);
        window->draw(background);

        const float fraction = maxHp > 0
            ? std::clamp(
                  static_cast<float>(hp) / static_cast<float>(maxHp),
                  0.f,
                  1.f)
            : 0.f;
        sf::RectangleShape fill({size.x * fraction, size.y});
        fill.setPosition(position);
        fill.setFillColor(color);
        window->draw(fill);
    };

    drawHealthBar(
        {
            GameConfig::Level2::HealthBarMargin,
            GameConfig::Level2::HealthBarMargin
        },
        player.getHp(),
        player.getMaxHp(),
        GameConfig::Level2::PlayerHealthBarColor);

    if (tankActivated && tankHp > 0)
    {
        drawHealthBar(
            {
                static_cast<float>(windowSize.x) -
                    GameConfig::Level2::EnemyHealthBarRightOffset,
                GameConfig::Level2::HealthBarMargin +
                    GameConfig::Level2::HealthBarHeight + 8.f
            },
            tankHp,
            GameConfig::PresentLevel2::TankHealth,
            GameConfig::Level2::EnemyHealthBarColor);
    }

    if (sniperTarget.getHp() > 0)
    {
        drawHealthBar(
            {
                static_cast<float>(windowSize.x) -
                    GameConfig::Level2::EnemyHealthBarRightOffset,
                GameConfig::Level2::HealthBarMargin
            },
            sniperTarget.getHp(),
            sniperTarget.getMaxHp(),
            GameConfig::Level2::EnemyHealthBarColor);
    }

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        drawAmmoCounter(weapon->getAmmo());
    }
}

void Level2Present::drawAmmoCounter(int ammo)
{
    const sf::Vector2f panelPosition{
        GameConfig::Level1::AmmoPanelX,
        GameConfig::Level1::AmmoPanelY
    };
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
        const auto drawSegment =
            [&](bool enabled, const GameConfig::Rect& segment)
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
        drawSegment(
            segments[digit][6],
            GameConfig::Level1::AmmoSegmentMiddle);
    };

    const int clampedAmmo = std::clamp(ammo, 0, 99);
    drawDigit(
        clampedAmmo / 10,
        {
            GameConfig::Level1::AmmoFirstDigitX,
            GameConfig::Level1::AmmoDigitY
        });
    drawDigit(
        clampedAmmo % 10,
        {
            GameConfig::Level1::AmmoSecondDigitX,
            GameConfig::Level1::AmmoDigitY
        });
}

void Level2Present::spawnEncounter(int, const LevelEncounter&)
{
}
