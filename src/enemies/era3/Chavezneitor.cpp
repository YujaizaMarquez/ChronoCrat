#include "include/enemies/era3/Chavezneitor.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

Chavezneitor::Chavezneitor()
    : Enemy(GameConfig::Chavezneitor::DataPath, true)
{
    setMaxHp(GameConfig::Chavezneitor::MaxHealth);
    Entity::setHp(GameConfig::Chavezneitor::MaxHealth);
    setCombatStats(
        GameConfig::Chavezneitor::DetectionRange,
        GameConfig::Chavezneitor::Phase1MeleeRange,
        GameConfig::Chavezneitor::Phase1MeleeDamage,
        GameConfig::Chavezneitor::Phase1MeleeCooldown,
        GameConfig::Chavezneitor::ExperienceReward);
}

void Chavezneitor::setCollisionGeometry(
    const Designar::DynArray<sf::FloatRect>& projectileAreas,
    const sf::FloatRect& bounds)
{
    projectileCollisionAreas = &projectileAreas;
    worldBounds = bounds;
}

void Chavezneitor::setInvulnerable(bool value)
{
    invulnerable = value;
}

bool Chavezneitor::isInvulnerable() const
{
    return invulnerable;
}

bool Chavezneitor::isPhaseTwo() const
{
    return phaseTwoActive;
}

bool Chavezneitor::isExposed() const
{
    return exposed;
}

bool Chavezneitor::isSummoning() const
{
    return summoning;
}

bool Chavezneitor::consumeSummonRequest()
{
    const bool requested = pendingSummonRequest;
    pendingSummonRequest = false;
    return requested;
}

bool Chavezneitor::consumeOrbitalStrikeRequest()
{
    const bool requested = pendingOrbitalRequest;
    pendingOrbitalRequest = false;
    return requested;
}

bool Chavezneitor::consumePhaseTwoFlash()
{
    const bool triggered = pendingPhaseTwoFlash;
    pendingPhaseTwoFlash = false;
    return triggered;
}

void Chavezneitor::clearBullets()
{
    bullets.clear();
}

void Chavezneitor::setHp(int newHp)
{
    const int currentHp = getHp();
    if (newHp < currentHp)
    {
        if (invulnerable)
        {
            return;
        }

        int incomingDamage = currentHp - newHp;
        if (exposed)
        {
            incomingDamage = static_cast<int>(std::round(
                static_cast<float>(incomingDamage) *
                GameConfig::Chavezneitor::ExposedDamageMultiplier));
            exposedHitFlashTimer = 0.14f;
        }
        newHp = std::max(0, currentHp - incomingDamage);
    }

    Entity::setHp(newHp);

    if (!phaseTwoActive && getHp() > 0 && getHp() <= getMaxHp() / 2)
    {
        activatePhaseTwo();
    }
}

void Chavezneitor::activatePhaseTwo()
{
    phaseTwoActive = true;
    pendingPhaseTwoFlash = true;
    setCombatStats(
        GameConfig::Chavezneitor::DetectionRange,
        GameConfig::Chavezneitor::Phase2MeleeRange,
        GameConfig::Chavezneitor::Phase2MeleeDamage,
        GameConfig::Chavezneitor::Phase2MeleeCooldown,
        GameConfig::Chavezneitor::ExperienceReward);
}

bool Chavezneitor::shouldStartSummon() const
{
    if (summoning || getHp() <= 0 || getMaxHp() <= 0)
    {
        return false;
    }

    const float hpRatio =
        static_cast<float>(getHp()) / static_cast<float>(getMaxHp());
    if (!threshold75Triggered && hpRatio <= 0.75f)
    {
        return true;
    }
    if (!threshold50Triggered && hpRatio <= 0.50f)
    {
        return true;
    }
    if (!threshold25Triggered && hpRatio <= 0.25f)
    {
        return true;
    }

    return summonCooldownTimer <= 0.f;
}

float Chavezneitor::getCurrentMeleeRange() const
{
    return phaseTwoActive
        ? GameConfig::Chavezneitor::Phase2MeleeRange
        : GameConfig::Chavezneitor::Phase1MeleeRange;
}

int Chavezneitor::getCurrentMeleeDamage() const
{
    return phaseTwoActive
        ? GameConfig::Chavezneitor::Phase2MeleeDamage
        : GameConfig::Chavezneitor::Phase1MeleeDamage;
}

float Chavezneitor::getCurrentMeleeCooldown() const
{
    return phaseTwoActive
        ? GameConfig::Chavezneitor::Phase2MeleeCooldown
        : GameConfig::Chavezneitor::Phase1MeleeCooldown;
}

float Chavezneitor::getCurrentMeleeWindup() const
{
    return phaseTwoActive
        ? GameConfig::Chavezneitor::Phase2MeleeWindup
        : GameConfig::Chavezneitor::Phase1MeleeWindup;
}

float Chavezneitor::getCurrentSpeedMultiplier() const
{
    return phaseTwoActive
        ? GameConfig::Chavezneitor::Phase2SpeedMultiplier
        : 1.f;
}

bool Chavezneitor::isAlignedForBurst(const Player& player) const
{
    return std::abs(player.getPosition().y - getPosition().y) <=
           GameConfig::Chavezneitor::LaneTolerance;
}

void Chavezneitor::buildBehaviorTree()
{
    auto root = std::make_unique<Selector>();

    // 1. Muerte
    auto deathSeq = std::make_unique<Sequence>();
    deathSeq->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
        return ctx.enemy.getHp() <= 0;
    }));
    deathSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        summoning = false;
        exposed = false;
        meleeWindingUp = false;
        burstShotsRemaining = 0;
        return stepDeath(ctx.dt, ctx.player);
    }));

    // 2. Señal hacia arriba (invocación + ataque orbital + ventana Expuesto)
    auto summonSeq = std::make_unique<Sequence>();
    summonSeq->addChild(std::make_unique<ConditionNode>([this](BTContext& ctx) {
        return ctx.player.getHp() > 0 && (summoning || shouldStartSummon());
    }));
    summonSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepSummonSignal(ctx.dt, ctx.player);
    }));

    // 3. Golpe cuerpo a cuerpo con aviso y empuje
    auto meleeSeq = std::make_unique<Sequence>();
    meleeSeq->addChild(std::make_unique<ConditionNode>([this](BTContext& ctx) {
        return ctx.player.getHp() > 0 &&
               (meleeWindingUp ||
                (ctx.distanceToPlayer <= getCurrentMeleeRange() &&
                 attackTimer <= 0.f));
    }));
    meleeSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepBossMelee(ctx.dt, ctx.player);
    }));

    // 4. Ráfaga intensa de disparos
    auto burstSeq = std::make_unique<Sequence>();
    burstSeq->addChild(std::make_unique<ConditionNode>([this](BTContext& ctx) {
        return ctx.player.getHp() > 0 &&
               (burstShotsRemaining > 0 ||
                (burstCooldownTimer <= 0.f &&
                 ctx.distanceToPlayer <= GameConfig::Chavezneitor::RangedRange &&
                 isAlignedForBurst(ctx.player)));
    }));
    burstSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepBurstAttack(ctx.dt, ctx.player);
    }));

    // 5. Reposicionamiento / Persecución
    auto repositionSeq = std::make_unique<Sequence>();
    repositionSeq->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
        return ctx.player.getHp() > 0;
    }));
    repositionSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepReposition(ctx.dt, ctx.player);
    }));

    // 6. Reposo
    auto idleAction = std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepIdle(ctx.dt);
    });

    root->addChild(std::move(deathSeq));
    root->addChild(std::move(summonSeq));
    root->addChild(std::move(meleeSeq));
    root->addChild(std::move(burstSeq));
    root->addChild(std::move(repositionSeq));
    root->addChild(std::move(idleAction));

    behaviorTree = std::move(root);
}

void Chavezneitor::updateAdditionalSystems(float deltaTime, Player& player)
{
    phaseTwoPulseTimer += deltaTime;
    exposedHitFlashTimer = std::max(0.f, exposedHitFlashTimer - deltaTime);
    burstShotTimer = std::max(0.f, burstShotTimer - deltaTime);

    if (!summoning)
    {
        summonCooldownTimer = std::max(0.f, summonCooldownTimer - deltaTime);
    }
    if (burstShotsRemaining == 0)
    {
        burstCooldownTimer = std::max(0.f, burstCooldownTimer - deltaTime);
    }

    static const Designar::DynArray<sf::FloatRect> noCollisionAreas;
    const Designar::DynArray<sf::FloatRect>& areas =
        projectileCollisionAreas != nullptr
            ? *projectileCollisionAreas
            : noCollisionAreas;

    for (std::size_t index = 0; index < bullets.size();)
    {
        if (!bullets[index].update(
                deltaTime,
                player,
                areas,
                worldBounds,
                projectileHitCallback))
        {
            bullets.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }
}

NodeStatus Chavezneitor::stepSummonSignal(float deltaTime, const Player& player)
{
    setFacingRight(player.getPosition().x >= getPosition().x);
    move({0.f, 0.f}, deltaTime);

    if (!summoning)
    {
        const float hpRatio =
            static_cast<float>(getHp()) / static_cast<float>(std::max(1, getMaxHp()));
        if (hpRatio <= 0.75f) threshold75Triggered = true;
        if (hpRatio <= 0.50f) threshold50Triggered = true;
        if (hpRatio <= 0.25f) threshold25Triggered = true;

        summoning = true;
        exposed = true;
        meleeWindingUp = false;
        burstShotsRemaining = 0;
        summonTimer = GameConfig::Chavezneitor::SummonDuration;
        summonCooldownTimer = GameConfig::Chavezneitor::SummonCooldown;
        pendingSummonRequest = true;
        pendingOrbitalRequest = true;

        if (hasAnimationClip("summon"))
        {
            playAnimation("summon", true);
        }

         return NodeStatus::Running;
    }

    summonTimer -= deltaTime;
    if (summonTimer <= 0.f)
    {
        summoning = false;
        exposed = false;
        summonTimer = 0.f;
        return NodeStatus::Success;
    }

    return NodeStatus::Running;
}

NodeStatus Chavezneitor::stepBossMelee(float deltaTime, Player& player)
{
    const bool playerIsRight = player.getPosition().x >= getPosition().x;
    setFacingRight(playerIsRight);
    move({0.f, 0.f}, deltaTime);

    if (!meleeWindingUp)
    {
        meleeWindingUp = true;
        meleeWindupTimer = getCurrentMeleeWindup();
        burstShotsRemaining = 0;
        return NodeStatus::Running;
    }

    meleeWindupTimer -= deltaTime;
    if (meleeWindupTimer > 0.f)
    {
        return NodeStatus::Running;
    }

    meleeWindingUp = false;

    if (hasAnimationClip("attack"))
    {
        playAnimation("attack", true);
    }
    attackTimer = getCurrentMeleeCooldown();

    const sf::Vector2f diff = player.getPosition() - getPosition();
    const float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    if (dist <= getCurrentMeleeRange() * 1.25f)
    {
        player.setHp(player.getHp() - getCurrentMeleeDamage());
        const float knockDir = diff.x >= 0.f ? 1.f : -1.f;
        player.setPosition({
            player.getPosition().x + knockDir * GameConfig::Chavezneitor::MeleeKnockbackDistance,
            player.getPosition().y
        });
    }

    return NodeStatus::Success;
}

NodeStatus Chavezneitor::stepBurstAttack(float deltaTime, const Player& player)
{
    const bool playerIsRight = player.getPosition().x >= getPosition().x;
    setFacingRight(playerIsRight);
    move({0.f, 0.f}, deltaTime);

    if (burstShotsRemaining == 0)
    {
        burstShotsRemaining = phaseTwoActive
            ? GameConfig::Chavezneitor::Phase2BurstCount
            : GameConfig::Chavezneitor::Phase1BurstCount;
        burstShotTimer = 0.f;
    }

    if (burstShotTimer > 0.f)
    {
        return NodeStatus::Running;
    }

    const float direction = playerIsRight ? 1.f : -1.f;
    const float spreadY = phaseTwoActive
        ? static_cast<float>((burstShotsRemaining % 3) - 1) * 18.f
        : 0.f;

    bullets.append(Bullet(
        sf::Vector2f(
            getPosition().x + direction * GameConfig::Chavezneitor::MuzzleOffset,
            getPosition().y - GameConfig::Chavezneitor::MuzzleHeight + spreadY),
        direction,
        GameConfig::Chavezneitor::BulletSpeed,
        phaseTwoActive
            ? GameConfig::Chavezneitor::Phase2BulletDamage
            : GameConfig::Chavezneitor::Phase1BulletDamage,
        phaseTwoActive
            ? GameConfig::Chavezneitor::Phase2BulletColor
            : GameConfig::Chavezneitor::Phase1BulletColor));
    
    if (hasAnimationClip("fire"))
    {
        playAnimation("fire", true);
    }

    --burstShotsRemaining;
    if (burstShotsRemaining > 0)
    {
        burstShotTimer = phaseTwoActive
            ? GameConfig::Chavezneitor::Phase2BurstShotInterval
            : GameConfig::Chavezneitor::Phase1BurstShotInterval;
        return NodeStatus::Running;
    }

    burstCooldownTimer = phaseTwoActive
        ? GameConfig::Chavezneitor::Phase2BurstCooldown
        : GameConfig::Chavezneitor::Phase1BurstCooldown;
    return NodeStatus::Success;
}

NodeStatus Chavezneitor::stepReposition(float deltaTime, const Player& player)
{
    const sf::Vector2f diff = player.getPosition() - getPosition();
    setFacingRight(diff.x >= 0.f);
    const float scaledDt = deltaTime * getCurrentSpeedMultiplier();

    if (std::abs(diff.y) > GameConfig::Chavezneitor::LaneTolerance * 0.7f)
    {
        move({0.f, diff.y > 0.f ? 1.f : -1.f}, scaledDt);
        return NodeStatus::Running;
    }

    if (std::abs(diff.x) > GameConfig::Chavezneitor::RangedRange * 0.65f)
    {
        move({diff.x > 0.f ? 1.f : -1.f, 0.f}, scaledDt);
        return NodeStatus::Running;
    }

    // Mantiene presión avanzando levemente si la ráfaga está en enfriamiento
    if (burstCooldownTimer > 0.f && std::abs(diff.x) > getCurrentMeleeRange() * 0.9f)
    {
        move({diff.x > 0.f ? 0.65f : -0.65f, 0.f}, scaledDt);
        return NodeStatus::Running;
    }

    move({0.f, 0.f}, deltaTime);
    return NodeStatus::Running;
}

void Chavezneitor::draw(sf::RenderWindow& window)
{
    const sf::Vector2f pos = getPosition();

    // Aura roja sutil de Fase 2 (Sobrecarga)
    if (phaseTwoActive && getHp() > 0)
    {
        const float pulse = 0.5f + 0.5f * std::sin(phaseTwoPulseTimer * 10.f);
        const float radius = 64.f + pulse * 10.f;
        sf::CircleShape aura(radius);
        aura.setOrigin({radius, radius});
        aura.setScale({1.f, 0.35f});
        aura.setPosition(pos);
        aura.setFillColor(sf::Color(
            245,
            45,
            55,
            static_cast<std::uint8_t>(65.f + pulse * 45.f)));
        window.draw(aura);
    }

    // Señal vertical y aura ámbar cuando está invocando (Ventana táctica: EXPUESTO)
    if (summoning && getHp() > 0)
    {
        const float beamPulse = 0.5f + 0.5f * std::sin(phaseTwoPulseTimer * 18.f);
        sf::RectangleShape signalBeam({26.f + beamPulse * 10.f, 900.f});
        signalBeam.setOrigin({(26.f + beamPulse * 10.f) * 0.5f, 900.f});
        signalBeam.setPosition({pos.x, pos.y - 95.f});
        signalBeam.setFillColor(sf::Color(
            255,
            205,
            60,
            static_cast<std::uint8_t>(95.f + beamPulse * 70.f)));
        window.draw(signalBeam);

        const float ringRadius = 74.f;
        sf::CircleShape exposedRing(ringRadius);
        exposedRing.setOrigin({ringRadius, ringRadius});
        exposedRing.setPosition({pos.x, pos.y - 72.f});
        exposedRing.setFillColor(
            exposedHitFlashTimer > 0.f
                ? sf::Color(255, 255, 210, 115)
                : sf::Color(255, 195, 40, 40));
        exposedRing.setOutlineThickness(3.5f);
        exposedRing.setOutlineColor(sf::Color(255, 215, 70, 230));
        window.draw(exposedRing);
    }

    // Aviso breve antes del golpe cuerpo a cuerpo
    if (meleeWindingUp && getHp() > 0)
    {
        const float radius = getCurrentMeleeRange();
        sf::CircleShape windupCircle(radius);
        windupCircle.setOrigin({radius, radius});
        windupCircle.setScale({1.f, 0.36f});
        windupCircle.setPosition(pos);
        windupCircle.setFillColor(sf::Color(255, 65, 50, 55));
        windupCircle.setOutlineThickness(2.5f);
        windupCircle.setOutlineColor(sf::Color(255, 120, 75, 210));
        window.draw(windupCircle);
    }

    Enemy::draw(window);

    for (std::size_t index = 0; index < bullets.size(); ++index)
    {
        bullets[index].draw(window);
    }
}