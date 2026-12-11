#include "include/levels/Level_Future/FutureMiniBoss.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/era3/Robot.hpp"
#include "include/enemies/era1/Soldier.hpp"
#include "include/item/Medkit.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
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
           GameConfig::FutureMiniBoss::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::FutureMiniBoss::MapImageWidth * scale,
            GameConfig::FutureMiniBoss::MapImageHeight * scale
        }
    };
}

LevelEncounter createMixedArena(
    const GameConfig::FutureMiniBoss::MixedArenaLayout& layout,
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

    const std::size_t total = layout.soldierCount + layout.robotCount;
    const std::size_t columns = std::max<std::size_t>(
        1,
        static_cast<std::size_t>(std::ceil(std::sqrt(static_cast<float>(total)))));
    const std::size_t rows = (total + columns - 1) / columns;

    const float minX = layout.spawnMinimumMapX;
    const float maxX = layout.spawnMaximumMapX;
    const float minY = GameConfig::FutureMiniBoss::EnemyMinimumSpawnMapY;
    const float maxY = GameConfig::FutureMiniBoss::EnemyMaximumSpawnMapY;

    for (std::size_t i = 0; i < total; ++i)
    {
        const std::size_t col = i % columns;
        const std::size_t row = i / columns;
        const float mapX = columns == 1
            ? (minX + maxX) * 0.5f
            : minX + (maxX - minX) *
                  static_cast<float>(col) / static_cast<float>(columns - 1);
        const float mapY = rows == 1
            ? (minY + maxY) * 0.5f
            : minY + (maxY - minY) *
                  static_cast<float>(row) / static_cast<float>(rows - 1);

        const std::string type =
            i < layout.soldierCount ? "future_soldier" : "robot";
        encounter.enemies.append({type, {mapX * scale, mapY * scale}});
    }

    return encounter;
}

LevelEncounter createBossArena(float scale)
{
    LevelEncounter encounter{
        LevelEncounter::Type::Boss,
        LevelEncounter::Trigger::AtPosition,
        GameConfig::FutureMiniBoss::BossArenaMinimumMapX * scale,
        Designar::DynArray<LevelEnemySpawn>()
    };
    encounter.arenaBounds = LevelArenaBounds{
        GameConfig::FutureMiniBoss::BossArenaMinimumMapX * scale,
        GameConfig::FutureMiniBoss::BossArenaMaximumMapX * scale
    };
    encounter.enemies.append({
        "chavezneitor",
        {
            GameConfig::FutureMiniBoss::BossSpawnMapX * scale,
            GameConfig::FutureMiniBoss::BossSpawnMapY * scale
        }
    });
    return encounter;
}

Designar::DynArray<LevelEncounter> createFutureMiniBossEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(createMixedArena(GameConfig::FutureMiniBoss::FirstArena, scale));
    encounters.append(createMixedArena(GameConfig::FutureMiniBoss::SecondArena, scale));
    encounters.append(createMixedArena(GameConfig::FutureMiniBoss::ThirdArena, scale));
    encounters.append(createBossArena(scale));
    return encounters;
}

const std::uint8_t* getGlyph5x7(char rawChar)
{
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t D0[7] = {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
    static constexpr std::uint8_t D1[7] = {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t D2[7] = {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t D3[7] = {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t D4[7] = {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
    static constexpr std::uint8_t D5[7] = {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E};
    static constexpr std::uint8_t D6[7] = {0x0E, 0x10, 0x1E, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t D7[7] = {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08};
    static constexpr std::uint8_t D8[7] = {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t D9[7] = {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E};
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t C[7] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t G[7] = {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t H[7] = {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t J[7] = {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
    static constexpr std::uint8_t K[7] = {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11};
    static constexpr std::uint8_t L[7] = {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t M[7] = {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t N[7] = {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t O[7] = {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t P[7] = {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t R[7] = {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
    static constexpr std::uint8_t S[7] = {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t T[7] = {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    static constexpr std::uint8_t U[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t V[7] = {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04};
    static constexpr std::uint8_t X[7] = {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11};
    static constexpr std::uint8_t Z[7] = {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t MINUS[7] = {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    static constexpr std::uint8_t DOT[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    static constexpr std::uint8_t COLON[7] = {0x00, 0x04, 0x00, 0x00, 0x00, 0x04, 0x00};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

    switch (c)
    {
        case '0': return D0; case '1': return D1; case '2': return D2;
        case '3': return D3; case '4': return D4; case '5': return D5;
        case '6': return D6; case '7': return D7; case '8': return D8;
        case '9': return D9; case 'A': return A; case 'B': return B;
        case 'C': return C; case 'D': return D; case 'E': return E;
        case 'F': return F; case 'G': return G; case 'H': return H;
        case 'I': return I; case 'J': return J; case 'K': return K;
        case 'L': return L; case 'M': return M; case 'N': return N;
        case 'O': return O; case 'P': return P; case 'R': return R;
        case 'S': return S; case 'T': return T; case 'U': return U;
        case 'V': return V; case 'X': return X; case 'Z': return Z;
        case '-': return MINUS; case '/': return SLASH;
        case '.': return DOT; case ':': return COLON;
        default: return SPACE;
    }
}
}

FutureMiniBoss::FutureMiniBoss(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::FutureMiniBoss::BackgroundPath,
          createFutureMiniBossEncounters(window),
          getWorldBounds(window))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(bounds.minimum, bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    for (const GameConfig::MapPoint& coin : GameConfig::FutureMiniBoss::CoinPositions)
    {
        addWorldCoin({coin.x * scale, coin.y * scale});
    }

    player.setPosition({
        GameConfig::FutureMiniBoss::PlayerStartMapX * scale,
        GameConfig::FutureMiniBoss::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::FutureMiniBoss::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::FutureMiniBoss::PlayerAttackDamage,
        GameConfig::FutureMiniBoss::PlayerAttackRange,
        GameConfig::FutureMiniBoss::PlayerAttackCooldown);
    previousPlayerHp = player.getHp();

    auto starterWeapon = std::make_unique<Weapon>();
    starterWeapon->setPosition({
        player.getPosition().x + GameConfig::FutureMiniBoss::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::FutureMiniBoss::WeaponSpawnOffsetY
    });
    worldWeapons.append(std::move(starterWeapon));
    setItemPickupRadius(GameConfig::FutureMiniBoss::WeaponPickupRadius);
    configureNormalDrops();
}

void FutureMiniBoss::configureNormalDrops()
{
    clearEnemyDropRules();
    addEnemyDropRule(
        GameConfig::FutureMiniBoss::NormalMedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FutureMiniBoss::NormalWeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

void FutureMiniBoss::configureBossWaveDrops()
{
    clearEnemyDropRules();
    addEnemyDropRule(
        GameConfig::FutureMiniBoss::BossWaveMedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FutureMiniBoss::BossWaveWeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

Player& FutureMiniBoss::getPlayer()
{
    return player;
}

sf::Vector2f FutureMiniBoss::getPlayerPosition() const
{
    return player.getPosition();
}

void FutureMiniBoss::handleLevelEvent(sf::Event& event)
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
                GameConfig::FutureMiniBoss::WeaponPickupRadius))
        {
            break;
        }
    }
}

void FutureMiniBoss::updateWorldWeapons(float deltaTime)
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

void FutureMiniBoss::updateLevel(
    float deltaTime,
    bool,
    std::optional<LevelArenaBounds> activeArenaBounds)
{
    const bool controlsLocked = playerDefeated || bossDefeatCinematic;
    player.update(deltaTime, !controlsLocked);
    clampToWalkableArea(player, activeArenaBounds);

    if (player.isDead() && !playerDefeated)
    {
        playerDefeated = true;
        triggerDefeat();
    }

    updateWorldWeapons(deltaTime);
    if (!bossDefeatCinematic)
    {
        updatePlayerWeapon(deltaTime);
    }

    // Secuencia de entrada cinematográfica del mini-jefe
    if (bossIntroTimer > 0.f)
    {
        bossIntroTimer = std::max(0.f, bossIntroTimer - deltaTime);
        if (bossIntroTimer <= 0.f && bossEnemy != nullptr)
        {
            bossEnemy->setInvulnerable(false);
        }
    }

    // Secuencia de derrota cinematográfica del mini-jefe
    if (bossDefeatCinematic)
    {
        bossDefeatTimer = std::max(0.f, bossDefeatTimer - deltaTime);
        bossDefeatExplosionTick -= deltaTime;

        if (bossDefeatExplosionTick <= 0.f)
        {
            bossDefeatExplosionTick = GameConfig::FutureMiniBoss::BossDefeatExplosionInterval;
            const float seed = bossDefeatTimer * 17.3f;
            const sf::Vector2f offset{
                std::cos(seed) * 48.f,
                -52.f + std::sin(seed * 1.9f) * 34.f
            };
            explosions.append(ExplosionEffect{bossLastPosition + offset, 0.f, 0.42f, 92.f});
            if (bossDefeatTimer <= 0.40f)
            {
                screenFlashColor = sf::Color(255, 250, 230);
                screenFlashTimer = 0.35f;
            }
        }

        updateExplosions(deltaTime);
        screenFlashTimer = std::max(0.f, screenFlashTimer - deltaTime);
        damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);

        if (bossDefeatTimer <= 0.f && !hasEraGemFragment())
        {
            bossDefeatCinematic = false;
            bossEnemy = nullptr;
            enemies.clear();
            enteringEnemies.clear();
            if (activeEncounterIndex >= 0)
            {
                completeEncounter(activeEncounterIndex);
                activeEncounterIndex = -1;
            }
            spawnEraGemFragment(
                LevelEra::Future,
                bossLastPosition,
                GameConfig::Gem::PickupRadius * getWorldScale(window),
                [this]()
                {
                    levelCompleted = true;
                });
        }
        return;
    }

    for (std::size_t index = 0; index < enemies.size();)
    {
        Enemy& enemy = *enemies[index];
        const bool isBoss = (&enemy == bossEnemy);
        bool entering = false;

        for (std::size_t eIdx = 0; eIdx < enteringEnemies.size(); ++eIdx)
        {
            EnemyEntrance& entrance = enteringEnemies[eIdx];
            if (entrance.enemy != &enemy)
            {
                continue;
            }

            if (enemy.getHp() <= 0)
            {
                enteringEnemies.remove_pos_closing_breach(eIdx);
                break;
            }

            const sf::Vector2f diff = entrance.target - enemy.getPosition();
            const float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
            if (dist <= GameConfig::FutureMiniBoss::EnemyEntryArrivalDistance)
            {
                enemy.setPosition(entrance.target);
                enemy.move({0.f, 0.f}, deltaTime);
                enteringEnemies.remove_pos_closing_breach(eIdx);
            }
            else
            {
                enemy.move(diff / dist, deltaTime);
                clampToWalkableArea(enemy, activeArenaBounds);
                enemy.update(deltaTime);
            }

            entering = true;
            break;
        }

        if (!entering)
        {
            if (isBoss && bossIntroTimer > 0.f)
            {
                enemy.setFacingRight(player.getPosition().x >= enemy.getPosition().x);
                enemy.update(deltaTime);
            }
            else
            {
                enemy.updateAI(deltaTime, player);
                clampToWalkableArea(enemy, activeArenaBounds);
            }
        }

        if (!playerDefeated && (!isBoss || bossIntroTimer <= 0.f))
        {
            player.attackTarget(enemy);
        }

        if (isBoss)
        {
            bossLastPosition = enemy.getPosition();

            if (bossEnemy->consumePhaseTwoFlash())
            {
                screenFlashColor = sf::Color(255, 70, 45);
                screenFlashTimer = GameConfig::Chavezneitor::Phase2FlashDuration;
            }
            if (bossEnemy->consumeOrbitalStrikeRequest())
            {
                spawnOrbitalStrikes(activeArenaBounds);
            }
            if (bossEnemy->consumeSummonRequest())
            {
                spawnBossReinforcements(activeArenaBounds);
            }

            if (enemy.getHp() <= 0)
            {
                bossDefeatCinematic = true;
                bossDefeatTimer = GameConfig::FutureMiniBoss::BossDefeatDuration;
                bossDefeatExplosionTick = 0.f;
                bossEnemy->clearBullets();
                orbitalStrikes.clear();
                playerBullets.clear();
                enteringEnemies.clear();

                // Elimina refuerzos restantes para limpiar la escena final
                for (std::size_t k = 0; k < enemies.size();)
                {
                    if (enemies[k].get() != bossEnemy)
                    {
                        enemies.remove_pos_closing_breach(k);
                    }
                    else
                    {
                        ++k;
                    }
                }
                return;
            }

            ++index;
            continue;
        }

        if (enemy.isDead())
        {
            const int reward = dynamic_cast<Robot*>(&enemy) != nullptr
                ? GameConfig::Robot::ExperienceReward
                : GameConfig::FutureSoldier::ExperienceReward;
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
    updateOrbitalStrikes(deltaTime);
    updateExplosions(deltaTime);

    if (player.getHp() < previousPlayerHp)
    {
        damageFlashColor = sf::Color(220, 30, 30);
        damageFlashTimer = 0.22f;
    }
    previousPlayerHp = player.getHp();
    damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);
    screenFlashTimer = std::max(0.f, screenFlashTimer - deltaTime);

    if (activeEncounterIndex >= 0 && enemies.is_empty())
    {
        enteringEnemies.clear();
        completeEncounter(activeEncounterIndex);
        activeEncounterIndex = -1;
        if (areAllEncountersCompleted() && !levelCompleted && !hasEraGemFragment())
        {
            levelCompleted = true;
            triggerVictory();
        }
    }
}

void FutureMiniBoss::spawnBossReinforcements(
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    if (bossEnemy == nullptr)
    {
        return;
    }

    std::size_t activeMinions = 0;
    for (std::size_t i = 0; i < enemies.size(); ++i)
    {
        if (enemies[i].get() != bossEnemy)
        {
            ++activeMinions;
        }
    }

    if (activeMinions >= GameConfig::FutureMiniBoss::MaxActiveMinions)
    {
        return;
    }

    const std::size_t slotsAvailable =
        GameConfig::FutureMiniBoss::MaxActiveMinions - activeMinions;
    const std::size_t desiredSoldiers = 2;
    const std::size_t desiredRobots = bossEnemy->isPhaseTwo() ? 2 : 1;

    const std::size_t soldiersToSpawn = std::min(desiredSoldiers, slotsAvailable);
    const std::size_t robotsToSpawn =
        std::min(desiredRobots, slotsAvailable - soldiersToSpawn);

    const float scale = getWorldScale(window);
    const float minX = activeArenaBounds.has_value()
        ? activeArenaBounds->minimumX + 48.f
        : worldBounds.position.x + 80.f;
    const float maxX = activeArenaBounds.has_value()
        ? activeArenaBounds->maximumX - 48.f
        : worldBounds.position.x + worldBounds.size.x - 80.f;
    const float minY = GameConfig::FutureMiniBoss::EnemyMinimumSpawnMapY * scale;
    const float maxY = GameConfig::FutureMiniBoss::EnemyMaximumSpawnMapY * scale;

    const auto placeReinforcement = [&](std::unique_ptr<Enemy> enemy, std::size_t idx, bool fromLeft)
    {
        const float entryX = fromLeft ? minX : maxX;
        const float targetX = fromLeft
            ? minX + 110.f + static_cast<float>(idx) * 35.f
            : maxX - 110.f - static_cast<float>(idx) * 35.f;
        const float targetY = minY + (maxY - minY) *
            ((idx % 2 == 0) ? 0.28f : 0.76f);

        enemy->setPosition({entryX, targetY});
        enemy->setVisualScale(GameConfig::FutureMiniBoss::EnemyVisualScale);

        if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
        {
            soldier->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
            soldier->setSquadSlot(idx, std::max<std::size_t>(1, soldiersToSpawn));
        }
        else if (Robot* robot = dynamic_cast<Robot*>(enemy.get()))
        {
            robot->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
        }

        enteringEnemies.append({enemy.get(), {targetX, targetY}});
        enemies.append(std::move(enemy));
    };

    if (soldiersToSpawn > 0)
    {
        auto createdSoldiers =
            enemyFactory.createEnemies("future_soldier", soldiersToSpawn);
        for (std::size_t i = 0; i < createdSoldiers.size(); ++i)
        {
            placeReinforcement(std::move(createdSoldiers[i]), i, (i % 2) == 0);
        }
    }

    if (robotsToSpawn > 0)
    {
        auto createdRobots =
            enemyFactory.createEnemies("robot", robotsToSpawn);
        for (std::size_t i = 0; i < createdRobots.size(); ++i)
        {
            placeReinforcement(std::move(createdRobots[i]), i, (i % 2) == 1);
        }
    }
}

void FutureMiniBoss::spawnOrbitalStrikes(
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    if (bossEnemy == nullptr)
    {
        return;
    }

    const float scale = getWorldScale(window);
    const bool phaseTwo = bossEnemy->isPhaseTwo();
    const int count = phaseTwo
        ? GameConfig::FutureMiniBoss::Phase2OrbitalCount
        : GameConfig::FutureMiniBoss::Phase1OrbitalCount;
    const float radius = (phaseTwo
        ? GameConfig::FutureMiniBoss::Phase2OrbitalRadiusMap
        : GameConfig::FutureMiniBoss::Phase1OrbitalRadiusMap) * scale;
    const float warning = phaseTwo
        ? GameConfig::FutureMiniBoss::Phase2OrbitalWarning
        : GameConfig::FutureMiniBoss::Phase1OrbitalWarning;
    const int damage = phaseTwo
        ? GameConfig::FutureMiniBoss::Phase2OrbitalDamage
        : GameConfig::FutureMiniBoss::Phase1OrbitalDamage;

    const float minX = activeArenaBounds.has_value()
        ? activeArenaBounds->minimumX + radius
        : worldBounds.position.x + radius;
    const float maxX = activeArenaBounds.has_value()
        ? activeArenaBounds->maximumX - radius
        : worldBounds.position.x + worldBounds.size.x - radius;
    const float minY = GameConfig::FutureMiniBoss::WalkableMinimumMapY * scale;
    const float maxY = GameConfig::FutureMiniBoss::WalkableMaximumMapY * scale;

    for (int i = 0; i < count; ++i)
    {
        sf::Vector2f targetPos = player.getPosition();
        if (i > 0)
        {
            const float fractionX = static_cast<float>(i) / static_cast<float>(count);
            targetPos.x = minX + (maxX - minX) * fractionX;
            targetPos.y = minY + (maxY - minY) * ((i % 2 == 0) ? 0.30f : 0.74f);
        }
        targetPos.x = std::clamp(targetPos.x, minX, maxX);
        targetPos.y = std::clamp(targetPos.y, minY, maxY);

        orbitalStrikes.append(OrbitalStrike{
            targetPos,
            0.f,
            warning,
            GameConfig::FutureMiniBoss::OrbitalBlastDuration,
            radius,
            damage,
            false
        });
    }
}

void FutureMiniBoss::updateOrbitalStrikes(float deltaTime)
{
    for (std::size_t i = 0; i < orbitalStrikes.size();)
    {
        OrbitalStrike& strike = orbitalStrikes[i];
        strike.timer += deltaTime;

        if (!strike.detonated && strike.timer >= strike.warningDuration)
        {
            strike.detonated = true;
            if (!playerDefeated)
            {
                const sf::Vector2f diff = player.getPosition() - strike.position;
                const float normX = diff.x / strike.radius;
                const float normY = diff.y / (strike.radius * 0.45f);
                if (normX * normX + normY * normY <= 1.f)
                {
                    player.takeHazardDamage(strike.damage);
                }
            }
        }

        if (strike.timer >= strike.warningDuration + strike.blastDuration)
        {
            orbitalStrikes.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }
}

void FutureMiniBoss::updateExplosions(float deltaTime)
{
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

void FutureMiniBoss::updatePlayerWeapon(float deltaTime)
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
                direction * GameConfig::FutureMiniBoss::PlayerBulletSpawnOffsetX,
            playerPosition.y + GameConfig::FutureMiniBoss::PlayerBulletSpawnOffsetY),
        direction,
        GameConfig::FutureMiniBoss::PlayerBulletSpeed,
        static_cast<int>(weapon->getDamage()),
        GameConfig::FutureMiniBoss::PlayerBulletColor,
        GameConfig::Bullet::Radius,
        weapon->getRangeMultiplier()));

    Inventory& inventory = player.getInventory();
    const bool weaponDepleted = weapon->getAmmo() == 0;
    if (weaponDepleted)
    {
        inventory.removeItem(weapon);
        inventory.refreshPriorities();
        player.selectInventorySlot(0);
    }
}

void FutureMiniBoss::updatePlayerBullets(float deltaTime)
{
    Designar::DynArray<Entity*> targets;
    targets.reserve(enemies.size());
    for (std::size_t index = 0; index < enemies.size(); ++index)
    {
        targets.append(enemies[index].get());
    }

    for (std::size_t index = 0; index < playerBullets.size();)
    {
        if (!playerBullets[index].update(
                deltaTime,
                targets,
                getNoCollisionAreas(),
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

void FutureMiniBoss::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (activeEncounterIndex >= 0 || !enemies.is_empty())
    {
        throw std::logic_error("No se puede iniciar otra oleada mientras haya enemigos activos");
    }

    activeEncounterIndex = encounterIndex;
    const float scale = getWorldScale(window);

    // Contar soldados en esta arena para asignarles slots de escuadrón
    std::size_t totalSoldiers = 0;
    for (std::size_t i = 0; i < encounter.enemies.size(); ++i)
    {
        if (encounter.enemies[i].enemyType == "future_soldier")
        {
            ++totalSoldiers;
        }
    }
    std::size_t assignedSoldierSlot = 0;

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

        auto createdEnemies =
            enemyFactory.createEnemies(enemyType, groupEnd - spawnIndex);
        for (std::size_t index = 0; index < createdEnemies.size(); ++index)
        {
            std::unique_ptr<Enemy>& enemy = createdEnemies[index];
            const sf::Vector2f targetPosition =
                encounter.enemies[spawnIndex + index].position;

            // En oleadas grandes, escalona la entrada horizontal para evitar amontonamiento
            const float stagger = static_cast<float>(index / 4) * 90.f * scale;
            float entryX = targetPosition.x +
                GameConfig::FutureMiniBoss::EnemyEntryOffsetMapX * scale + stagger;
            if (encounter.arenaBounds.has_value())
            {
                entryX = std::min(
                    entryX,
                    encounter.arenaBounds->maximumX -
                        GameConfig::FutureMiniBoss::BodyHalfWidth);
            }
            enemy->setPosition({entryX, targetPosition.y});

            if (Chavezneitor* boss = dynamic_cast<Chavezneitor*>(enemy.get()))
            {
                boss->setVisualScale(GameConfig::FutureMiniBoss::BossVisualScale);
                boss->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
                boss->setInvulnerable(true);
                bossEnemy = boss;
                bossFightStarted = true;
                bossIntroTimer = GameConfig::FutureMiniBoss::BossIntroDuration;
                bossLastPosition = targetPosition;
                configureBossWaveDrops();
            }
            else
            {
                enemy->setVisualScale(GameConfig::FutureMiniBoss::EnemyVisualScale);
                if (Soldier* soldier = dynamic_cast<Soldier*>(enemy.get()))
                {
                    soldier->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
                    soldier->setSquadSlot(
                        assignedSoldierSlot++,
                        std::max<std::size_t>(1, totalSoldiers));
                }
                else if (Robot* robot = dynamic_cast<Robot*>(enemy.get()))
                {
                    robot->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
                }
            }

            enteringEnemies.append({enemy.get(), targetPosition});
            enemies.append(std::move(enemy));
        }

        spawnIndex = groupEnd;
    }
}

void FutureMiniBoss::clampToWalkableArea(
    Entity& entity,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    constexpr float bodyHalfWidth = GameConfig::FutureMiniBoss::BodyHalfWidth;
    const float scale = getWorldScale(window);
    const sf::Vector2f target = entity.getPosition();

    float minimumX = worldBounds.position.x + bodyHalfWidth;
    float maximumX = worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;
    if (activeArenaBounds.has_value())
    {
        minimumX = std::max(minimumX, activeArenaBounds->minimumX);
        maximumX = std::min(maximumX, activeArenaBounds->maximumX);
    }

    const float minimumY = GameConfig::FutureMiniBoss::WalkableMinimumMapY * scale;
    const float maximumY = GameConfig::FutureMiniBoss::WalkableMaximumMapY * scale;

    entity.setPosition({
        std::clamp(target.x, minimumX, maximumX),
        std::clamp(target.y, minimumY, maximumY)
    });
}

void FutureMiniBoss::drawWorld()
{
    drawOrbitalStrikes();

    for (std::size_t i = 0; i < worldWeapons.size(); ++i)
    {
        worldWeapons[i]->draw(*window);
    }

    Designar::DynArray<Entity*> renderOrder;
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
            if (Weapon* weapon = player.getEquippedWeapon())
            {
                const sf::Vector2f playerPosition = player.getPosition();
                const float facingOffset = player.isFacingRight()
                    ? GameConfig::FutureMiniBoss::EquippedWeaponFacingOffset
                    : -GameConfig::FutureMiniBoss::EquippedWeaponFacingOffset;
                weapon->setPosition({
                    playerPosition.x + facingOffset,
                    playerPosition.y +
                        GameConfig::FutureMiniBoss::EquippedWeaponHeightOffset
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

    drawExplosions();
}

void FutureMiniBoss::drawOrbitalStrikes()
{
    for (std::size_t i = 0; i < orbitalStrikes.size(); ++i)
    {
        const OrbitalStrike& strike = orbitalStrikes[i];

        if (!strike.detonated)
        {
            const float progress =
                std::clamp(strike.timer / strike.warningDuration, 0.f, 1.f);
            const float blink = 0.5f + 0.5f * std::sin(strike.timer * 26.f);

            sf::CircleShape outer(strike.radius);
            outer.setOrigin({strike.radius, strike.radius});
            outer.setScale({1.f, 0.45f});
            outer.setPosition(strike.position);
            outer.setFillColor(sf::Color(
                235,
                40,
                40,
                static_cast<std::uint8_t>(45.f + blink * 55.f)));
            outer.setOutlineThickness(3.f);
            outer.setOutlineColor(sf::Color(255, 110, 80, 220));
            window->draw(outer);

            const float innerR = strike.radius * progress;
            sf::CircleShape inner(innerR);
            inner.setOrigin({innerR, innerR});
            inner.setScale({1.f, 0.45f});
            inner.setPosition(strike.position);
            inner.setFillColor(sf::Color(255, 80, 50, 120));
            window->draw(inner);
        }
        else
        {
            const float blastProgress = std::clamp(
                (strike.timer - strike.warningDuration) / strike.blastDuration,
                0.f,
                1.f);
            const auto alpha =
                static_cast<std::uint8_t>((1.f - blastProgress) * 230.f);

            const float beamW = strike.radius * (1.1f - 0.5f * blastProgress);
            sf::RectangleShape beam({beamW, 1200.f});
            beam.setOrigin({beamW * 0.5f, 1200.f});
            beam.setPosition(strike.position);
            beam.setFillColor(sf::Color(255, 95, 55, alpha));
            window->draw(beam);

            sf::RectangleShape core({beamW * 0.4f, 1200.f});
            core.setOrigin({beamW * 0.2f, 1200.f});
            core.setPosition(strike.position);
            core.setFillColor(sf::Color(255, 245, 200, alpha));
            window->draw(core);

            const float waveR = strike.radius * (0.6f + 0.65f * blastProgress);
            sf::CircleShape wave(waveR);
            wave.setOrigin({waveR, waveR});
            wave.setScale({1.f, 0.45f});
            wave.setPosition(strike.position);
            wave.setFillColor(sf::Color(255, 165, 65, alpha));
            window->draw(wave);
        }
    }
}

void FutureMiniBoss::drawExplosions()
{
    for (std::size_t i = 0; i < explosions.size(); ++i)
    {
        const ExplosionEffect& exp = explosions[i];
        const float progress = std::clamp(exp.timer / exp.duration, 0.f, 1.f);
        const float radius = exp.maxRadius * (0.25f + 0.75f * progress);
        const auto alpha = static_cast<std::uint8_t>((1.f - progress) * 215.f);

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(exp.position);
        outer.setFillColor(sf::Color(255, 115, 35, alpha));
        window->draw(outer);

        sf::CircleShape core(radius * 0.55f);
        core.setOrigin({radius * 0.55f, radius * 0.55f});
        core.setPosition(exp.position);
        core.setFillColor(sf::Color(255, 245, 175, alpha));
        window->draw(core);
    }
}

void FutureMiniBoss::drawHud()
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

    if (bossFightStarted && bossEnemy != nullptr)
    {
        drawBossHud(windowSize);
    }
    else if (!enemies.is_empty())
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

    if (damageFlashTimer > 0.f)
    {
        const auto alpha =
            static_cast<std::uint8_t>((damageFlashTimer / 0.22f) * 110.f);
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

    if (screenFlashTimer > 0.f)
    {
        const auto alpha =
            static_cast<std::uint8_t>(std::clamp(screenFlashTimer / 0.45f, 0.f, 1.f) * 125.f);
        sf::RectangleShape flash({
            static_cast<float>(windowSize.x),
            static_cast<float>(windowSize.y)
        });
        flash.setFillColor(sf::Color(
            screenFlashColor.r,
            screenFlashColor.g,
            screenFlashColor.b,
            alpha));
        window->draw(flash);
    }
}

void FutureMiniBoss::drawBossHud(const sf::Vector2u& windowSize)
{
    const float w = static_cast<float>(windowSize.x);
    const float barW = std::clamp(w * 0.46f, 380.f, 640.f);
    const float barH = 22.f;
    const float barX = (w - barW) * 0.5f;
    const float barY = 44.f;

    float hpFraction = bossEnemy->getMaxHp() > 0
        ? std::clamp(
              static_cast<float>(bossEnemy->getHp()) /
                  static_cast<float>(bossEnemy->getMaxHp()),
              0.f,
              1.f)
        : 0.f;

    // Llenado progresivo de la barra durante la entrada cinematográfica
    if (bossIntroTimer > 0.f)
    {
        const float introProgress = 1.f -
            (bossIntroTimer / GameConfig::FutureMiniBoss::BossIntroDuration);
        hpFraction *= std::clamp(introProgress * 1.4f, 0.f, 1.f);
    }

    const sf::Color barColor = bossEnemy->isPhaseTwo()
        ? sf::Color(235, 45, 55)
        : sf::Color(245, 165, 45);

    sf::RectangleShape bg({barW, barH});
    bg.setPosition({barX, barY});
    bg.setFillColor(sf::Color(20, 22, 30, 230));
    bg.setOutlineThickness(2.5f);
    bg.setOutlineColor(bossEnemy->isExposed()
        ? sf::Color(255, 220, 75)
        : barColor);
    window->draw(bg);

    sf::RectangleShape fill({barW * hpFraction, barH});
    fill.setPosition({barX, barY});
    fill.setFillColor(barColor);
    window->draw(fill);

    const std::string title = bossEnemy->isPhaseTwo()
        ? "CHAVEZNEITOR // SOBRECARGA"
        : "CHAVEZNEITOR";
    drawPixelText(title, {w * 0.5f, barY - 16.f}, 2.2f, barColor);

    if (bossIntroTimer > 0.f)
    {
        sf::RectangleShape banner({520.f, 44.f});
        banner.setOrigin({260.f, 22.f});
        banner.setPosition({w * 0.5f, static_cast<float>(windowSize.y) * 0.20f});
        banner.setFillColor(sf::Color(20, 12, 18, 225));
        banner.setOutlineThickness(2.5f);
        banner.setOutlineColor(sf::Color(255, 85, 65));
        window->draw(banner);

        drawPixelText(
            "ALERTA // MINI-JEFE DETECTADO",
            {w * 0.5f, static_cast<float>(windowSize.y) * 0.20f},
            2.4f,
            sf::Color(255, 215, 95));
    }
    else if (bossEnemy->isExposed())
    {
        drawPixelText(
            "EXPUESTO X1.6",
            {w * 0.5f, barY + barH + 18.f},
            2.0f,
            sf::Color(255, 225, 85));
    }
}

void FutureMiniBoss::drawAmmoCounter(int ammo)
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

void FutureMiniBoss::drawPixelText(
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color)
{
    if (text.empty())
    {
        return;
    }

    const float charAdvance = 6.f * pixelSize;
    const float totalWidth =
        static_cast<float>(text.size()) * charAdvance - pixelSize;
    const float totalHeight = 7.f * pixelSize;
    const sf::Vector2f topLeft{
        center.x - totalWidth * 0.5f,
        center.y - totalHeight * 0.5f
    };

    sf::RectangleShape pixel({pixelSize, pixelSize});
    pixel.setFillColor(color);

    for (std::size_t i = 0; i < text.size(); ++i)
    {
        const std::uint8_t* glyph = getGlyph5x7(text[i]);
        const float charX = topLeft.x + static_cast<float>(i) * charAdvance;

        for (int row = 0; row < 7; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                if ((glyph[row] & (1 << (4 - col))) != 0)
                {
                    pixel.setPosition({
                        charX + static_cast<float>(col) * pixelSize,
                        topLeft.y + static_cast<float>(row) * pixelSize
                    });
                    window->draw(pixel);
                }
            }
        }
    }
}