
#include "include/levels/Level_present/level2.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/shared/Enemy.hpp"
#include "include/item/Medkit.hpp"
#include "include/item/Weapon.hpp"
#include "include/levels/Level_present/potions/PotionHudRenderer.hpp"
#include "include/managers/CombatHudRenderer.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <random>

namespace
{

float getWorldScale(const sf::RenderWindow* window)
{
    return static_cast<float>(window->getSize().y) /
           GameConfig::Level2::MapImageHeight;
}

float getMinWalkableY(const sf::RenderWindow* window)
{
    return GameConfig::Level2::WalkableMinimumMapY * getWorldScale(window);
}

float getMaxWalkableY(const sf::RenderWindow* window)
{
    return GameConfig::Level2::WalkableMaximumMapY * getWorldScale(window);
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);

    return {
        {0.f, 0.f},
        {
            GameConfig::Level2::MapImageWidth * scale,
            GameConfig::Level2::MapImageHeight * scale
        }
    };
}

unsigned int rollPresentCoinValue()
{
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<unsigned int> dist(
        GameConfig::Coin::EnemyDropMinimumValue,
        GameConfig::Coin::EnemyDropMaximumValue);
    return dist(rng);
}

} // namespace


Level2::Level2(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::Level2::BackgroundPath,
          PresentLevel1EncounterDirector::createEncounters(window),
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
        bounds.maximum - bounds.minimum
    );

    const float scale = getWorldScale(window);
    collisionSystem.configure(
        collisionBounds,
        GameConfig::Level2::BodyHalfWidth,
        GameConfig::Level2::BodyHeight,
        getMinWalkableY(window),
        getMaxWalkableY(window));
    weaponSystemConfig = {
        GameConfig::Level2::PlayerBulletSpawnOffsetX,
        GameConfig::Level2::PlayerBulletSpawnOffsetY,
        GameConfig::Level2::PlayerBulletSpeed,
        GameConfig::Level2::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        GameConfig::Level2::EquippedWeaponFacingOffset,
        GameConfig::Level2::EquippedWeaponHeightOffset
    };

    const float minY = getMinWalkableY(window);
    const float maxY = getMaxWalkableY(window);
    const sf::Vector2f startPos{
        GameConfig::Level2::PlayerStartMapX * scale,
        std::clamp(
            GameConfig::Level2::PlayerStartMapY * scale,
            minY,
            maxY
        )
    };

    player.setPosition(startPos);

    player.setVisualScale(
        GameConfig::Level2::PlayerVisualScale
    );

    player.configureSpriteAnimations(
        GameConfig::Level2::PlayerWalkSpritePath,
        GameConfig::Level2::PlayerMaskedWalkSpritePath,
        GameConfig::Level2::PlayerAttackSpritePath,
        GameConfig::Level2::PlayerDeathSpritePath
    );
    player.configureFirePotionAnimation(
        GameConfig::Level2::FireAnimationSpritePath,
        GameConfig::Level2::FireAnimationVisualScale);

    player.setCombatStats(
        GameConfig::Level2::PlayerAttackDamage,
        GameConfig::Level2::PlayerAttackRange,
        GameConfig::Level2::PlayerAttackCooldown
    );

    maskPickup.initialize(scale);
    virusTubeHazard.initialize(scale);
    potionSystem.initialize(scale);
    firePotionProjectileSystem.initialize(scale);

    for (const GameConfig::MapPoint& coin : GameConfig::Level2::CoinPositions)
    {
        addWorldCoin({coin.x * scale, coin.y * scale}, rollPresentCoinValue());
    }

    auto createdSerpents = enemyEncounterManager.createEnemies(
        "serpiente_murcielago",
        1);
    if (createdSerpents.is_empty())
    {
        throw std::runtime_error(
            "No se pudo crear la serpiente del nivel");
    }
    std::unique_ptr<Enemy> serpent =
        std::move(createdSerpents[0]);
    serpent->setCombatStats(
        GameConfig::Level2::SerpentDetectionRange * scale,
        GameConfig::Level2::SerpentAttackRange * scale,
        GameConfig::Level2::SerpentAttackDamage,
        GameConfig::Level2::SerpentAttackCooldown,
        GameConfig::Enemy::ExperienceReward);
    serpent->setPosition({
        GameConfig::Level2::SerpentMapX * scale,
        GameConfig::Level2::SerpentMapY * scale
    });
    enemyEncounterManager.addLooseEnemy(std::move(serpent));

    const auto addInjectorAt =
        [this, scale](float mapX, float mapY)
    {
        auto injector = std::make_unique<Weapon>(
            GameConfig::Level2::InjectorImagePath,
            GameConfig::Level2::InjectorFrameWidth,
            GameConfig::Level2::InjectorFrameHeight,
            GameConfig::Level2::InjectorVisualScale);
        injector->setPosition({mapX * scale, mapY * scale});
        addWorldItem(std::move(injector));
    };
    addInjectorAt(
        GameConfig::Level2::InjectorInitialMapX,
        GameConfig::Level2::InjectorInitialMapY);
    addInjectorAt(
        GameConfig::Level2::InjectorMapX,
        GameConfig::Level2::InjectorMapY);

    auto medkit = std::make_unique<Medkit>();
    medkit->setPosition({
        GameConfig::Level2::MedkitMapX * scale,
        GameConfig::Level2::MedkitMapY * scale
    });
    addWorldItem(std::move(medkit));

    setItemPickupRadius(GameConfig::Level2::WorldItemPickupRadius);
    addEnemyDropRule(35, []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(15, []()
    {
        return std::make_unique<Weapon>(
            GameConfig::Level2::InjectorImagePath,
            GameConfig::Level2::InjectorFrameWidth,
            GameConfig::Level2::InjectorFrameHeight,
            GameConfig::Level2::InjectorVisualScale);
    });
}


Player& Level2::getPlayer()
{
    return player;
}

sf::Vector2f Level2::getPlayerPosition() const
{
    return player.getPosition();
}

void Level2::handleLevelEvent(sf::Event& event)
{
    const auto* keyPressed =
        event.getIf<sf::Event::KeyPressed>();

    if (keyPressed == nullptr || playerDefeated)
    {
        return;
    }

    if (keyPressed->code == sf::Keyboard::Key::G)
    {
        if (potionSystem.use(player))
        {
            firePotionProjectileSystem.spawn(player);
        }
        return;
    }

    if (keyPressed->code == sf::Keyboard::Key::E)
    {
        potionSystem.tryPickup(player.getPosition());
    }

}


void Level2::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds>)
{
    virusTubeHazard.updateAnimation(deltaTime);

    // Actualizar jugador y resolver sus colisiones.
    const sf::Vector2f previousPlayerPosition =
        player.getPosition();

    player.update(deltaTime, !playerDefeated);

    maskPickup.update(deltaTime, player, !playerDefeated);

    collisionSystem.resolveMovement(
        player,
        previousPlayerPosition,
        std::nullopt
    );
    virusTubeHazard.applyDamageToPlayer(
        deltaTime,
        player,
        !playerDefeated);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
        return;
    }

    const EnemyEncounterManager::OnEnemyRemoved dropItems =
        [this](Enemy& enemy)
        {
            spawnEnemyDrop(enemy.getPosition());
        };
    const EnemyEncounterManager::AfterUpdate attackPlayer =
        [](Enemy& enemy, Player& activePlayer)
        {
            if (!activePlayer.isDead() && enemy.getHp() > 0)
            {
                activePlayer.attackTarget(enemy);
            }
        };
    enemyEncounterManager.updateLooseEnemies(
        deltaTime,
        player,
        collisionSystem,
        {},
        dropItems,
        attackPlayer);
    potionSystem.update(deltaTime, player.getPosition());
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
        std::nullopt,
        {
            GameConfig::Level2::EnemyEntryArrivalDistance,
            false,
            false,
            true
        },
        {},
        dropItems,
        attackPlayer);

    updateProjectiles(deltaTime);

    if (const std::optional<int> completedEncounter =
            enemyEncounterManager.completeEncounterIfEmpty())
    {
        completeEncounter(*completedEncounter);
    }

    if (!levelCompleted &&
        areAllEncountersCompleted() &&
        !enemyEncounterManager.hasEncounterEnemies() &&
        !enemyEncounterManager.hasLooseEnemies())
    {
        levelCompleted = true;
        triggerVictory();
    }
}


void Level2::drawWorld()
{
    maskPickup.draw(*window);
    virusTubeHazard.drawBehindPlayer(*window);
    potionSystem.drawPotions(*window);

    const auto& looseEnemies =
        enemyEncounterManager.getLooseEnemies();
    for (std::size_t index = 0;
         index < looseEnemies.size();
         ++index)
    {
        looseEnemies[index]->draw(*window);
    }
    player.draw(*window);
    playerWeaponSystem.drawEquippedWeapon(
        player,
        *window,
        weaponSystemConfig);

    const auto& encounterEnemies =
        enemyEncounterManager.getEncounterEnemies();
    for (std::size_t index = 0;
         index < encounterEnemies.size();
         ++index)
    {
        encounterEnemies[index]->draw(*window);
    }

    playerWeaponSystem.drawProjectiles(*window);
    firePotionProjectileSystem.draw(*window);

    virusTubeHazard.drawInFrontOfPlayer(
        *window,
        player.getPosition().y);
}


void Level2::drawHud()
{
    const sf::Vector2u windowSize =
        window->getSize();

    // Barra de vida del jugador.
    CombatHudRenderer::drawPlayerHealthBar(
        *window,
        player.getHp(),
        player.getMaxHp(),
        GameConfig::Level2::HealthBarBackground,
        GameConfig::Level2::PlayerHealthBarColor
    );

    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    Enemy* displayedEnemy = nullptr;
    if (!enemies.is_empty())
    {
        displayedEnemy = enemies[0].get();
    }
    else if (!enemyEncounterManager.getLooseEnemies().is_empty())
    {
        displayedEnemy =
            enemyEncounterManager.getLooseEnemies()[0].get();
    }

    if (displayedEnemy != nullptr)
    {
        CombatHudRenderer::drawHealthBar(
            *window,
            {
                static_cast<float>(windowSize.x) -
                    GameConfig::Level2::EnemyHealthBarRightOffset,
                GameConfig::Level2::HealthBarMargin
            },
            {
                GameConfig::Level2::HealthBarWidth,
                GameConfig::Level2::HealthBarHeight
            },
            displayedEnemy->getHp(),
            displayedEnemy->getMaxHp(),
            GameConfig::Level2::HealthBarBackground,
            GameConfig::Level2::EnemyHealthBarColor);
    }

    PotionHudRenderer::draw(
        *window,
        potionSystem.getGrayPotionCount(),
        potionSystem.getOrangePotionCount());
}

void Level2::updateProjectiles(float deltaTime)
{
    Designar::DynArray<Entity*> targets;
    const auto& enemies = enemyEncounterManager.getEncounterEnemies();
    const auto& looseEnemies =
        enemyEncounterManager.getLooseEnemies();
    targets.reserve(
        enemies.size() +
        looseEnemies.size());

    for (std::size_t index = 0;
         index < enemies.size();
         ++index)
    {
        targets.append(enemies[index].get());
    }

    for (std::size_t index = 0;
         index < looseEnemies.size();
         ++index)
    {
        targets.append(looseEnemies[index].get());
    }

    playerWeaponSystem.updateProjectiles(
        deltaTime,
        targets,
        collisionSystem.getProjectileAreas(),
        collisionSystem.getWorldBounds(),
        {},
        [this]()
        {
            playSoundEffect("damage");
        });
    firePotionProjectileSystem.update(
        deltaTime,
        targets,
        collisionSystem.getWorldBounds());
}


void Level2::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (encounterDirector.spawnEncounter(
            encounterIndex,
            encounter,
            enemyEncounterManager,
            collisionSystem,
            window) ==
        PresentLevel1EncounterDirector::SpawnResult::CompletedImmediately)
    {
        completeEncounter(encounterIndex);
    }
}
