#include "include/levels/level_past/PastLevel2.hpp"
#include "include/GameConfig.hpp"
#include "include/item/BoneItem.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include "include/managers/CombatHudRenderer.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
#include <utility>

namespace
{
float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::PastLevel2::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::PastLevel2::MapImageWidth * scale,
            GameConfig::PastLevel2::MapImageHeight * scale
        }
    };
}

}

PastLevel2::PastLevel2(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::PastLevel2::BackgroundPath,
          PastLevel2EncounterDirector::createEncounters(window),
          getWorldBounds(window))
{
    enemyEncounterManager.setProjectileHitCallback(
        [this]()
        {
            playSoundEffect("damage");
        });
    const LevelWorldBounds bounds = getWorldBounds(window);
    const sf::FloatRect collisionBounds(
        bounds.minimum,
        bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    weaponSystemConfig = {
        GameConfig::PastLevel2::PlayerBulletSpawnOffsetX * scale,
        GameConfig::PastLevel2::PlayerBulletSpawnOffsetY * scale,
        GameConfig::PastLevel2::PlayerBulletSpeed * scale,
        GameConfig::PastLevel2::PlayerBulletColor,
        GameConfig::Bullet::Radius * scale,
        GameConfig::PastLevel2::EquippedWeaponFacingOffset * scale,
        GameConfig::PastLevel2::EquippedWeaponHeightOffset * scale
    };
    collisionSystem.configure(
        collisionBounds,
        GameConfig::PastLevel2::BodyHalfWidth,
        GameConfig::PastLevel2::BodyHeight,
        GameConfig::PastLevel2::WalkableMinimumMapY * scale,
        GameConfig::PastLevel2::WalkableMaximumMapY * scale);
    collisionSystem.initializeFromObstacles(
        GameConfig::PastLevel2::CollisionObstacles.data(),
        GameConfig::PastLevel2::CollisionObstacles.size(),
        scale);

    player.setPosition({
        GameConfig::PastLevel2::PlayerStartMapX * scale,
        GameConfig::PastLevel2::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::PastLevel2::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::Player::AttackDamage,
        GameConfig::Player::AttackRange,
        GameConfig::Player::AttackCooldown);

    auto bone = std::make_unique<BoneItem>();
    bone->setPosition({
        player.getPosition().x + GameConfig::PastLevel2::BoneSpawnOffsetX,
        player.getPosition().y
    });
    addWorldItem(std::move(bone));
    setItemPickupRadius(GameConfig::PastLevel2::BonePickupRadius);
    addEnemyDropRule(35, []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(15, []() { return std::make_unique<BoneItem>(); });
}

Player& PastLevel2::getPlayer()
{
    return player;
}

sf::Vector2f PastLevel2::getPlayerPosition() const
{
    return player.getPosition();
}

void PastLevel2::handleLevelEvent(sf::Event&)
{
}

void PastLevel2::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const sf::Vector2f previousPosition = player.getPosition();
    player.update(deltaTime, !playerDefeated);
    collisionSystem.resolveMovement(
        player,
        previousPosition,
        activeArenaBounds);

    const float dt = std::max(0.f, deltaTime);
    campfireAnimationTimer += dt;
    campfireDamageTimer = std::max(0.f, campfireDamageTimer - dt);
    mistTimer += dt;
    const float scale = getWorldScale(window);
    const sf::Vector2f campfirePosition(
        GameConfig::PastLevel2::CampfireMapX * scale,
        GameConfig::PastLevel2::CampfireMapY * scale);
    const sf::Vector2f fireDistance =
        player.getPosition() - campfirePosition;
    const float fireRadius =
        GameConfig::PastLevel2::CampfireDamageRadius * scale;
    if (!playerDefeated &&
        fireDistance.x * fireDistance.x + fireDistance.y * fireDistance.y <=
            fireRadius * fireRadius &&
        campfireDamageTimer <= 0.f)
    {
        player.takeHazardDamage(GameConfig::PastLevel2::CampfireDamage);
        campfireDamageTimer =
            GameConfig::PastLevel2::CampfireDamageInterval;
    }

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

    const EnemyEncounterManager::BeforeUpdate attackPlayer =
        [](Enemy& enemy, Player& activePlayer)
        {
            activePlayer.attackTarget(enemy);
        };
    const EnemyEncounterManager::OnEnemyRemoved dropItems =
        [this](Enemy& enemy)
        {
            spawnEnemyDrop(enemy.getPosition());
        };
    enemyEncounterManager.updateEncounterEnemies(
        deltaTime,
        player,
        collisionSystem,
        activeArenaBounds,
        {
            GameConfig::PastLevel2::EnemyEntryArrivalDistance,
            true,
            true,
            false
        },
        attackPlayer,
        dropItems);
    enemyEncounterManager.updateLooseEnemies(
        deltaTime,
        player,
        collisionSystem,
        attackPlayer,
        dropItems);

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
        if (areAllEncountersCompleted() && !levelCompleted)
        {
            levelCompleted = true;
            triggerVictory();
        }
    }
}

void PastLevel2::drawWorld()
{
    drawCampfire();
    drawWalkableMist();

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
}

void PastLevel2::drawCampfire()
{
    const float scale = getWorldScale(window);
    const sf::Vector2f position(
        GameConfig::PastLevel2::CampfireMapX * scale,
        (GameConfig::PastLevel2::CampfireMapY +
         GameConfig::PastLevel2::CampfireVisualOffsetMapY) * scale);
    const float flicker = std::sin(campfireAnimationTimer * 12.f);

    sf::CircleShape embers(18.f * scale);
    embers.setOrigin({18.f * scale, 18.f * scale});
    embers.setScale({1.8f, 0.45f});
    embers.setPosition({position.x, position.y + 5.f * scale});
    embers.setFillColor(sf::Color(53, 28, 12, 210));
    window->draw(embers);

    for (int flameIndex = 0; flameIndex < 3; ++flameIndex)
    {
        const float height =
            (22.f + static_cast<float>(flameIndex) * 4.f +
             flicker * 3.f) * scale;
        const float radius = height * 0.42f;
        sf::CircleShape flame(radius);
        flame.setOrigin({radius, radius});
        flame.setScale({0.62f, 1.45f});
        flame.setPosition({
            position.x + (static_cast<float>(flameIndex) - 1.f) *
                9.f * scale,
            position.y - height * 0.38f
        });
        flame.setFillColor(
            flameIndex == 1
                ? sf::Color(255, 190, 65, 245)
                : sf::Color(232, 78, 28, 230));
        window->draw(flame);
    }
}

void PastLevel2::drawWalkableMist()
{
    const float scale = getWorldScale(window);
    const sf::View& camera = getCameraView();
    const sf::Vector2f cameraCenter = camera.getCenter();
    const sf::Vector2f cameraSize = camera.getSize();
    const sf::FloatRect& worldBounds = collisionSystem.getWorldBounds();
    const float left = std::max(
        worldBounds.position.x,
        cameraCenter.x - cameraSize.x * 0.5f);
    const float right = std::min(
        worldBounds.position.x + worldBounds.size.x,
        cameraCenter.x + cameraSize.x * 0.5f);
    const float top =
        (GameConfig::PastLevel2::WalkableMinimumMapY - 55.f) * scale;
    const float bottom =
        (GameConfig::PastLevel2::WalkableMinimumMapY + 55.f) * scale;

    sf::VertexArray mistBand(sf::PrimitiveType::TriangleStrip, 4);
    mistBand[0].position = {left, top};
    mistBand[0].color = sf::Color(145, 165, 165, 0);
    mistBand[1].position = {left, bottom};
    mistBand[1].color = sf::Color(145, 165, 165, 70);
    mistBand[2].position = {right, top};
    mistBand[2].color = sf::Color(145, 165, 165, 0);
    mistBand[3].position = {right, bottom};
    mistBand[3].color = sf::Color(145, 165, 165, 70);
    window->draw(mistBand);

    const float spacing = 210.f * scale;
    const float drift = std::fmod(mistTimer * 18.f, spacing);
    const float firstCloud =
        std::floor((left - drift) / spacing) * spacing + drift;
    for (float x = firstCloud; x < right + spacing; x += spacing)
    {
        const float phase = mistTimer * 0.6f + x * 0.003f;
        const float radius = 68.f * scale;
        sf::CircleShape cloud(radius);
        cloud.setOrigin({radius, radius});
        cloud.setScale({2.2f, 0.8f});
        cloud.setPosition({
            x,
            (GameConfig::PastLevel2::WalkableMinimumMapY + 5.f +
             std::sin(phase) * 12.f) * scale
        });
        cloud.setFillColor(sf::Color(163, 177, 175, 78));
        window->draw(cloud);
    }
}

void PastLevel2::drawHud()
{
    const sf::Vector2f position(
        GameConfig::PastLevel2::HealthBarMargin,
        GameConfig::PastLevel2::HealthBarMargin);
    const sf::Vector2f size(
        GameConfig::PastLevel2::HealthBarWidth,
        GameConfig::PastLevel2::HealthBarHeight);

    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        GameConfig::PastLevel2::HealthBarBackground,
        GameConfig::PastLevel2::PlayerHealthBarColor);

    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        CombatHudRenderer::drawAmmoCounter(*window, weapon->getAmmo());
    }

    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    if (!enemies.is_empty())
    {
        CombatHudRenderer::drawHealthBar(
            *window,
            {
                static_cast<float>(window->getSize().x) - size.x -
                    GameConfig::PastLevel2::HealthBarMargin,
                position.y
            },
            size,
            enemies[0]->getHp(),
            enemies[0]->getMaxHp(),
            GameConfig::PastLevel2::HealthBarBackground,
            sf::Color(220, 65, 65));
    }
}

void PastLevel2::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (encounterDirector.spawnEncounter(
            encounterIndex,
            encounter,
            enemyEncounterManager,
            collisionSystem,
            window) ==
        PastLevel2EncounterDirector::SpawnResult::CompletedImmediately)
    {
        completeEncounter(encounterIndex);
    }
}
