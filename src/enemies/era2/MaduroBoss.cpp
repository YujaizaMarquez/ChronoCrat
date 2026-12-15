#include "include/enemies/era2/MaduroBoss.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <random>
#include <stdexcept>
#include <string>

namespace
{
constexpr char PrimaryMaduroSprite[] = "assets/level_maduro/maduro.png";
constexpr char FallbackMaduroSprite[] = "assets/level_maduro/guardias/disparando.png";

constexpr float BossVisualScale = 2.75f;
constexpr float ShieldDamageMultiplier = 0.45f;
constexpr float ShotInterval = 1.75f;
constexpr int ShotDamage = 10;
constexpr float CommandPulseDuration = 1.15f;
constexpr float ReinforcementCooldownSeconds = 8.5f;

constexpr float EscapeSmokePhaseDuration = 0.85f;
constexpr float EscapeTotalDuration = 3.1f;
constexpr float EscapeRunSpeedMap = 540.f;
}

MaduroBoss::MaduroBoss()
{
    setMaxHp(MaxHealth);
    Entity::setHp(MaxHealth);
    setCombatStats(1700.f, 90.f, 16, 1.2f, 120);
    setIsBoss(true);
    setFacingRight(false);
    visualScale = BossVisualScale;
    buildBehaviorTree();
}

void MaduroBoss::loadAssets(
    const sf::Vector2f& worldPosition,
    float worldScale,
    float worldMaxX)
{
    currentWorldScale = worldScale;
    escapeTargetX = worldMaxX + 120.f;
    setPosition(worldPosition);

    const std::string spritePath =
        std::filesystem::exists(PrimaryMaduroSprite)
            ? PrimaryMaduroSprite
            : FallbackMaduroSprite;

    sf::Image img;
    if (!img.loadFromFile(spritePath))
    {
        throw std::runtime_error(
            "No se pudo cargar el sprite de Maduro: " + spritePath);
    }
    if (spritePath == PrimaryMaduroSprite)
    {
        img.createMaskFromColor(sf::Color::Black);
    }
    if (!bossTexture.loadFromImage(img))
    {
        throw std::runtime_error("No se pudo crear la textura de Maduro");
    }

    bossTexture.setSmooth(false);
    const sf::Vector2u size = bossTexture.getSize();
    const int frameSize = std::max(1, static_cast<int>(size.y));
    const int frameCount = std::max(1, static_cast<int>(size.x) / frameSize);

    bossSprite.emplace(bossTexture);
    bossSprite->setTextureRect(sf::IntRect({0, 0}, {frameSize, frameSize}));
    bossSprite->setOrigin({
        static_cast<float>(frameSize) * 0.5f,
        static_cast<float>(frameSize)
    });
    bossSprite->setPosition(worldPosition);
    bossSprite->setScale({-visualScale, visualScale});

    bossAnimation.emplace(frameSize, frameSize);
    bossAnimation->attachSprite(*bossSprite);
    bossAnimation->addClip("maduro", 0, frameCount, 0.14f, true);
    bossAnimation->play("maduro");
}

void MaduroBoss::activateEncounter()
{
    encounterActive = true;
}

bool MaduroBoss::isEncounterActive() const
{
    return encounterActive;
}

void MaduroBoss::setActiveShieldGuardCount(std::size_t count)
{
    activeShieldGuards = count;
}

std::size_t MaduroBoss::getActiveShieldGuardCount() const
{
    return activeShieldGuards;
}

void MaduroBoss::setProjectileCallback(ProjectileCallback callback)
{
    onFireProjectile = std::move(callback);
}

bool MaduroBoss::consumeReinforcementRequest()
{
    if (!pendingReinforcementRequest)
    {
        return false;
    }
    pendingReinforcementRequest = false;
    return true;
}

bool MaduroBoss::isEscaping() const
{
    return escaping;
}

bool MaduroBoss::isEscapeFinished() const
{
    return escapeFinished;
}

bool MaduroBoss::shouldResolveWorldCollision() const
{
    return !escaping;
}

float MaduroBoss::getEscapeProgress() const
{
    return std::clamp(escapeTimer / EscapeTotalDuration, 0.f, 1.f);
}

void MaduroBoss::setHp(int newHp)
{
    if (escaping || escapeFinished)
    {
        return;
    }

    const int current = getHp();
    if (newHp >= current)
    {
        Entity::setHp(newHp);
        return;
    }

    // Mientras queden guardias en el anillo escudo, Maduro reduce el daño recibido
    const int rawDamage = current - newHp;
    const float multiplier =
        activeShieldGuards > 0 ? ShieldDamageMultiplier : 1.0f;
    const int finalDamage = std::max(
        2,
        static_cast<int>(std::round(static_cast<float>(rawDamage) * multiplier)));

    const int nextHp = std::max(0, current - finalDamage);
    Entity::setHp(nextHp);
    hitFlashTimer = 0.14f;

    if (nextHp == 0)
    {
        beginEscapeCinematic();
    }
}

void MaduroBoss::beginEscapeCinematic()
{
    escaping = true;
    escapeFinished = false;
    escapeTimer = 0.f;
    smokeSpawnTimer = 0.f;
    pendingReinforcementRequest = false;
    setFacingRight(true);
    spawnSmokeBurst(getPosition() + sf::Vector2f{0.f, -65.f}, 18);
}

void MaduroBoss::spawnSmokeBurst(const sf::Vector2f& center, int count)
{
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> angleDist(0.f, 6.283185f);
    std::uniform_real_distribution<float> speedDist(35.f, 140.f);
    std::uniform_real_distribution<float> radiusDist(18.f, 40.f);

    for (int i = 0; i < count; ++i)
    {
        const float angle = angleDist(rng);
        const float speed = speedDist(rng);
        escapeSmokes.push_back({
            center,
            {std::cos(angle) * speed, std::sin(angle) * speed * 0.55f - 28.f},
            0.f,
            1.15f,
            radiusDist(rng)
        });
    }
}

bool MaduroBoss::shouldCallReinforcements() const
{
    if (!encounterActive || escaping || reinforcementWavesCalled >= MaxReinforcementWaves)
    {
        return false;
    }

    const float hpRatio =
        static_cast<float>(getHp()) / static_cast<float>(std::max(1, getMaxHp()));

    if (!threshold65Called && hpRatio <= 0.65f)
    {
        return true;
    }
    if (!threshold30Called && hpRatio <= 0.30f)
    {
        return true;
    }
    return activeShieldGuards == 0 && reinforcementCooldown <= 0.f;
}

void MaduroBoss::buildBehaviorTree()
{
    auto root = std::make_unique<Selector>();

    // 1. Cinemática de huida cuando llega a 0 HP
    auto escapeSeq = std::make_unique<Sequence>();
    escapeSeq->addChild(std::make_unique<ConditionNode>(
        [this](BTContext&) { return escaping || escapeFinished; }));
    escapeSeq->addChild(std::make_unique<ActionNode>(
        [this](BTContext& ctx) { return stepEscapeCinematic(ctx.dt, ctx.player); }));
    root->addChild(std::move(escapeSeq));

    // 2. Llamar refuerzos para reconstruir el anillo escudo
    auto callSeq = std::make_unique<Sequence>();
    callSeq->addChild(std::make_unique<ConditionNode>(
        [this](BTContext&) { return shouldCallReinforcements(); }));
    callSeq->addChild(std::make_unique<ActionNode>(
        [this](BTContext& ctx)
        {
            return stepCallReinforcements(ctx.dt, ctx.player);
        }));
    root->addChild(std::move(callSeq));

    // 3. Disparar al jugador cuando el encuentro está activo
    auto fireSeq = std::make_unique<Sequence>();
    fireSeq->addChild(std::make_unique<ConditionNode>(
        [this](BTContext& ctx)
        {
            return encounterActive && !ctx.player.isDead() && shotTimer <= 0.f;
        }));
    fireSeq->addChild(std::make_unique<ActionNode>(
        [this](BTContext& ctx) { return stepFireShot(ctx.dt, ctx.player); }));
    root->addChild(std::move(fireSeq));

    // 4. Mantener posición de mando vigilando al jugador
    root->addChild(std::make_unique<ActionNode>(
        [this](BTContext& ctx) { return stepHoldCommand(ctx.dt, ctx.player); }));

    behaviorTree = std::move(root);
}

NodeStatus MaduroBoss::stepEscapeCinematic(float dt, Player& player)
{
    const float safeDt = std::max(0.f, dt);
    escapeTimer += safeDt;
    smokeSpawnTimer -= safeDt;

    if (!rewardGranted)
    {
        player.addExp(expReward);
        rewardGranted = true;
    }

    if (escapeTimer < EscapeSmokePhaseDuration)
    {
        if (smokeSpawnTimer <= 0.f)
        {
            spawnSmokeBurst(getPosition() + sf::Vector2f{0.f, -55.f}, 5);
            smokeSpawnTimer = 0.16f;
        }
    }
    else
    {
        setFacingRight(true);
        sf::Vector2f pos = getPosition();
        const float runStep = EscapeRunSpeedMap * currentWorldScale * safeDt;
        pos.x = std::min(escapeTargetX, pos.x + runStep);
        // Al final asciende ligeramente simulando extracción
        if (escapeTimer > EscapeTotalDuration * 0.62f)
        {
            pos.y -= 140.f * currentWorldScale * safeDt;
        }
        setPosition(pos);

        if (smokeSpawnTimer <= 0.f)
        {
            spawnSmokeBurst(pos + sf::Vector2f{-18.f, -40.f}, 3);
            smokeSpawnTimer = 0.10f;
        }
    }

    if (escapeTimer >= EscapeTotalDuration)
    {
        escapeFinished = true;
        dead = true;
        return NodeStatus::Success;
    }

    return NodeStatus::Running;
}

NodeStatus MaduroBoss::stepCallReinforcements(float, const Player& player)
{
    const float hpRatio =
        static_cast<float>(getHp()) / static_cast<float>(std::max(1, getMaxHp()));
    if (!threshold65Called && hpRatio <= 0.65f)
    {
        threshold65Called = true;
    }
    else if (!threshold30Called && hpRatio <= 0.30f)
    {
        threshold30Called = true;
    }

    ++reinforcementWavesCalled;
    pendingReinforcementRequest = true;
    reinforcementCooldown = ReinforcementCooldownSeconds;
    commandPulseTimer = CommandPulseDuration;
    setFacingRight(player.getPosition().x >= getPosition().x);
    return NodeStatus::Success;
}

NodeStatus MaduroBoss::stepFireShot(float, const Player& player)
{
    const bool facingRight = player.getPosition().x >= getPosition().x;
    setFacingRight(facingRight);

    if (onFireProjectile)
    {
        const sf::Vector2f pos = getPosition();
        const sf::Vector2f muzzle{
            pos.x + (facingRight ? 36.f : -36.f),
            pos.y - 84.f
        };
        onFireProjectile(muzzle, ShotDamage);
    }

    shotTimer = ShotInterval;
    return NodeStatus::Success;
}

NodeStatus MaduroBoss::stepHoldCommand(float, const Player& player)
{
    setFacingRight(player.getPosition().x >= getPosition().x);
    return NodeStatus::Success;
}

void MaduroBoss::updateAdditionalSystems(float dt, Player&)
{
    const float safeDt = std::max(0.f, dt);
    shotTimer = std::max(0.f, shotTimer - safeDt);
    hitFlashTimer = std::max(0.f, hitFlashTimer - safeDt);
    commandPulseTimer = std::max(0.f, commandPulseTimer - safeDt);
    if (encounterActive && activeShieldGuards == 0)
    {
        reinforcementCooldown = std::max(0.f, reinforcementCooldown - safeDt);
    }

    for (std::size_t i = 0; i < escapeSmokes.size();)
    {
        escapeSmokes[i].age += safeDt;
        escapeSmokes[i].position += escapeSmokes[i].velocity * safeDt;
        if (escapeSmokes[i].age >= escapeSmokes[i].lifetime)
        {
            escapeSmokes.erase(escapeSmokes.begin() + static_cast<std::ptrdiff_t>(i));
        }
        else
        {
            ++i;
        }
    }

    if (bossAnimation)
    {
        bossAnimation->update(safeDt);
    }

    if (bossSprite)
    {
        const float scaleX = isFacingRight() ? visualScale : -visualScale;
        bossSprite->setScale({scaleX, visualScale});
        bossSprite->setPosition(getPosition());

        std::uint8_t alpha = 255;
        if (escaping)
        {
            const float fade = std::clamp(
                (escapeTimer - EscapeTotalDuration * 0.65f) / (EscapeTotalDuration * 0.35f),
                0.f,
                1.f);
            alpha = static_cast<std::uint8_t>(255.f * (1.f - fade));
        }

        const sf::Color tint =
            hitFlashTimer > 0.f
                ? sf::Color(255, 145, 145, alpha)
                : sf::Color(255, 255, 255, alpha);
        bossSprite->setColor(tint);
    }
}

void MaduroBoss::draw(sf::RenderWindow& window)
{
    // Aura sutil de protección mientras el anillo de guardias está activo
    if (encounterActive && !escaping && activeShieldGuards > 0)
    {
        const float radius = 64.f;
        sf::CircleShape aura(radius);
        aura.setOrigin({radius, radius});
        aura.setScale({1.f, 0.42f});
        aura.setPosition(getPosition());
        aura.setFillColor(sf::Color(65, 145, 240, 38));
        aura.setOutlineColor(sf::Color(115, 200, 255, 155));
        aura.setOutlineThickness(2.5f);
        window.draw(aura);
    }

    if (bossSprite && !escapeFinished)
    {
        window.draw(*bossSprite);
    }
}

void MaduroBoss::drawEffects(sf::RenderWindow& window, float worldScale) const
{
    // Onda de llamada de refuerzos
    if (commandPulseTimer > 0.f)
    {
        const float progress =
            1.f - std::clamp(commandPulseTimer / CommandPulseDuration, 0.f, 1.f);
        const float radius = (30.f + progress * 200.f) * worldScale;
        const std::uint8_t alpha = static_cast<std::uint8_t>((1.f - progress) * 225.f);

        sf::CircleShape ring(radius);
        ring.setOrigin({radius, radius});
        ring.setScale({1.f, 0.46f});
        ring.setPosition(getPosition());
        ring.setFillColor(sf::Color(220, 45, 65, alpha / 4));
        ring.setOutlineColor(sf::Color(255, 200, 70, alpha));
        ring.setOutlineThickness(4.f * worldScale);
        window.draw(ring);
    }

    // Humo de la cinemática de huida
    for (const EscapeSmoke& puff : escapeSmokes)
    {
        const float progress = std::clamp(puff.age / puff.lifetime, 0.f, 1.f);
        const float radius = puff.baseRadius * (0.8f + progress * 1.1f);
        const std::uint8_t alpha = static_cast<std::uint8_t>((1.f - progress) * 185.f);

        sf::CircleShape circle(radius);
        circle.setOrigin({radius, radius});
        circle.setPosition(puff.position);
        circle.setFillColor(sf::Color(210, 215, 220, alpha));
        window.draw(circle);
    }
}