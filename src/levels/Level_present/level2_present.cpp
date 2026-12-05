#include "levels/Level_present/level2_present.hpp"

#include "GameConfig.hpp"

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
    player.setVisualScale(GameConfig::PresentLevel2::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::Level1::PlayerAttackDamage,
        GameConfig::Level1::PlayerAttackRange,
        GameConfig::Level1::PlayerAttackCooldown);
    if (!player.addItem(std::make_unique<Weapon>()))
    {
        throw std::runtime_error(
            "No se pudo equipar el arma inicial del jugador");
    }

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
    if (keyPressed != nullptr &&
        !playerDefeated &&
        keyPressed->code == sf::Keyboard::Key::F)
    {
        player.useMedkit();
    }
}

bool Level2Present::isInsideSniperCollisionArea(
    const sf::Vector2f& position) const
{
    const float scale = getWorldScale(window);
    return position.x >=
               GameConfig::PresentLevel2::SniperCollisionMinimumMapX * scale &&
           position.x <=
               GameConfig::PresentLevel2::SniperCollisionMaximumMapX * scale &&
           position.y >=
               GameConfig::PresentLevel2::SniperCollisionMinimumMapY * scale &&
           position.y <=
               GameConfig::PresentLevel2::SniperCollisionMaximumMapY * scale;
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

    for (std::size_t index = 0; index < playerBullets.size();)
    {
        if (!playerBullets[index].update(
                deltaTime,
                sniperTarget,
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

    if (isInsideSniperCollisionArea(position))
    {
        sf::Vector2f resolvedPosition = previousPosition;
        if (!isInsideSniperCollisionArea(
                {position.x, previousPosition.y}))
        {
            resolvedPosition.x = position.x;
        }
        if (!isInsideSniperCollisionArea(
                {resolvedPosition.x, position.y}))
        {
            resolvedPosition.y = position.y;
        }
        position = resolvedPosition;
    }
    player.setPosition(position);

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
    updateTearGasBombs(deltaTime);

    if (!playerDefeated && sniperTarget.getHp() > 0)
    {
        player.attackTarget(sniperTarget);
        updatePlayerWeapon(deltaTime);
        updatePlayerBullets(deltaTime);
    }

    if (player.isDead())
    {
        playerDefeated = true;
        triggerDefeat();
    }
    else if (sniperTarget.getHp() <= 0)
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

    for (const Bullet& bullet : playerBullets)
    {
        bullet.draw(*window);
    }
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
