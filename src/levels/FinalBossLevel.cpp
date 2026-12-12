#include "include/levels/FinalBossLevel.hpp"
#include "include/enemies/era1/Caveman.hpp"
#include "include/Game.hpp"
#include "include/GameConfig.hpp"
#include "include/enemies/era3/Robot.hpp"
#include "include/enemies/era1/Soldier.hpp"
#include "include/item/Medkit.hpp"
#include "include/enemies/era2/Scientist.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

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
           GameConfig::FinalBoss::MapImageHeight;
}

LevelWorldBounds getWorldBounds(const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    return {
        {0.f, 0.f},
        {
            GameConfig::FinalBoss::MapImageWidth * scale,
            GameConfig::FinalBoss::MapImageHeight * scale
        }
    };
}

Designar::DynArray<LevelEncounter> createFinalBossEncounters(
    const sf::RenderWindow* window)
{
    const float scale = getWorldScale(window);
    LevelEncounter bossEncounter{
        LevelEncounter::Type::Boss,
        LevelEncounter::Trigger::AtPosition,
        0.f,
        Designar::DynArray<LevelEnemySpawn>()
    };
    bossEncounter.arenaBounds = LevelArenaBounds{
        GameConfig::FinalBoss::ArenaMinimumMapX * scale,
        GameConfig::FinalBoss::ArenaMaximumMapX * scale
    };
    bossEncounter.enemies.append({
        "final_boss",
        {
            GameConfig::FinalBoss::BossSpawnMapX * scale,
            GameConfig::FinalBoss::BossSpawnMapY * scale
        }
    });

    Designar::DynArray<LevelEncounter> encounters;
    encounters.append(std::move(bossEncounter));
    return encounters;
}

const std::uint8_t* getGlyph5x7(char rawChar)
{
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(rawChar)));
    static constexpr std::uint8_t D0[7] = {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
    static constexpr std::uint8_t D1[7] = {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t D2[7] = {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F};
    static constexpr std::uint8_t D3[7] = {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    static constexpr std::uint8_t D5[7] = {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E};
    static constexpr std::uint8_t A[7] = {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    static constexpr std::uint8_t B[7] = {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t C[7] = {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    static constexpr std::uint8_t D[7] = {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    static constexpr std::uint8_t E[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    static constexpr std::uint8_t F[7] = {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    static constexpr std::uint8_t G[7] = {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0E};
    static constexpr std::uint8_t I[7] = {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    static constexpr std::uint8_t J[7] = {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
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
    static constexpr std::uint8_t SLASH[7] = {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    static constexpr std::uint8_t COLON[7] = {0x00, 0x04, 0x00, 0x00, 0x00, 0x04, 0x00};
    static constexpr std::uint8_t DOT[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    static constexpr std::uint8_t MINUS[7] = {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    static constexpr std::uint8_t SPACE[7] = {0, 0, 0, 0, 0, 0, 0};

    switch (c)
    {
        case '0': return D0; case '1': return D1; case '2': return D2;
        case '3': return D3; case '5': return D5;
        case 'A': return A; case 'B': return B; case 'C': return C;
        case 'D': return D; case 'E': return E; case 'F': return F;
        case 'G': return G; case 'I': return I; case 'J': return J;
        case 'L': return L; case 'M': return M; case 'N': return N;
        case 'O': return O; case 'P': return P; case 'R': return R;
        case 'S': return S; case 'T': return T; case 'U': return U;
        case 'V': return V; case 'X': return X;
        case '/': return SLASH; case ':': return COLON;
        case '.': return DOT; case '-': return MINUS;
        default: return SPACE;
    }
}
}

FinalBossLevel::FinalBossLevel(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          GameConfig::FinalBoss::BackgroundPath,
          createFinalBossEncounters(window),
          getWorldBounds(window))
{
    const LevelWorldBounds bounds = getWorldBounds(window);
    worldBounds = sf::FloatRect(bounds.minimum, bounds.maximum - bounds.minimum);

    const float scale = getWorldScale(window);
    player.setPosition({
        GameConfig::FinalBoss::PlayerStartMapX * scale,
        GameConfig::FinalBoss::PlayerStartMapY * scale
    });
    player.setVisualScale(GameConfig::FinalBoss::PlayerVisualScale);
    player.setCombatStats(
        GameConfig::FinalBoss::PlayerAttackDamage,
        GameConfig::FinalBoss::PlayerAttackRange,
        GameConfig::FinalBoss::PlayerAttackCooldown);
    previousPlayerHp = player.getHp();

    auto starterWeapon = std::make_unique<Weapon>();
    starterWeapon->setPosition({
        player.getPosition().x + GameConfig::FinalBoss::WeaponSpawnOffsetX,
        player.getPosition().y + GameConfig::FinalBoss::WeaponSpawnOffsetY
    });
    worldWeapons.append(std::move(starterWeapon));
    setItemPickupRadius(GameConfig::FinalBoss::WeaponPickupRadius);

    addEnemyDropRule(
        GameConfig::FinalBoss::MinionMedkitDropChancePercent,
        []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(
        GameConfig::FinalBoss::MinionWeaponDropChancePercent,
        []() { return std::make_unique<Weapon>(); });
}

Player& FinalBossLevel::getPlayer()
{
    return player;
}

sf::Vector2f FinalBossLevel::getPlayerPosition() const
{
    return player.getPosition();
}

void FinalBossLevel::handleLevelEvent(sf::Event& event)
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
        !player.getInventory().hasSpace())
    {
        return;
    }

    for (std::size_t i = 0; i < worldWeapons.size(); ++i)
    {
        if (worldWeapons[i]->tryPickup(
                player.getPosition(),
                GameConfig::FinalBoss::WeaponPickupRadius))
        {
            break;
        }
    }
}

void FinalBossLevel::updateWorldWeapons(float deltaTime)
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

void FinalBossLevel::updateLevel(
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
        if (game != nullptr)
        {
            game->startFinalBossEnding(false);
        }
    }

    updateWorldWeapons(deltaTime);
    if (!bossDefeatCinematic)
    {
        updatePlayerWeapon(deltaTime);
    }

    if (bossIntroTimer > 0.f)
    {
        bossIntroTimer = std::max(0.f, bossIntroTimer - deltaTime);
        if (bossIntroTimer <= 0.f && bossEnemy != nullptr)
        {
            bossEnemy->setInvulnerable(false);
        }
    }

    // Secuencia de derrota final
    if (bossDefeatCinematic)
    {
        bossDefeatTimer = std::max(0.f, bossDefeatTimer - deltaTime);
        bossDefeatExplosionTick -= deltaTime;

        if (bossEnemy != nullptr)
        {
            bossEnemy->updateAI(deltaTime, player);
        }

        if (bossDefeatExplosionTick <= 0.f)
        {
            bossDefeatExplosionTick = GameConfig::FinalBoss::DefeatExplosionInterval;
            const float seed = bossDefeatTimer * 19.7f;
            const sf::Vector2f offset{
                std::cos(seed) * 58.f,
                -60.f + std::sin(seed * 1.7f) * 42.f
            };
            explosions.append(ExplosionEffect{bossLastPosition + offset, 0.f, 0.45f, 110.f});
            if (bossDefeatTimer <= 0.45f)
            {
                screenFlashColor = sf::Color(255, 250, 235);
                screenFlashTimer = 0.45f;
            }
        }

        updateExplosions(deltaTime);
        updateShieldPulses(deltaTime);
        updatePortals(deltaTime);
        screenFlashTimer = std::max(0.f, screenFlashTimer - deltaTime);
        damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);

        if (bossDefeatTimer <= 0.f && !levelCompleted)
        {
            bossEnemy = nullptr;
            enemies.clear();
            if (activeEncounterIndex >= 0)
            {
                completeEncounter(activeEncounterIndex);
                activeEncounterIndex = -1;
            }
            levelCompleted = true;
            if (game != nullptr)
            {
                game->completeFinalBoss();
                game->startFinalBossEnding(true);
            }
        }
        return;
    }

    for (std::size_t index = 0; index < enemies.size();)
    {
        Enemy& enemy = *enemies[index];
        const bool isBoss = (&enemy == bossEnemy);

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

        if (!playerDefeated && (!isBoss || bossIntroTimer <= 0.f))
        {
            player.attackTarget(enemy);
        }

        if (isBoss)
        {
            bossLastPosition = enemy.getPosition();

            if (bossEnemy->consumePhaseFlash())
            {
                screenFlashColor = sf::Color(215, 75, 255);
                screenFlashTimer = 0.45f;
            }
            if (bossEnemy->consumeShieldBreakFlash())
            {
                screenFlashColor = sf::Color(110, 240, 255);
                screenFlashTimer = 0.35f;
            }
            if (bossEnemy->consumePortalRequest())
            {
                spawnTemporalPortals(activeArenaBounds);
            }

            if (enemy.getHp() <= 0)
            {
                bossDefeatCinematic = true;
                bossDefeatTimer = GameConfig::FinalBoss::DefeatDuration;
                bossDefeatExplosionTick = 0.f;
                bossEnemy->clearAttacks();
                playerBullets.clear();
                portals.clear();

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
            const sf::Vector2f deathPos = enemy.getPosition();
            if (bossEnemy != nullptr && bossEnemy->getShieldHp() > 0)
            {
                shieldPulses.append(ShieldDrainPulse{
                    {deathPos.x, deathPos.y - 48.f},
                    {bossEnemy->getPosition().x, bossEnemy->getPosition().y - 72.f},
                    0.f,
                    0.35f
                });
                bossEnemy->damageShield(GameConfig::FinalBoss::MinionShieldDrain);
            }
            spawnEnemyDrop(deathPos);
            enemies.remove_pos_closing_breach(index);
        }
        else
        {
            ++index;
        }
    }

    updatePlayerBullets(deltaTime);
    updatePortals(deltaTime);
    updateShieldPulses(deltaTime);
    updateExplosions(deltaTime);

    if (player.getHp() < previousPlayerHp)
    {
        damageFlashTimer = 0.22f;
    }
    previousPlayerHp = player.getHp();
    damageFlashTimer = std::max(0.f, damageFlashTimer - deltaTime);
    screenFlashTimer = std::max(0.f, screenFlashTimer - deltaTime);
}

void FinalBossLevel::spawnTemporalPortals(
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

    if (activeMinions >= GameConfig::FinalBoss::MaxActiveMinions)
    {
        return;
    }

    const std::size_t slots =
        GameConfig::FinalBoss::MaxActiveMinions - activeMinions;
    const int phase = bossEnemy->getPhase();

    std::vector<std::string> eraPool;
    sf::Color portalColor;
    if (phase == 1)
    {
        eraPool = {"caveman_melee", "caveman_spear", "soldier"};
        portalColor = sf::Color(245, 175, 55);
    }
    else if (phase == 2)
    {
        eraPool = {"cientifico1", "serpiente_murcielago"};
        portalColor = sf::Color(70, 230, 125);
    }
    else
    {
        eraPool = {"future_soldier", "robot", "machetero"};
        portalColor = sf::Color(195, 85, 255);
    }

    const std::size_t toSpawn =
        std::min<std::size_t>(slots, phase >= 3 ? 3 : 2);
    const float scale = getWorldScale(window);
    const float minX = activeArenaBounds.has_value()
        ? activeArenaBounds->minimumX + 95.f
        : worldBounds.position.x + 120.f;
    const float maxX = activeArenaBounds.has_value()
        ? activeArenaBounds->maximumX - 95.f
        : worldBounds.position.x + worldBounds.size.x - 120.f;
    const float minY = GameConfig::FinalBoss::EnemyMinimumSpawnMapY * scale;
    const float maxY = GameConfig::FinalBoss::EnemyMaximumSpawnMapY * scale;

    for (std::size_t i = 0; i < toSpawn; ++i)
    {
        const bool leftSide = (i % 2 == 0);
        const sf::Vector2f portalPos{
            leftSide ? minX : maxX,
            minY + (maxY - minY) * ((i % 2 == 0) ? 0.30f : 0.76f)
        };
        portals.append(TemporalPortal{
            portalPos,
            0.f,
            GameConfig::FinalBoss::PortalVisualDuration,
            portalColor
        });

        const std::string& type = eraPool[i % eraPool.size()];
        auto created = enemyFactory.createEnemies(type, 1);
        std::unique_ptr<Enemy>& minion = created[0];
        minion->setPosition(portalPos);
        minion->setVisualScale(GameConfig::FinalBoss::EnemyVisualScale);

        if (Soldier* soldier = dynamic_cast<Soldier*>(minion.get()))
        {
            soldier->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
            soldier->setSquadSlot(i, toSpawn);
        }
        else if (Robot* robot = dynamic_cast<Robot*>(minion.get()))
        {
            robot->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
        }
        else if (Caveman* caveman = dynamic_cast<Caveman*>(minion.get()))
        {
            caveman->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
        }
        else if (Scientist* scientist = dynamic_cast<Scientist*>(minion.get()))
        {
            scientist->setCollisionGeometry(getNoCollisionAreas(), worldBounds);
            scientist->setSquadSlot(i, toSpawn, scale);
        }

        enemies.append(std::move(minion));
    }
}

void FinalBossLevel::updatePortals(float deltaTime)
{
    for (std::size_t i = 0; i < portals.size();)
    {
        portals[i].timer += deltaTime;
        if (portals[i].timer >= portals[i].duration)
        {
            portals.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }
}

void FinalBossLevel::updateShieldPulses(float deltaTime)
{
    for (std::size_t i = 0; i < shieldPulses.size();)
    {
        shieldPulses[i].timer += deltaTime;
        if (shieldPulses[i].timer >= shieldPulses[i].duration)
        {
            shieldPulses.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }
}

void FinalBossLevel::updateExplosions(float deltaTime)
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

void FinalBossLevel::updatePlayerWeapon(float deltaTime)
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
                direction * GameConfig::FinalBoss::PlayerBulletSpawnOffsetX,
            playerPosition.y + GameConfig::FinalBoss::PlayerBulletSpawnOffsetY),
        direction,
        GameConfig::FinalBoss::PlayerBulletSpeed,
        static_cast<int>(weapon->getDamage()),
        GameConfig::FinalBoss::PlayerBulletColor,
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

void FinalBossLevel::updatePlayerBullets(float deltaTime)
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

void FinalBossLevel::spawnEncounter(
    int encounterIndex,
    const LevelEncounter& encounter)
{
    if (activeEncounterIndex >= 0 || !enemies.is_empty())
    {
        throw std::logic_error("El combate contra el Jefe Final ya fue iniciado");
    }

    activeEncounterIndex = encounterIndex;
    const float scale = getWorldScale(window);
    const float minY = GameConfig::FinalBoss::WalkableMinimumMapY * scale;
    const float maxY = GameConfig::FinalBoss::WalkableMaximumMapY * scale;

    const float arenaMinX = encounter.arenaBounds.has_value()
        ? encounter.arenaBounds->minimumX
        : worldBounds.position.x;
    const float arenaMaxX = encounter.arenaBounds.has_value()
        ? encounter.arenaBounds->maximumX
        : worldBounds.position.x + worldBounds.size.x;

    auto created = enemyFactory.createEnemies("final_boss", 1);
    std::unique_ptr<Enemy>& bossPtr = created[0];
    const sf::Vector2f spawnPos = encounter.enemies[0].position;
    bossPtr->setPosition(spawnPos);
    bossPtr->setVisualScale(GameConfig::FinalBoss::BossVisualScale);

    if (FinalBoss* boss = dynamic_cast<FinalBoss*>(bossPtr.get()))
    {
        boss->setArenaBounds(sf::FloatRect(
            {arenaMinX, minY},
            {arenaMaxX - arenaMinX, maxY - minY}));
        boss->setInvulnerable(true);
        bossEnemy = boss;
        bossIntroTimer = GameConfig::FinalBoss::IntroDuration;
        bossLastPosition = spawnPos;
    }

    enemies.append(std::move(bossPtr));
}

void FinalBossLevel::clampToWalkableArea(
    Entity& entity,
    const std::optional<LevelArenaBounds>& activeArenaBounds)
{
    constexpr float bodyHalfWidth = GameConfig::FinalBoss::BodyHalfWidth;
    const float scale = getWorldScale(window);
    const sf::Vector2f target = entity.getPosition();

    float minimumX = worldBounds.position.x + bodyHalfWidth;
    float maximumX = worldBounds.position.x + worldBounds.size.x - bodyHalfWidth;
    if (activeArenaBounds.has_value())
    {
        minimumX = std::max(minimumX, activeArenaBounds->minimumX);
        maximumX = std::min(maximumX, activeArenaBounds->maximumX);
    }

    const float minimumY = GameConfig::FinalBoss::WalkableMinimumMapY * scale;
    const float maximumY = GameConfig::FinalBoss::WalkableMaximumMapY * scale;

    entity.setPosition({
        std::clamp(target.x, minimumX, maximumX),
        std::clamp(target.y, minimumY, maximumY)
    });
}

void FinalBossLevel::drawWorld()
{
    drawPortals();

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
                    ? GameConfig::FinalBoss::EquippedWeaponFacingOffset
                    : -GameConfig::FinalBoss::EquippedWeaponFacingOffset;
                weapon->setPosition({
                    playerPosition.x + facingOffset,
                    playerPosition.y +
                        GameConfig::FinalBoss::EquippedWeaponHeightOffset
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

    drawShieldPulses();
    drawExplosions();
}

void FinalBossLevel::drawPortals()
{
    for (std::size_t i = 0; i < portals.size(); ++i)
    {
        const TemporalPortal& portal = portals[i];
        const float t = std::clamp(portal.timer / portal.duration, 0.f, 1.f);
        const float openScale = t < 0.2f
            ? (t / 0.2f)
            : (t > 0.8f ? (1.f - t) / 0.2f : 1.f);
        const float spin = portal.timer * 14.f;
        const float radius = (52.f + 6.f * std::sin(spin)) * openScale;

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setScale({0.58f, 1.35f});
        outer.setPosition({portal.position.x, portal.position.y - 68.f});
        outer.setFillColor(sf::Color(portal.color.r, portal.color.g, portal.color.b, 85));
        outer.setOutlineThickness(4.f);
        outer.setOutlineColor(portal.color);
        window->draw(outer);

        sf::CircleShape inner(radius * 0.55f);
        inner.setOrigin({radius * 0.55f, radius * 0.55f});
        inner.setScale({0.55f, 1.3f});
        inner.setPosition({portal.position.x, portal.position.y - 68.f});
        inner.setFillColor(sf::Color(25, 18, 42, 220));
        inner.setOutlineThickness(2.5f);
        inner.setOutlineColor(sf::Color(255, 255, 255, 180));
        window->draw(inner);
    }
}

void FinalBossLevel::drawShieldPulses()
{
    for (std::size_t i = 0; i < shieldPulses.size(); ++i)
    {
        const ShieldDrainPulse& pulse = shieldPulses[i];
        const float t = std::clamp(pulse.timer / pulse.duration, 0.f, 1.f);
        const sf::Vector2f pos = pulse.start + (pulse.end - pulse.start) * t;
        const auto alpha = static_cast<std::uint8_t>((1.f - t) * 235.f);

        sf::CircleShape orb(16.f);
        orb.setOrigin({16.f, 16.f});
        orb.setPosition(pos);
        orb.setFillColor(sf::Color(90, 240, 255, alpha));
        orb.setOutlineThickness(3.f);
        orb.setOutlineColor(sf::Color(255, 255, 255, alpha));
        window->draw(orb);
    }
}

void FinalBossLevel::drawExplosions()
{
    for (std::size_t i = 0; i < explosions.size(); ++i)
    {
        const ExplosionEffect& exp = explosions[i];
        const float progress = std::clamp(exp.timer / exp.duration, 0.f, 1.f);
        const float radius = exp.maxRadius * (0.25f + 0.75f * progress);
        const auto alpha = static_cast<std::uint8_t>((1.f - progress) * 220.f);

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(exp.position);
        outer.setFillColor(sf::Color(200, 75, 255, alpha));
        window->draw(outer);

        sf::CircleShape core(radius * 0.52f);
        core.setOrigin({radius * 0.52f, radius * 0.52f});
        core.setPosition(exp.position);
        core.setFillColor(sf::Color(255, 245, 225, alpha));
        window->draw(core);
    }
}

void FinalBossLevel::drawHud()
{
    const sf::Vector2u windowSize = window->getSize();
    const sf::Vector2f size(
        GameConfig::Level1::HealthBarWidth,
        GameConfig::Level1::HealthBarHeight);

    sf::RectangleShape background(size);
    background.setPosition({
        GameConfig::Level1::HealthBarMargin,
        GameConfig::Level1::HealthBarMargin
    });
    background.setFillColor(GameConfig::Level1::HealthBarBackground);
    window->draw(background);

    const float fraction = player.getMaxHp() > 0
        ? std::clamp(
              static_cast<float>(player.getHp()) /
                  static_cast<float>(player.getMaxHp()),
              0.f,
              1.f)
        : 0.f;
    sf::RectangleShape fill({size.x * fraction, size.y});
    fill.setPosition({
        GameConfig::Level1::HealthBarMargin,
        GameConfig::Level1::HealthBarMargin
    });
    fill.setFillColor(GameConfig::Level1::PlayerHealthBarColor);
    window->draw(fill);

    if (bossEnemy != nullptr)
    {
        drawBossHud(windowSize);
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
        flash.setFillColor(sf::Color(220, 30, 30, alpha));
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

void FinalBossLevel::drawBossHud(const sf::Vector2u& windowSize)
{
    const float w = static_cast<float>(windowSize.x);
    const float barW = std::clamp(w * 0.50f, 420.f, 680.f);
    const float barH = 22.f;
    const float barX = (w - barW) * 0.5f;
    const float barY = 46.f;

    float hpFraction = bossEnemy->getMaxHp() > 0
        ? std::clamp(
              static_cast<float>(bossEnemy->getHp()) /
                  static_cast<float>(bossEnemy->getMaxHp()),
              0.f,
              1.f)
        : 0.f;
    float shieldFraction = bossEnemy->getMaxShieldHp() > 0
        ? std::clamp(
              static_cast<float>(bossEnemy->getShieldHp()) /
                  static_cast<float>(bossEnemy->getMaxShieldHp()),
              0.f,
              1.f)
        : 0.f;

    if (bossIntroTimer > 0.f)
    {
        const float introProgress =
            1.f - (bossIntroTimer / GameConfig::FinalBoss::IntroDuration);
        const float fillFactor = std::clamp(introProgress * 1.4f, 0.f, 1.f);
        hpFraction *= fillFactor;
        shieldFraction *= fillFactor;
    }

    const int phase = bossEnemy->getPhase();
    const sf::Color barColor = phase == 1
        ? sf::Color(245, 165, 45)
        : (phase == 2
               ? sf::Color(65, 220, 120)
               : sf::Color(230, 55, 145));

    // Barra principal de vida
    sf::RectangleShape bg({barW, barH});
    bg.setPosition({barX, barY});
    bg.setFillColor(sf::Color(18, 20, 30, 230));
    bg.setOutlineThickness(2.5f);
    bg.setOutlineColor(bossEnemy->isStunned() ? sf::Color(255, 225, 80) : barColor);
    window->draw(bg);

    sf::RectangleShape fill({barW * hpFraction, barH});
    fill.setPosition({barX, barY});
    fill.setFillColor(barColor);
    window->draw(fill);

    // Barra secundaria de Escudo Temporal
    if (shieldFraction > 0.f)
    {
        const float shieldH = 10.f;
        const float shieldY = barY + barH + 6.f;
        sf::RectangleShape shieldBg({barW, shieldH});
        shieldBg.setPosition({barX, shieldY});
        shieldBg.setFillColor(sf::Color(15, 28, 42, 220));
        shieldBg.setOutlineThickness(1.5f);
        shieldBg.setOutlineColor(sf::Color(115, 235, 255));
        window->draw(shieldBg);

        sf::RectangleShape shieldFill({barW * shieldFraction, shieldH});
        shieldFill.setPosition({barX, shieldY});
        shieldFill.setFillColor(sf::Color(70, 220, 255));
        window->draw(shieldFill);
    }

    const std::string phaseLabel = phase == 1
        ? " // FASE 1: PASADO"
        : (phase == 2
               ? " // FASE 2: PRESENTE"
               : " // FASE 3: COLAPSO");
    drawPixelText(
        std::string(GameConfig::FinalBoss::BossName) + phaseLabel,
        {w * 0.5f, barY - 18.f},
        2.1f,
        barColor);

    if (bossIntroTimer > 0.f)
    {
        sf::RectangleShape banner({500.f, 44.f});
        banner.setOrigin({250.f, 22.f});
        banner.setPosition({w * 0.5f, static_cast<float>(windowSize.y) * 0.22f});
        banner.setFillColor(sf::Color(20, 12, 28, 225));
        banner.setOutlineThickness(2.5f);
        banner.setOutlineColor(sf::Color(215, 95, 255));
        window->draw(banner);

        drawPixelText(
            "ALERTA // JEFE FINAL",
            {w * 0.5f, static_cast<float>(windowSize.y) * 0.22f},
            2.4f,
            sf::Color(255, 220, 105));
    }
    else if (bossEnemy->isStunned())
    {
        drawPixelText(
            "ESCUDO ROTO // X1.5",
            {w * 0.5f, barY + barH + 22.f},
            2.0f,
            sf::Color(255, 225, 85));
    }
}

void FinalBossLevel::drawAmmoCounter(int ammo)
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

void FinalBossLevel::drawPixelText(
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