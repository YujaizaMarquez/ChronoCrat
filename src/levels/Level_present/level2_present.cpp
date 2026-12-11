#include "levels/Level_present/level2_present.hpp"

#include "item/Medkit.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <random>
#include <stdexcept>
#include <utility>

namespace
{
constexpr float Pi = 3.14159265359f;

// Geometría del mapa
constexpr char BackgroundPath[] = "assets/level_maduro/ciudad_nocturna.png";
constexpr float MapWidth = 6400.f;
constexpr float MapHeight = 704.f;
constexpr float WalkableMinY = 479.f;
constexpr float WalkableMaxY = 702.f;
constexpr float PlayerStartX = 200.f;
constexpr float PlayerStartY = 560.f;
constexpr float PlayerScale = 2.0f;

// Obstáculo del autobús
constexpr float BusMinX = 752.2f;
constexpr float BusMaxX = 1306.4f;
constexpr float BusMinY = 488.f;
constexpr float BusMaxY = 636.f;

// Francotirador
constexpr char SniperPath[] = "assets/level_maduro/francotirador_disparando_320x64.png";
constexpr float SniperX = 1040.f;
constexpr float SniperY = 395.f;
constexpr float SniperScale = 1.4f;
constexpr int SniperHp = 260;
constexpr float SniperInterval = 2.1f;

// Tanques y bombas explosivas
constexpr float Tank1ActivateX = 1080.f;
constexpr float Tank1X = 1520.f;
constexpr float Tank2ActivateX = 3350.f;
constexpr float Tank2X = 3950.f;
constexpr float ExtraTankX = 4300.f;
constexpr float TankY = 620.f;
constexpr int MaxCarriedBombs = 6;
constexpr float BombPickupRadiusMap = 85.f;
constexpr float BombThrowRangeMap = 580.f;
constexpr float BombFlightSpeedMap = 880.f;
constexpr float BombArcHeightMap = 145.f;
constexpr float BombExplosionRadiusMap = 120.f;
constexpr float BombRespawnInterval = 2.1f;

constexpr std::array<sf::Vector2f, 6> InitialBombPickups{{
    {380.f, 645.f},
    {560.f, 645.f},
    {720.f, 645.f},
    {2200.f, 645.f},
    {3650.f, 645.f},
    {4750.f, 645.f}
}};

// Lanzacohetes raro (1 tiro destruye cualquier tanque)
constexpr char RocketLauncherId[] = "rocket_launcher";
constexpr char RocketLauncherSprite[] = "assets/arma_lanzacohetes.png";
constexpr char RocketLauncherFallbackSprite[] = "assets/arma_escopeta.png";
constexpr int RocketDropChancePercent = 6;
constexpr int RocketMagazineCapacity = 2;
constexpr float RocketSpeed = 1080.f;
constexpr float RocketExplosionRadiusMap = 165.f;
constexpr int RocketSplashDamage = 180;

// Gas lacrimógeno
constexpr char TearGasPath[] = "assets/level_maduro/bomba_lacrimogena_320x64.png";
constexpr float TearGasCloudDuration = 6.0f;
constexpr float TearGasCloudRadiusMap = 72.f;
constexpr int TearGasDamage = 6;
constexpr float TearGasTickInterval = 0.8f;

// Maduro y su formación escudo de 6 guardias
constexpr float MaduroX = MapWidth - 360.f;
constexpr float MaduroY = 595.f;
constexpr float MaduroTriggerDistMap = 1380.f;
constexpr std::size_t MaduroFormationSlots = 6;
constexpr float MaduroRingRadiusXMap = 122.f;
constexpr float MaduroRingRadiusYMap = 56.f;

LevelWorldBounds buildWorldBounds(const sf::RenderWindow* window)
{
    const float scale = static_cast<float>(window->getSize().y) / MapHeight;
    return {{0.f, 0.f}, {MapWidth * scale, MapHeight * scale}};
}

std::unique_ptr<Weapon> createRocketLauncher()
{
    const bool hasCustomSprite = std::filesystem::exists(RocketLauncherSprite);
    return std::make_unique<Weapon>(
        hasCustomSprite ? RocketLauncherSprite : RocketLauncherFallbackSprite,
        hasCustomSprite ? 64 : 496,
        hasCustomSprite ? 64 : 128,
        hasCustomSprite ? 1.5f : 0.22f,
        RocketLauncherId,
        400.f,
        RocketMagazineCapacity,
        1.15f,
        1.65f);
}
}

Level2Present::Level2Present(sf::RenderWindow* window, Game* game)
    : LevelState(
          window,
          game,
          BackgroundPath,
          Designar::DynArray<LevelEncounter>(),
          buildWorldBounds(window))
{
    const float scale = getWorldScale();

    player.setPosition({PlayerStartX * scale, PlayerStartY * scale});
    player.setVisualScale(PlayerScale);
    player.setCombatStats(28, 92.f, 0.42f);

    guardTextures.load();
    tank.loadAssets();
    extraTank.loadAssets();
    maduroBoss.loadAssets({MaduroX * scale, MaduroY * scale}, scale, MapWidth * scale);
    maduroBoss.setProjectileCallback(
        [this](const sf::Vector2f& muzzle, int damage)
        {
            spawnEnemyProjectile(
                muzzle,
                720.f,
                7.f,
                damage,
                false,
                sf::Color(255, 70, 115),
                getWorldScale());
        });

    // Francotirador
    if (!sniperTexture.loadFromFile(SniperPath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar el francotirador: ") + SniperPath);
    }
    sniperTexture.setSmooth(false);
    const int sniperSize = std::max(1, static_cast<int>(sniperTexture.getSize().y));
    sniperSprite.emplace(sniperTexture);
    sniperSprite->setTextureRect(sf::IntRect({0, 0}, {sniperSize, sniperSize}));
    sniperSprite->setOrigin({static_cast<float>(sniperSize) * 0.5f, static_cast<float>(sniperSize)});
    sniperSprite->setScale({-scale * SniperScale, scale * SniperScale});
    sniperSprite->setPosition({SniperX * scale, (SniperY + 64.f) * scale});

    sniperTarget.setPosition({SniperX * scale, (SniperY + 64.f) * scale});
    sniperTarget.setMaxHp(SniperHp);
    sniperTarget.setHp(SniperHp);

    // Bomba lacrimógena / pickup explosivo
    if (!tearGasTexture.loadFromFile(TearGasPath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar bomba lacrimogena: ") + TearGasPath);
    }
    tearGasTexture.setSmooth(false);
    const int gasSize = std::max(1, static_cast<int>(tearGasTexture.getSize().y));
    tearGasSprite.emplace(tearGasTexture);
    tearGasSprite->setTextureRect(sf::IntRect({0, 0}, {gasSize, gasSize}));
    tearGasSprite->setOrigin({static_cast<float>(gasSize) * 0.5f, static_cast<float>(gasSize) * 0.5f});

    for (const sf::Vector2f& p : InitialBombPickups)
    {
        bombPickups.push_back({{p.x * scale, p.y * scale}});
    }

    configureDropsAndStarterGear(scale);
    spawnAmbushGuards(scale, PlayerStartX + 240.f, 5);
}

float Level2Present::getWorldScale() const
{
    return static_cast<float>(window->getSize().y) / MapHeight;
}

sf::FloatRect Level2Present::getPlayerHurtbox() const
{
    const float width = 64.f * PlayerScale * 0.55f;
    const float height = 64.f * PlayerScale * 0.80f;
    const sf::Vector2f feet = player.getPosition();
    return sf::FloatRect({feet.x - width * 0.5f, feet.y - height}, {width, height});
}

sf::Vector2f Level2Present::getPlayerCenter() const
{
    const sf::FloatRect box = getPlayerHurtbox();
    return {box.position.x + box.size.x * 0.5f, box.position.y + box.size.y * 0.5f};
}

bool Level2Present::isInsideBusObstacle(const sf::Vector2f& worldPos) const
{
    const float s = getWorldScale();
    return worldPos.x >= BusMinX * s && worldPos.x <= BusMaxX * s &&
           worldPos.y >= BusMinY * s && worldPos.y <= BusMaxY * s;
}

void Level2Present::configureDropsAndStarterGear(float scale)
{
    // Arma inicial usando el sistema nativo de worldItems de LevelState
    auto starter = std::make_unique<Weapon>();
    starter->setPosition({(PlayerStartX + 85.f) * scale, PlayerStartY * scale});
    addWorldItem(std::move(starter));

    // Drops de enemigos: lanzacohetes muy raro (6%), botiquín (22%) y arma estándar (16%)
    addEnemyDropRule(RocketDropChancePercent, []() { return createRocketLauncher(); });
    addEnemyDropRule(22, []() { return std::make_unique<Medkit>(); });
    addEnemyDropRule(16, []() { return std::make_unique<Weapon>(); });
}

void Level2Present::spawnAmbushGuards(float scale, float centerMapX, std::size_t count)
{
    for (std::size_t i = 0; i < count; ++i)
    {
        auto guard = std::make_unique<PresentGuard>(
            PresentGuard::Role::AmbushMelee,
            guardTextures,
            scale);

        const float angle = (2.f * Pi * static_cast<float>(i)) / static_cast<float>(count);
        const float mapX = std::clamp(centerMapX + std::cos(angle) * 185.f, 90.f, MapWidth - 90.f);
        const float mapY = std::clamp(
            PlayerStartY + std::sin(angle) * 75.f,
            WalkableMinY,
            WalkableMaxY);
        guard->setPosition({mapX * scale, mapY * scale});
        guards.push_back(std::move(guard));
    }
}

sf::Vector2f Level2Present::getMaduroFormationPos(std::size_t slot, float scale) const
{
    // Anillo escudo de 6 guardias rodeando completamente a Maduro
    const float angle =
        Pi + (2.f * Pi * static_cast<float>(slot)) / static_cast<float>(MaduroFormationSlots);
    const float mapX = std::clamp(
        MaduroX + std::cos(angle) * MaduroRingRadiusXMap,
        80.f,
        MapWidth - 48.f);
    const float mapY = std::clamp(
        MaduroY + std::sin(angle) * MaduroRingRadiusYMap,
        WalkableMinY,
        WalkableMaxY);
    return {mapX * scale, mapY * scale};
}

void Level2Present::spawnMaduroShieldRing(float scale, bool fillEmptyOnly)
{
    std::array<bool, MaduroFormationSlots> occupied{};
    if (fillEmptyOnly)
    {
        for (const std::unique_ptr<PresentGuard>& g : guards)
        {
            if (g->getRole() == PresentGuard::Role::ShieldFormation &&
                g->getHp() > 0 &&
                g->getFormationSlot() < MaduroFormationSlots)
            {
                occupied[g->getFormationSlot()] = true;
            }
        }
    }

    for (std::size_t slot = 0; slot < MaduroFormationSlots; ++slot)
    {
        if (fillEmptyOnly && occupied[slot])
        {
            continue;
        }

        const sf::Vector2f target = getMaduroFormationPos(slot, scale);
        sf::Vector2f spawnPos = target;

        if (fillEmptyOnly)
        {
            const sf::Vector2f maduroPos = maduroBoss.getPosition();
            const sf::Vector2f dir = target - maduroPos;
            const float len = std::max(1.f, std::hypot(dir.x, dir.y));
            spawnPos = {
                std::clamp(
                    target.x + (dir.x / len) * 190.f * scale,
                    80.f * scale,
                    (MapWidth - 32.f) * scale),
                std::clamp(
                    target.y + (dir.y / len) * 70.f * scale,
                    WalkableMinY * scale,
                    WalkableMaxY * scale)
            };
        }

        auto guard = std::make_unique<PresentGuard>(
            PresentGuard::Role::ShieldFormation,
            guardTextures,
            scale);
        guard->setPosition(spawnPos);
        guard->setFormationSlot(slot, target);
        guard->setStaggerCooldown(0.6f + 0.45f * static_cast<float>(slot));
        guard->setProjectileCallback(
            [this](const sf::Vector2f& muzzle, int damage)
            {
                spawnEnemyProjectile(
                    muzzle,
                    680.f,
                    6.f,
                    damage,
                    false,
                    sf::Color(255, 220, 90),
                    getWorldScale());
            });
        guards.push_back(std::move(guard));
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

void Level2Present::handleLevelEvent(sf::Event& event)
{
    const auto* keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed == nullptr || playerDefeated || maduroBoss.isEscaping())
    {
        return;
    }

    if (keyPressed->code == sf::Keyboard::Key::E)
    {
        tryPickupExplosiveBomb(getWorldScale());
    }
    else if (keyPressed->code == sf::Keyboard::Key::G)
    {
        throwExplosiveBomb(getWorldScale());
    }
}

bool Level2Present::tryPickupExplosiveBomb(float scale)
{
    if (carriedExplosiveBombs >= MaxCarriedBombs)
    {
        return false;
    }

    const sf::Vector2f feet = player.getPosition();
    const float radiusSq = (BombPickupRadiusMap * scale) * (BombPickupRadiusMap * scale);

    for (std::size_t i = 0; i < bombPickups.size(); ++i)
    {
        const sf::Vector2f diff = bombPickups[i].position - feet;
        if (diff.x * diff.x + diff.y * diff.y <= radiusSq)
        {
            ++carriedExplosiveBombs;
            bombPickups.erase(bombPickups.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

void Level2Present::throwExplosiveBomb(float scale)
{
    if (carriedExplosiveBombs <= 0)
    {
        return;
    }

    --carriedExplosiveBombs;
    const sf::Vector2f start = getPlayerCenter();
    const float dir = player.isFacingRight() ? 1.f : -1.f;
    const sf::Vector2f target{
        std::clamp(start.x + dir * BombThrowRangeMap * scale, 40.f, MapWidth * scale - 40.f),
        player.getPosition().y
    };
    const float dist = std::hypot(target.x - start.x, target.y - start.y);
    const float duration = std::clamp(dist / (BombFlightSpeedMap * scale), 0.45f, 1.35f);

    thrownBombs.push_back({start, target, start, 0.f, duration});
}

void Level2Present::spawnEnemyProjectile(
    const sf::Vector2f& start,
    float speedMap,
    float radiusMap,
    int damage,
    bool homesIn,
    const sf::Color& color,
    float scale)
{
    const sf::Vector2f offset = getPlayerCenter() - start;
    const float dist = std::hypot(offset.x, offset.y);
    if (dist <= 0.001f)
    {
        return;
    }

    const float speed = speedMap * scale;
    enemyProjectiles.push_back({
        start,
        {offset.x / dist * speed, offset.y / dist * speed},
        2.5f,
        radiusMap * scale,
        damage,
        homesIn,
        color
    });
}

void Level2Present::updateSniper(float dt, float scale)
{
    if (!sniperActivated || sniperTarget.getHp() <= 0 || !sniperSprite)
    {
        return;
    }

    const int frameSize = std::max(1, static_cast<int>(sniperTexture.getSize().y));
    const int frameCount = std::max(1, static_cast<int>(sniperTexture.getSize().x) / frameSize);
    sniperAnimTimer += dt;
    while (sniperAnimTimer >= 0.12f)
    {
        sniperAnimTimer -= 0.12f;
        sniperFrame = (sniperFrame + 1) % frameCount;
        sniperSprite->setTextureRect(sf::IntRect({sniperFrame * frameSize, 0}, {frameSize, frameSize}));
    }

    sniperShotTimer -= dt;
    if (sniperShotTimer <= 0.f)
    {
        ++sniperShotsFired;
        const bool homesIn = (sniperShotsFired % 6 == 0);
        spawnEnemyProjectile(
            {SniperX * scale, (SniperY + 26.f) * scale},
            homesIn ? 540.f : 690.f,
            homesIn ? 8.f : 5.5f,
            homesIn ? 16 : 9,
            homesIn,
            homesIn ? sf::Color(255, 75, 120) : sf::Color(255, 225, 95),
            scale);
        sniperShotTimer = SniperInterval;
    }
}

void Level2Present::updateTearGas(float dt, float scale)
{
    if (!maduroBoss.isEscaping())
    {
        tearGasSpawnTimer -= dt;
        if (tearGasSpawnTimer <= 0.f)
        {
            static std::mt19937 rng{std::random_device{}()};
            std::uniform_real_distribution<float> nextInterval(2.6f, 4.4f);
            std::uniform_real_distribution<float> xOff(-220.f, 220.f);
            std::uniform_real_distribution<float> yOff(-90.f, 90.f);
            std::uniform_real_distribution<float> fallSpeed(215.f, 275.f);

            const float playerMapX = player.getPosition().x / scale;
            const float playerMapY = player.getPosition().y / scale;
            const float bombX = std::clamp(playerMapX + xOff(rng), 110.f, MapWidth - 110.f);
            const float targetY = std::clamp(playerMapY + yOff(rng), WalkableMinY, WalkableMaxY);

            tearGasBombs.push_back({
                {bombX * scale, -70.f * scale},
                {0.f, fallSpeed(rng) * scale},
                targetY * scale
            });
            tearGasSpawnTimer = nextInterval(rng);
        }
    }

    const int gasSize = std::max(1, static_cast<int>(tearGasTexture.getSize().y));
    const int gasFrames = std::max(1, static_cast<int>(tearGasTexture.getSize().x) / gasSize);

    for (std::size_t i = 0; i < tearGasBombs.size();)
    {
        TearGasBomb& b = tearGasBombs[i];
        b.position += b.velocity * dt;
        b.animationTimer += dt;
        if (b.animationTimer >= 0.12f)
        {
            b.animationTimer -= 0.12f;
            b.frame = (b.frame + 1) % gasFrames;
        }

        if (b.position.y >= b.targetY)
        {
            tearGasClouds.push_back({{b.position.x, b.targetY}, 0.f});
            tearGasBombs.erase(tearGasBombs.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }

    tearGasDamageCooldown = std::max(0.f, tearGasDamageCooldown - dt);
    const sf::Vector2f feet = player.getPosition();
    const float radiusSq = (TearGasCloudRadiusMap * scale) * (TearGasCloudRadiusMap * scale);

    for (std::size_t i = 0; i < tearGasClouds.size();)
    {
        tearGasClouds[i].age += dt;
        if (tearGasClouds[i].age >= TearGasCloudDuration)
        {
            tearGasClouds.erase(tearGasClouds.begin() + static_cast<std::ptrdiff_t>(i));
            continue;
        }

        if (tearGasDamageCooldown <= 0.f && !player.isDead() && !maduroBoss.isEscaping())
        {
            const sf::Vector2f diff = feet - tearGasClouds[i].position;
            if (diff.x * diff.x + diff.y * diff.y <= radiusSq)
            {
                player.takeHazardDamage(TearGasDamage);
                tearGasDamageCooldown = TearGasTickInterval;
            }
        }
        ++i;
    }
}

void Level2Present::updateThrownBombs(float dt, float scale)
{
    const float arcHeight = BombArcHeightMap * scale;
    const float blastRadius = BombExplosionRadiusMap * scale;
    const float blastRadiusSq = blastRadius * blastRadius;

    for (std::size_t i = 0; i < thrownBombs.size();)
    {
        ThrownBomb& b = thrownBombs[i];
        b.elapsed += dt;
        const float progress = std::clamp(b.elapsed / b.flightDuration, 0.f, 1.f);
        b.position = b.start + (b.target - b.start) * progress;
        b.position.y -= std::sin(progress * Pi) * arcHeight;

        if (progress >= 1.f)
        {
            explosions.push_back({b.target, 0.f, 0.45f, BombExplosionRadiusMap});

            // 4 bombas destruyen exactamente un tanque
            if (tank.isAlive())
            {
                const sf::FloatRect box = tank.getHitbox();
                const sf::Vector2f closest{
                    std::clamp(b.target.x, box.position.x, box.position.x + box.size.x),
                    std::clamp(b.target.y, box.position.y, box.position.y + box.size.y)
                };
                const sf::Vector2f diff = b.target - closest;
                if (diff.x * diff.x + diff.y * diff.y <= blastRadiusSq)
                {
                    tank.applyBombDamage();
                }
            }
            if (extraTank.isAlive())
            {
                const sf::FloatRect box = extraTank.getHitbox();
                const sf::Vector2f closest{
                    std::clamp(b.target.x, box.position.x, box.position.x + box.size.x),
                    std::clamp(b.target.y, box.position.y, box.position.y + box.size.y)
                };
                const sf::Vector2f diff = b.target - closest;
                if (diff.x * diff.x + diff.y * diff.y <= blastRadiusSq)
                {
                    extraTank.applyBombDamage();
                }
            }

            // También daña enemigos en área
            for (const std::unique_ptr<PresentGuard>& g : guards)
            {
                if (g->getHp() <= 0)
                {
                    continue;
                }
                const sf::Vector2f diff = g->getPosition() - b.target;
                if (diff.x * diff.x + diff.y * diff.y <= blastRadiusSq)
                {
                    g->setHp(g->getHp() - 65);
                }
            }

            if (maduroBoss.isEncounterActive() && !maduroBoss.isEscaping())
            {
                const sf::Vector2f diff = maduroBoss.getPosition() - b.target;
                if (diff.x * diff.x + diff.y * diff.y <= blastRadiusSq)
                {
                    maduroBoss.setHp(maduroBoss.getHp() - 75);
                }
            }

            thrownBombs.erase(thrownBombs.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }
}

void Level2Present::updatePlayerWeapon(float dt)
{
    Weapon* weapon = player.getEquippedWeapon();
    if (weapon == nullptr)
    {
        return;
    }

    weapon->updateFireCooldown(dt);
    if (playerDefeated ||
        maduroBoss.isEscaping() ||
        !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
        !weapon->tryFire())
    {
        return;
    }

    const sf::Vector2f pPos = player.getPosition();
    const float dir = player.isFacingRight() ? 1.f : -1.f;
    const sf::Vector2f spawnPos{pPos.x + dir * 36.f, pPos.y - 44.f};

    if (weapon->getWeaponId() == RocketLauncherId)
    {
        rockets.push_back({spawnPos, dir * RocketSpeed, 1.6f});
    }
    else
    {
        playerBullets.append(Bullet(
            spawnPos,
            dir,
            950.f,
            static_cast<int>(weapon->getDamage()),
            sf::Color(255, 225, 100),
            GameConfig::Bullet::Radius,
            weapon->getRangeMultiplier()));
    }

    if (weapon->getAmmo() == 0)
    {
        Inventory& inv = player.getInventory();
        for (std::size_t i = 0; i < inv.capacity(); ++i)
        {
            if (inv.get(i) == weapon)
            {
                inv.removeAt(i);
                player.selectInventorySlot(0);
                break;
            }
        }
    }
}

void Level2Present::updatePlayerBullets(float dt)
{
    const LevelWorldBounds wb = buildWorldBounds(window);
    const sf::FloatRect worldRect(wb.minimum, wb.maximum - wb.minimum);
    static const Designar::DynArray<sf::FloatRect> noObstacleRects;

    Designar::DynArray<Entity*> targets;
    if (sniperTarget.getHp() > 0)
    {
        targets.append(&sniperTarget);
    }
    if (tank.isAlive())
    {
        targets.append(&tank);
    }
    if (extraTank.isAlive())
    {
        targets.append(&extraTank);
    }
    if (maduroBoss.isEncounterActive() && !maduroBoss.isEscaping())
    {
        targets.append(&maduroBoss);
    }
    for (const std::unique_ptr<PresentGuard>& g : guards)
    {
        if (g->getHp() > 0)
        {
            targets.append(g.get());
        }
    }

    for (std::size_t i = 0; i < playerBullets.size();)
    {
        if (!playerBullets[i].update(dt, targets, noObstacleRects, worldRect))
        {
            playerBullets.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }
}

void Level2Present::updateRockets(float dt, float scale)
{
    const float maxWorldX = MapWidth * scale;
    const float splashRadiusSq =
        (RocketExplosionRadiusMap * scale) * (RocketExplosionRadiusMap * scale);

    for (std::size_t i = 0; i < rockets.size();)
    {
        RocketProjectile& r = rockets[i];
        r.remainingLifetime -= dt;
        r.position.x += r.velocityX * dt;

        bool detonated =
            r.remainingLifetime <= 0.f || r.position.x < 0.f || r.position.x > maxWorldX;
        bool directTankHit = false;
        bool directExtraTankHit = false;

        if (!detonated && tank.isAlive())
        {
            const sf::FloatRect tankBox = tank.getHitbox();
            if (tankBox.contains(r.position) ||
            (std::abs(r.position.x - (tankBox.position.x + tankBox.size.x * 0.5f)) <=
                tankBox.size.x * 0.55f &&
            std::abs(r.position.y - (tankBox.position.y + tankBox.size.y * 0.5f)) <=
                tankBox.size.y * 0.65f))
            {
                detonated = true;
                directTankHit = true;
            }
        }
        if (!detonated && extraTank.isAlive())
        {
            const sf::FloatRect tankBox = extraTank.getHitbox();
            if (tankBox.contains(r.position) ||
            (std::abs(r.position.x - (tankBox.position.x + tankBox.size.x * 0.5f)) <=
                tankBox.size.x * 0.55f &&
            std::abs(r.position.y - (tankBox.position.y + tankBox.size.y * 0.5f)) <=
                tankBox.size.y * 0.65f))
            {
                detonated = true;
                directExtraTankHit = true;
            }
        }

        if (!detonated)
        {
            for (const std::unique_ptr<PresentGuard>& g : guards)
            {
                if (g->getHp() > 0 &&
                    std::hypot(r.position.x - g->getPosition().x,
                               r.position.y - (g->getPosition().y - 55.f)) <= 46.f)
                {
                    detonated = true;
                    break;
                }
            }
        }

        if (!detonated && maduroBoss.isEncounterActive() && !maduroBoss.isEscaping())
        {
            if (std::hypot(r.position.x - maduroBoss.getPosition().x,
                           r.position.y - (maduroBoss.getPosition().y - 68.f)) <= 58.f)
            {
                detonated = true;
            }
        }

        if (detonated)
        {
            explosions.push_back({r.position, 0.f, 0.55f, RocketExplosionRadiusMap});

            // 1 disparo de lanzacohetes destruye el tanque al instante
            if (tank.isAlive())
            {
                const sf::FloatRect box = tank.getHitbox();
                const sf::Vector2f closest{
                    std::clamp(r.position.x, box.position.x, box.position.x + box.size.x),
                    std::clamp(r.position.y, box.position.y, box.position.y + box.size.y)
                };
                const sf::Vector2f diff = r.position - closest;
                if (directTankHit || diff.x * diff.x + diff.y * diff.y <= splashRadiusSq)
                {
                    tank.applyRocketDamage();
                }
            }
            if (extraTank.isAlive())
            {
                const sf::FloatRect box = extraTank.getHitbox();
                const sf::Vector2f closest{
                    std::clamp(r.position.x, box.position.x, box.position.x + box.size.x),
                    std::clamp(r.position.y, box.position.y, box.position.y + box.size.y)
                };
                const sf::Vector2f diff = r.position - closest;
                if (directExtraTankHit || diff.x * diff.x + diff.y * diff.y <= splashRadiusSq)
                {
                    extraTank.applyRocketDamage();
                }
            }

            for (const std::unique_ptr<PresentGuard>& g : guards)
            {
                if (g->getHp() <= 0)
                {
                    continue;
                }
                const sf::Vector2f diff = g->getPosition() - r.position;
                if (diff.x * diff.x + diff.y * diff.y <= splashRadiusSq)
                {
                    g->setHp(g->getHp() - RocketSplashDamage);
                }
            }

            if (maduroBoss.isEncounterActive() && !maduroBoss.isEscaping())
            {
                const sf::Vector2f diff = maduroBoss.getPosition() - r.position;
                if (diff.x * diff.x + diff.y * diff.y <= splashRadiusSq)
                {
                    maduroBoss.setHp(maduroBoss.getHp() - RocketSplashDamage);
                }
            }

            rockets.erase(rockets.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }
}

void Level2Present::updateEnemyProjectiles(float dt, float scale)
{
    const float maxX = MapWidth * scale;
    const float maxY = MapHeight * scale;
    const sf::FloatRect hurtbox = getPlayerHurtbox();
    const sf::Vector2f center = getPlayerCenter();

    for (std::size_t i = 0; i < enemyProjectiles.size();)
    {
        EnemyProjectile& p = enemyProjectiles[i];
        p.remainingLifetime -= dt;

        if (p.homesIn)
        {
            const float speed = std::hypot(p.velocity.x, p.velocity.y);
            const sf::Vector2f offset = center - p.position;
            const float dist = std::hypot(offset.x, offset.y);
            if (dist > 0.001f)
            {
                p.velocity = {offset.x / dist * speed, offset.y / dist * speed};
            }
        }

        p.position += p.velocity * dt;
        const sf::FloatRect pBox(
            {p.position.x - p.radius, p.position.y - p.radius},
            {p.radius * 2.f, p.radius * 2.f});

        bool remove =
            p.remainingLifetime <= 0.f ||
            p.position.x < 0.f || p.position.x > maxX ||
            p.position.y < 0.f || p.position.y > maxY;

        if (!remove && !player.isDead() && hurtbox.findIntersection(pBox))
        {
            player.takeHazardDamage(p.damage);
            remove = true;
        }

        if (remove)
        {
            enemyProjectiles.erase(enemyProjectiles.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }
}

void Level2Present::updateExplosions(float dt)
{
    for (std::size_t i = 0; i < explosions.size();)
    {
        explosions[i].age += dt;
        if (explosions[i].age >= explosions[i].duration)
        {
            explosions.erase(explosions.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }
}

void Level2Present::updateTankProgression(float dt, float scale)
{
    const float playerX = player.getPosition().x;

    if (!tank.isActive() && tankStage == 0 && playerX >= Tank1ActivateX * scale)
    {
        tank.activate({Tank1X * scale, TankY * scale}, scale);
    }
    else if (!tankPairActivated && tankStage == 1 && playerX >= Tank2ActivateX * scale)
    {
        tank.activate({Tank2X * scale, TankY * scale}, scale);
        extraTank.activate({ExtraTankX * scale, TankY * scale}, scale);
        tankPairActivated = true;
    }

    tank.updateTank(
    dt,scale,player,getPlayerHurtbox(),WalkableMinY * scale,WalkableMaxY * scale,!maduroBoss.isEscaping());
    extraTank.updateTank(
    dt,scale,player,getPlayerHurtbox(),WalkableMinY * scale,WalkableMaxY * scale,!maduroBoss.isEscaping());

    if (tank.consumeDestroyedEvent())
    {
        spawnEnemyDrop(tank.getPosition());
        if (tankStage == 0)
        {
            tankStage = 1;
            tankReinforcementsPending = true;
            tankReinforcementsTimer = 1.8f;
        }
        else
        {
            if (!tank.isAlive() && !extraTank.isAlive())
            {
                tankStage = 2;
            }
        }
    }

    if (extraTank.consumeDestroyedEvent())
    {
        spawnEnemyDrop(extraTank.getPosition());
        if (tankStage == 1 && !tank.isAlive())
        {
            tankStage = 2;
        }
    }

    if (tankReinforcementsPending)
    {
        tankReinforcementsTimer -= dt;
        if (tankReinforcementsTimer <= 0.f)
        {
            tankReinforcementsPending = false;
            spawnAmbushGuards(scale, player.getPosition().x / scale + 420.f, 5);
        }
    }

    // Reaparición automática de bomba explosiva si el jugador se queda sin bombas ante un tanque
    if ((tank.isAlive() || extraTank.isAlive()) &&
        carriedExplosiveBombs == 0 &&
        thrownBombs.empty())
    {
        const float nearSq = (440.f * scale) * (440.f * scale);
        bool hasNear = false;
        for (const BombPickup& bp : bombPickups)
        {
            const sf::Vector2f diff = bp.position - player.getPosition();
            if (diff.x * diff.x + diff.y * diff.y <= nearSq)
            {
                hasNear = true;
                break;
            }
        }

        if (!hasNear)
        {
            bombRespawnTimer += dt;
            if (bombRespawnTimer >= BombRespawnInterval)
            {
                bombRespawnTimer = 0.f;
                const float x = std::clamp(
                    player.getPosition().x + (player.isFacingRight() ? 95.f : -95.f) * scale,
                    90.f * scale,
                    (MapWidth - 90.f) * scale);
                bombPickups.push_back({{x, player.getPosition().y}});
            }
        }
        else
        {
            bombRespawnTimer = 0.f;
        }
    }
    else
    {
        bombRespawnTimer = 0.f;
    }
}

void Level2Present::updateMaduroEncounter(float dt, float scale)
{
    const sf::Vector2f diff = player.getPosition() - maduroBoss.getPosition();
    const float dist = std::hypot(diff.x, diff.y);

    if (!maduroBoss.isEncounterActive() && dist <= MaduroTriggerDistMap * scale)
    {
        maduroBoss.activateEncounter();
        if (!maduroDefendersSpawned)
        {
            spawnMaduroShieldRing(scale, false);
            maduroDefendersSpawned = true;
        }
    }

    std::size_t activeShieldCount = 0;
    for (const std::unique_ptr<PresentGuard>& g : guards)
    {
        if (g->getRole() == PresentGuard::Role::ShieldFormation && g->getHp() > 0)
        {
            ++activeShieldCount;
        }
    }
    maduroBoss.setActiveShieldGuardCount(activeShieldCount);
    maduroBoss.updateAI(dt, player);

    if (maduroBoss.consumeReinforcementRequest())
    {
        spawnMaduroShieldRing(scale, true);
    }

    if (maduroBoss.isEscaping())
    {
        enemyProjectiles.clear();
        tearGasBombs.clear();
        guards.clear();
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

    const float dt = std::min(std::max(0.f, deltaTime), 0.05f);
    const float scale = getWorldScale();
    const sf::Vector2f prevPos = player.getPosition();

    // Durante la cinemática de huida se bloquean los controles del jugador
    player.update(dt, !maduroBoss.isEscaping());

    sf::Vector2f pos = player.getPosition();
    pos.x = std::clamp(pos.x, 32.f, MapWidth * scale - 32.f);
    pos.y = std::clamp(pos.y, WalkableMinY * scale, WalkableMaxY * scale);

    if (isInsideBusObstacle(pos))
    {
        sf::Vector2f resolved = prevPos;
        if (!isInsideBusObstacle({pos.x, prevPos.y}))
        {
            resolved.x = pos.x;
        }
        if (!isInsideBusObstacle({resolved.x, pos.y}))
        {
            resolved.y = pos.y;
        }
        pos = resolved;
    }
    player.setPosition(pos);

    if (!sniperActivated && (pos.x != prevPos.x || pos.y != prevPos.y))
    {
        sniperActivated = true;
    }

    updateSniper(dt, scale);
    updateTearGas(dt, scale);
    updateTankProgression(dt, scale);
    updateThrownBombs(dt, scale);
    updateMaduroEncounter(dt, scale);

    // Actualizar todos los guardias (emboscada + escolta escudo de Maduro)
    for (std::size_t i = 0; i < guards.size();)
    {
        PresentGuard& g = *guards[i];
        if (g.getRole() == PresentGuard::Role::ShieldFormation)
        {
            g.updateFormationTarget(getMaduroFormationPos(g.getFormationSlot(), scale));
        }

        g.updateAI(dt, player);

        sf::Vector2f gPos = g.getPosition();
        gPos.x = std::clamp(gPos.x, 32.f, MapWidth * scale - 32.f);
        gPos.y = std::clamp(gPos.y, WalkableMinY * scale, WalkableMaxY * scale);
        g.setPosition(gPos);

        if (!maduroBoss.isEscaping() && g.getHp() > 0)
        {
            player.attackTarget(g);
        }

        if (g.isDead())
        {
            spawnEnemyDrop(g.getPosition());
            guards.erase(guards.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }

    if (!maduroBoss.isEscaping())
    {
        if (sniperTarget.getHp() > 0)
        {
            player.attackTarget(sniperTarget);
        }
        if (tank.isAlive())
        {
            player.attackTarget(tank);
        }
        if (extraTank.isAlive())
        {
            player.attackTarget(extraTank);
        }
        if (maduroBoss.isEncounterActive())
        {
            player.attackTarget(maduroBoss);
        }

        updatePlayerWeapon(dt);
        updatePlayerBullets(dt);
        updateRockets(dt, scale);
        updateEnemyProjectiles(dt, scale);
    }

    updateExplosions(dt);

    if (sniperTarget.getHp() <= 0 && !sniperDropSpawned)
    {
        spawnEnemyDrop(sniperTarget.getPosition());
        sniperDropSpawned = true;
    }

    if (player.isDead())
    {
        playerDefeated = true;
        triggerDefeat();
    }
    else if (maduroBoss.isEscapeFinished())
    {
        levelCompleted = true;
        triggerVictory();
    }
}

void Level2Present::drawSniperAndGas(float scale)
{
    if (sniperSprite && sniperTarget.getHp() > 0)
    {
        window->draw(*sniperSprite);
    }

    if (tearGasSprite)
    {
        const int gasSize = std::max(1, static_cast<int>(tearGasTexture.getSize().y));
        tearGasSprite->setScale({scale * 0.9f, scale * 0.9f});

        for (const TearGasBomb& b : tearGasBombs)
        {
            tearGasSprite->setTextureRect(sf::IntRect({b.frame * gasSize, 0}, {gasSize, gasSize}));
            tearGasSprite->setPosition(b.position);
            window->draw(*tearGasSprite);
        }

        tearGasSprite->setTextureRect(sf::IntRect({0, 0}, {gasSize, gasSize}));
        for (const BombPickup& bp : bombPickups)
        {
            tearGasSprite->setPosition({bp.position.x, bp.position.y - 10.f * scale});
            window->draw(*tearGasSprite);
        }
    }

    for (const TearGasCloud& c : tearGasClouds)
    {
        const float progress = std::clamp(c.age / TearGasCloudDuration, 0.f, 1.f);
        const std::uint8_t alpha = static_cast<std::uint8_t>(26.f * (1.f - progress));
        for (int puff = 0; puff < 10; ++puff)
        {
            const float angle = static_cast<float>(puff) * 0.63f;
            const float r = TearGasCloudRadiusMap * scale * (0.48f + (puff % 3) * 0.14f);
            sf::CircleShape shape(r);
            shape.setOrigin({r, r});
            shape.setPosition({
                c.position.x + std::cos(angle) * TearGasCloudRadiusMap * scale * 0.55f,
                c.position.y + std::sin(angle) * TearGasCloudRadiusMap * scale * 0.28f
            });
            shape.setFillColor(sf::Color(130, 145, 120, alpha));
            window->draw(shape);
        }
    }
}

void Level2Present::drawBombsAndRockets(float scale)
{
    if (tearGasSprite)
    {
        const int gasSize = std::max(1, static_cast<int>(tearGasTexture.getSize().y));
        tearGasSprite->setTextureRect(sf::IntRect({0, 0}, {gasSize, gasSize}));
        tearGasSprite->setScale({scale * 0.9f, scale * 0.9f});
        for (const ThrownBomb& b : thrownBombs)
        {
            tearGasSprite->setPosition(b.position);
            window->draw(*tearGasSprite);
        }
    }

    for (const RocketProjectile& r : rockets)
    {
        const float dir = r.velocityX >= 0.f ? 1.f : -1.f;
        sf::RectangleShape body({28.f, 10.f});
        body.setOrigin({14.f, 5.f});
        body.setPosition(r.position);
        body.setFillColor(sf::Color(70, 82, 65));
        body.setOutlineColor(sf::Color(235, 195, 75));
        body.setOutlineThickness(1.5f);
        window->draw(body);

        sf::CircleShape flame(7.f);
        flame.setOrigin({7.f, 7.f});
        flame.setPosition({r.position.x - dir * 18.f, r.position.y});
        flame.setFillColor(sf::Color(255, 145, 35));
        window->draw(flame);
    }

    for (const EnemyProjectile& p : enemyProjectiles)
    {
        sf::CircleShape s(p.radius);
        s.setOrigin({p.radius, p.radius});
        s.setPosition(p.position);
        s.setFillColor(p.color);
        window->draw(s);
    }

    for (const ExplosionFx& e : explosions)
    {
        const float progress = std::clamp(e.age / e.duration, 0.f, 1.f);
        const float radius = e.radiusMap * scale * (0.25f + 0.75f * progress);
        const std::uint8_t alpha = static_cast<std::uint8_t>(255.f * (1.f - progress));

        sf::CircleShape outer(radius);
        outer.setOrigin({radius, radius});
        outer.setPosition(e.position);
        outer.setFillColor(sf::Color(235, 85, 28, alpha));
        outer.setOutlineColor(sf::Color(255, 195, 65, alpha));
        outer.setOutlineThickness(3.f * scale);
        window->draw(outer);

        sf::CircleShape inner(radius * 0.55f);
        inner.setOrigin({radius * 0.55f, radius * 0.55f});
        inner.setPosition(e.position);
        inner.setFillColor(sf::Color(255, 225, 95, alpha));
        window->draw(inner);
    }
}

void Level2Present::drawWorld()
{
    const float scale = getWorldScale();
    drawSniperAndGas(scale);
    maduroBoss.drawEffects(*window, scale);

    std::vector<Entity*> entities;
    entities.reserve(guards.size() + 3);
    entities.push_back(&player);
    if (tank.isAlive())
    {
        entities.push_back(&tank);
    }
    if (extraTank.isAlive())
    {
        entities.push_back(&extraTank);
    }
    entities.push_back(&maduroBoss);
    for (const std::unique_ptr<PresentGuard>& g : guards)
    {
        entities.push_back(g.get());
    }

    std::sort(
        entities.begin(),
        entities.end(),
        [](const Entity* a, const Entity* b)
        {
            return a->getPosition().y < b->getPosition().y;
        });

    for (Entity* entity : entities)
    {
        entity->draw(*window);
        if (entity == &player)
        {
            if (Weapon* weapon = player.getEquippedWeapon())
            {
                const sf::Vector2f pPos = player.getPosition();
                const float offsetX = player.isFacingRight() ? 22.f : -22.f;
                weapon->setPosition({pPos.x + offsetX, pPos.y - 38.f});
                weapon->getAnimation().setFacingRight(player.isFacingRight());
                weapon->drawHeld(*window);
            }
        }
    }

    for (std::size_t i = 0; i < playerBullets.size(); ++i)
    {
        playerBullets[i].draw(*window);
    }

    tank.drawEffects(*window, scale);
    extraTank.drawEffects(*window, scale);
    drawBombsAndRockets(scale);
}

void Level2Present::drawHealthBar(
    const sf::Vector2f& pos,
    const sf::Vector2f& size,
    int hp,
    int maxHp,
    const sf::Color& fillColor)
{
    sf::RectangleShape bg(size);
    bg.setPosition(pos);
    bg.setFillColor(sf::Color(22, 24, 30, 220));
    bg.setOutlineColor(sf::Color(180, 185, 195, 180));
    bg.setOutlineThickness(2.f);
    window->draw(bg);

    const float ratio = maxHp > 0
        ? std::clamp(static_cast<float>(hp) / static_cast<float>(maxHp), 0.f, 1.f)
        : 0.f;
    sf::RectangleShape fill({size.x * ratio, size.y});
    fill.setPosition(pos);
    fill.setFillColor(fillColor);
    window->draw(fill);
}

void Level2Present::drawAmmoAndBombsHud(const sf::Vector2u& windowSize)
{
    if (const Weapon* weapon = player.getEquippedWeapon())
    {
        drawAmmoCounter(weapon->getAmmo());
    }

    const float panelX = static_cast<float>(windowSize.x) - 210.f;
    const float panelY = 20.f;
    sf::RectangleShape bombPanel({190.f, 40.f});
    bombPanel.setPosition({panelX, panelY});
    bombPanel.setFillColor(sf::Color(20, 24, 32, 210));
    bombPanel.setOutlineColor(sf::Color(225, 115, 55));
    bombPanel.setOutlineThickness(2.f);
    window->draw(bombPanel);

    drawPixelText(
        "G BOMBAS " + std::to_string(carriedExplosiveBombs),
        {panelX + 95.f, panelY + 20.f},
        2.2f,
        sf::Color(255, 210, 145));
}

void Level2Present::drawAmmoCounter(int ammo)
{
    sf::RectangleShape panel({
        GameConfig::Level1::AmmoPanelWidth,
        GameConfig::Level1::AmmoPanelHeight
    });
    panel.setPosition({GameConfig::Level1::AmmoPanelX, GameConfig::Level1::AmmoPanelY});
    panel.setFillColor(GameConfig::Level1::AmmoPanelColor);
    window->draw(panel);

    sf::RectangleShape bulletBody({
        GameConfig::Level1::AmmoIconBodyWidth,
        GameConfig::Level1::AmmoIconBodyHeight
    });
    bulletBody.setPosition({GameConfig::Level1::AmmoIconBodyX, GameConfig::Level1::AmmoIconBodyY});
    bulletBody.setFillColor(GameConfig::Level1::AmmoIconColor);
    window->draw(bulletBody);

    sf::CircleShape bulletTip(GameConfig::Level1::AmmoIconTipRadius);
    bulletTip.setOrigin({GameConfig::Level1::AmmoIconTipRadius, GameConfig::Level1::AmmoIconTipRadius});
    bulletTip.setPosition({GameConfig::Level1::AmmoIconTipX, GameConfig::Level1::AmmoIconTipY});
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
        const auto drawSeg = [&](bool enabled, const GameConfig::Rect& seg)
        {
            if (!enabled)
            {
                return;
            }
            sf::RectangleShape shape({seg.width, seg.height});
            shape.setPosition({position.x + seg.x, position.y + seg.y});
            shape.setFillColor(GameConfig::Level1::AmmoDigitColor);
            window->draw(shape);
        };
        drawSeg(segments[digit][0], GameConfig::Level1::AmmoSegmentTop);
        drawSeg(segments[digit][1], GameConfig::Level1::AmmoSegmentUpperRight);
        drawSeg(segments[digit][2], GameConfig::Level1::AmmoSegmentLowerRight);
        drawSeg(segments[digit][3], GameConfig::Level1::AmmoSegmentBottom);
        drawSeg(segments[digit][4], GameConfig::Level1::AmmoSegmentLowerLeft);
        drawSeg(segments[digit][5], GameConfig::Level1::AmmoSegmentUpperLeft);
        drawSeg(segments[digit][6], GameConfig::Level1::AmmoSegmentMiddle);
    };

    const int clamped = std::clamp(ammo, 0, 99);
    drawDigit(clamped / 10, {GameConfig::Level1::AmmoFirstDigitX, GameConfig::Level1::AmmoDigitY});
    drawDigit(clamped % 10, {GameConfig::Level1::AmmoSecondDigitX, GameConfig::Level1::AmmoDigitY});
}

void Level2Present::drawMaduroHud(const sf::Vector2u& windowSize)
{
    const float centerX = static_cast<float>(windowSize.x) * 0.5f;

    if (maduroBoss.isEscaping())
    {
        sf::RectangleShape banner({540.f, 62.f});
        banner.setOrigin({270.f, 31.f});
        banner.setPosition({centerX, 78.f});
        banner.setFillColor(sf::Color(20, 14, 18, 225));
        banner.setOutlineColor(sf::Color(255, 195, 65));
        banner.setOutlineThickness(3.f);
        window->draw(banner);

        drawPixelText(
            "MADURO LOGRO ESCAPAR",
            {centerX, 78.f},
            3.2f,
            sf::Color(255, 215, 95));
        return;
    }

    if (!maduroBoss.isEncounterActive())
    {
        return;
    }

    const float barWidth = 420.f;
    const sf::Vector2f barPos{centerX - barWidth * 0.5f, 44.f};

    drawPixelText(
        maduroBoss.getActiveShieldGuardCount() > 0
            ? "MADURO ESCUDO ACTIVO"
            : "MADURO EXPUESTO",
        {centerX, 24.f},
        2.6f,
        maduroBoss.getActiveShieldGuardCount() > 0
            ? sf::Color(145, 215, 255)
            : sf::Color(255, 115, 115));

    drawHealthBar(
        barPos,
        {barWidth, 22.f},
        maduroBoss.getHp(),
        maduroBoss.getMaxHp(),
        maduroBoss.getActiveShieldGuardCount() > 0
            ? sf::Color(90, 155, 235)
            : sf::Color(225, 55, 65));
}

void Level2Present::drawHud()
{
    const sf::Vector2u windowSize = window->getSize();

    drawHealthBar(
        {20.f, 20.f},
        {240.f, 22.f},
        player.getHp(),
        player.getMaxHp(),
        sf::Color(70, 210, 110));

    if (tank.isAlive())
    {
        drawPixelText("TANQUE", {140.f, 60.f}, 2.0f, sf::Color(255, 185, 95));
        drawHealthBar(
            {20.f, 70.f},
            {240.f, 16.f},
            tank.getHp(),
            tank.getMaxHp(),
            sf::Color(230, 95, 45));
    }
    if (extraTank.isAlive())
    {
        drawPixelText("TANQUE 2", {140.f, 98.f}, 2.0f, sf::Color(255, 185, 95));
        drawHealthBar(
            {20.f, 108.f},
            {240.f, 16.f},
            extraTank.getHp(),
            extraTank.getMaxHp(),
            sf::Color(230, 95, 45));
    }

    drawAmmoAndBombsHud(windowSize);
    drawMaduroHud(windowSize);
}

void Level2Present::drawPixelText(
    const std::string& text,
    const sf::Vector2f& center,
    float pixelSize,
    const sf::Color& color)
{
    auto getGlyph = [](char c) -> const char*
    {
        switch (static_cast<char>(std::toupper(static_cast<unsigned char>(c))))
        {
            case 'A': return "0111010001111111000110001";
            case 'B': return "1111010001111101000111110";
            case 'C': return "0111110000100001000001111";
            case 'D': return "1111010001100011000111110";
            case 'E': return "1111110000111101000011111";
            case 'G': return "0111110000101111000101110";
            case 'H': return "1000110001111111000110001";
            case 'I': return "1111100100001000010011111";
            case 'L': return "1000010000100001000011111";
            case 'M': return "1000111011101011000110001";
            case 'N': return "1000111001101011001110001";
            case 'O': return "0111010001100011000101110";
            case 'P': return "1111010001111101000010000";
            case 'Q': return "0111010001101011001001101";
            case 'R': return "1111010001111101010010011";
            case 'S': return "0111110000011100000111110";
            case 'T': return "1111100100001000010000100";
            case 'U': return "1000110001100011000101110";
            case 'V': return "1000110001100010101000100";
            case 'X': return "1000101010001000101010001";
            case '0': return "0111010011101011100101110";
            case '1': return "0010001100001000010001110";
            case '2': return "0111010001001100100011111";
            case '3': return "1111000001011100000111110";
            case '4': return "1001010010111110001000010";
            case '5': return "1111110000111100000111110";
            case '6': return "0111010000111101000101110";
            case '7': return "1111100001000100010000100";
            case '8': return "0111010001011101000101110";
            case '9': return "0111010001011110000101110";
            default:  return "0000000000000000000000000";
        }
    };

    const float charAdvance = 6.f * pixelSize;
    const float totalWidth =
        text.empty() ? 0.f : static_cast<float>(text.size()) * charAdvance - pixelSize;
    const float startX = center.x - totalWidth * 0.5f;
    const float startY = center.y - 2.5f * pixelSize;

    sf::RectangleShape px({pixelSize, pixelSize});
    px.setFillColor(color);

    for (std::size_t idx = 0; idx < text.size(); ++idx)
    {
        const char* bits = getGlyph(text[idx]);
        for (int row = 0; row < 5; ++row)
        {
            for (int col = 0; col < 5; ++col)
            {
                if (bits[row * 5 + col] == '1')
                {
                    px.setPosition({
                        startX + static_cast<float>(idx) * charAdvance +
                            static_cast<float>(col) * pixelSize,
                        startY + static_cast<float>(row) * pixelSize
                    });
                    window->draw(px);
                }
            }
        }
    }
}

void Level2Present::spawnEncounter(int, const LevelEncounter&)
{
}