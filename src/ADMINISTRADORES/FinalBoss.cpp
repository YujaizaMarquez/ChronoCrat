#include "FinalBoss.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace
{
constexpr float Pi = 3.14159265f;

float distancePointToSegment(
    const sf::Vector2f& p,
    const sf::Vector2f& a,
    const sf::Vector2f& b)
{
    const sf::Vector2f ab = b - a;
    const float lenSq = ab.x * ab.x + ab.y * ab.y;
    if (lenSq <= 0.0001f)
    {
        const sf::Vector2f diff = p - a;
        return std::sqrt(diff.x * diff.x + diff.y * diff.y);
    }

    const sf::Vector2f ap = p - a;
    const float t = std::clamp((ap.x * ab.x + ap.y * ab.y) / lenSq, 0.f, 1.f);
    const sf::Vector2f closest = a + ab * t;
    const sf::Vector2f diff = p - closest;
    return std::sqrt(diff.x * diff.x + diff.y * diff.y);
}
}

FinalBoss::FinalBoss()
    : Enemy(GameConfig::FinalBoss::DataPath, true)
{
    setMaxHp(GameConfig::FinalBoss::MaxHealth);
    Entity::setHp(GameConfig::FinalBoss::MaxHealth);
    setCombatStats(
        GameConfig::FinalBoss::DetectionRange,
        110.f,
        20,
        1.2f,
        GameConfig::FinalBoss::ExperienceReward);
}

void FinalBoss::setArenaBounds(const sf::FloatRect& bounds)
{
    arenaBounds = bounds;
}

void FinalBoss::setInvulnerable(bool value)
{
    invulnerable = value;
}

bool FinalBoss::isInvulnerable() const
{
    return invulnerable;
}

int FinalBoss::getShieldHp() const
{
    return shieldHp;
}

int FinalBoss::getMaxShieldHp() const
{
    return GameConfig::FinalBoss::MaxShieldHealth;
}

int FinalBoss::getPhase() const
{
    return phase;
}

bool FinalBoss::isStunned() const
{
    return stunTimer > 0.f;
}

bool FinalBoss::isTeleporting() const
{
    return teleporting;
}

bool FinalBoss::consumePortalRequest()
{
    const bool requested = pendingPortalRequest;
    pendingPortalRequest = false;
    return requested;
}

bool FinalBoss::consumePhaseFlash()
{
    const bool triggered = pendingPhaseFlash;
    pendingPhaseFlash = false;
    return triggered;
}

bool FinalBoss::consumeShieldBreakFlash()
{
    const bool triggered = pendingShieldBreakFlash;
    pendingShieldBreakFlash = false;
    return triggered;
}

void FinalBoss::clearAttacks()
{
    orbs.clear();
    beams.clear();
    teleporting = false;
}

void FinalBoss::damageShield(int amount)
{
    if (amount <= 0 || shieldHp <= 0 || invulnerable || getHp() <= 0)
    {
        return;
    }

    shieldHp = std::max(0, shieldHp - amount);
    hitFlashTimer = 0.12f;
    if (shieldHp == 0)
    {
        onShieldBroken();
    }
}

void FinalBoss::onShieldBroken()
{
    stunTimer = GameConfig::FinalBoss::StunDuration;
    teleporting = false;
    beams.clear();
    pendingShieldBreakFlash = true;
}

void FinalBoss::enterPhase(int nextPhase)
{
    phase = nextPhase;
    shieldHp = GameConfig::FinalBoss::MaxShieldHealth;
    stunTimer = 0.f;
    teleporting = false;
    pendingPhaseFlash = true;
    pendingPortalRequest = true;
    portalCooldownTimer = GameConfig::FinalBoss::PortalCooldown;
    teleportCooldownTimer = 1.4f;
}

void FinalBoss::setHp(int newHp)
{
    const int currentHp = getHp();
    if (newHp < currentHp)
    {
        if (invulnerable || teleporting)
        {
            return;
        }

        int incomingDamage = currentHp - newHp;
        if (shieldHp > 0)
        {
            damageShield(incomingDamage);
            return;
        }

        if (stunTimer > 0.f)
        {
            incomingDamage = static_cast<int>(std::round(
                static_cast<float>(incomingDamage) *
                GameConfig::FinalBoss::StunDamageMultiplier));
            hitFlashTimer = 0.14f;
        }

        newHp = std::max(0, currentHp - incomingDamage);
    }

    Entity::setHp(newHp);

    if (getHp() > 0 && getMaxHp() > 0)
    {
        const float ratio =
            static_cast<float>(getHp()) / static_cast<float>(getMaxHp());
        if (phase < 2 && ratio <= 0.66f)
        {
            enterPhase(2);
        }
        else if (phase < 3 && ratio <= 0.33f)
        {
            enterPhase(3);
        }
    }
}

sf::Color FinalBoss::getPhaseColor() const
{
    if (phase == 1)
    {
        return sf::Color(245, 175, 55);
    }
    if (phase == 2)
    {
        return sf::Color(70, 230, 125);
    }
    return sf::Color(235, 65, 155);
}

float FinalBoss::getTeleportCooldown() const
{
    if (phase == 1) return GameConfig::FinalBoss::Phase1TeleportCooldown;
    if (phase == 2) return GameConfig::FinalBoss::Phase2TeleportCooldown;
    return GameConfig::FinalBoss::Phase3TeleportCooldown;
}

float FinalBoss::getOrbCooldown() const
{
    if (phase == 1) return GameConfig::FinalBoss::Phase1OrbCooldown;
    if (phase == 2) return GameConfig::FinalBoss::Phase2OrbCooldown;
    return GameConfig::FinalBoss::Phase3OrbCooldown;
}

float FinalBoss::getBeamCooldown() const
{
    if (phase == 1) return GameConfig::FinalBoss::Phase1BeamCooldown;
    if (phase == 2) return GameConfig::FinalBoss::Phase2BeamCooldown;
    return GameConfig::FinalBoss::Phase3BeamCooldown;
}

void FinalBoss::buildBehaviorTree()
{
    auto root = std::make_unique<Selector>();

    // 1. Muerte
    auto deathSeq = std::make_unique<Sequence>();
    deathSeq->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
        return ctx.enemy.getHp() <= 0;
    }));
    deathSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        teleporting = false;
        stunTimer = 0.f;
        return stepDeath(ctx.dt, ctx.player);
    }));

    // 2. Aturdido tras ruptura de escudo
    auto stunSeq = std::make_unique<Sequence>();
    stunSeq->addChild(std::make_unique<ConditionNode>([this](BTContext&) {
        return stunTimer > 0.f;
    }));
    stunSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepStunned(ctx.dt);
    }));

    // 3. Teletransporte (por cooldown o evasión cercana)
    auto teleportSeq = std::make_unique<Sequence>();
    teleportSeq->addChild(std::make_unique<ConditionNode>([this](BTContext& ctx) {
        return ctx.player.getHp() > 0 &&
               (teleporting ||
                teleportCooldownTimer <= 0.f ||
                (ctx.distanceToPlayer <= GameConfig::FinalBoss::EmergencyTeleportRange &&
                 teleportCooldownTimer <= getTeleportCooldown() * 0.45f));
    }));
    teleportSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepTeleport(ctx.dt, ctx.player);
    }));

    // 4. Rayos telegrafiados
    auto beamSeq = std::make_unique<Sequence>();
    beamSeq->addChild(std::make_unique<ConditionNode>([this](BTContext& ctx) {
        return ctx.player.getHp() > 0 && beamCooldownTimer <= 0.f;
    }));
    beamSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepBeamCast(ctx.dt, ctx.player);
    }));

    // 5. Abanico de bolas de energía
    auto orbSeq = std::make_unique<Sequence>();
    orbSeq->addChild(std::make_unique<ConditionNode>([this](BTContext& ctx) {
        return ctx.player.getHp() > 0 && orbCooldownTimer <= 0.f;
    }));
    orbSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepOrbVolley(ctx.dt, ctx.player);
    }));

    // 6. Reposicionamiento táctico
    auto hoverSeq = std::make_unique<Sequence>();
    hoverSeq->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
        return ctx.player.getHp() > 0;
    }));
    hoverSeq->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepHover(ctx.dt, ctx.player);
    }));

    auto idleAction = std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepIdle(ctx.dt);
    });

    root->addChild(std::move(deathSeq));
    root->addChild(std::move(stunSeq));
    root->addChild(std::move(teleportSeq));
    root->addChild(std::move(beamSeq));
    root->addChild(std::move(orbSeq));
    root->addChild(std::move(hoverSeq));
    root->addChild(std::move(idleAction));

    behaviorTree = std::move(root);
}

void FinalBoss::updateAdditionalSystems(float deltaTime, Player& player)
{
    visualTimer += deltaTime;
    hitFlashTimer = std::max(0.f, hitFlashTimer - deltaTime);
    teleportBurstTimer = std::max(0.f, teleportBurstTimer - deltaTime);

    if (stunTimer > 0.f)
    {
        stunTimer = std::max(0.f, stunTimer - deltaTime);
    }
    else if (!invulnerable && getHp() > 0)
    {
        teleportCooldownTimer = std::max(0.f, teleportCooldownTimer - deltaTime);
        orbCooldownTimer = std::max(0.f, orbCooldownTimer - deltaTime);
        beamCooldownTimer = std::max(0.f, beamCooldownTimer - deltaTime);
        portalCooldownTimer = std::max(0.f, portalCooldownTimer - deltaTime);

        if (portalCooldownTimer <= 0.f)
        {
            pendingPortalRequest = true;
            portalCooldownTimer = GameConfig::FinalBoss::PortalCooldown;
        }
    }

    updateOrbs(deltaTime, player);
    updateBeams(deltaTime, player);
}

void FinalBoss::updateOrbs(float deltaTime, Player& player)
{
    const sf::Vector2f playerCenter{
        player.getPosition().x,
        player.getPosition().y - 54.f
    };

    for (std::size_t i = 0; i < orbs.size();)
    {
        EnergyOrb& orb = orbs[i];
        orb.position += orb.velocity * deltaTime;
        orb.remainingLifetime -= deltaTime;

        const sf::Vector2f diff = orb.position - playerCenter;
        const float hitDist = orb.radius + 26.f;
        const bool hitPlayer =
            player.getHp() > 0 &&
            (diff.x * diff.x + diff.y * diff.y) <= hitDist * hitDist;

        const bool outOfBounds =
            orb.position.x < arenaBounds.position.x - 160.f ||
            orb.position.x > arenaBounds.position.x + arenaBounds.size.x + 160.f ||
            orb.position.y < arenaBounds.position.y - 360.f ||
            orb.position.y > arenaBounds.position.y + arenaBounds.size.y + 160.f;

        if (hitPlayer)
        {
            player.setHp(player.getHp() - orb.damage);
            orbs.remove_pos(i);
        }
        else if (orb.remainingLifetime <= 0.f || outOfBounds)
        {
            orbs.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }
}

void FinalBoss::updateBeams(float deltaTime, Player& player)
{
    const sf::Vector2f playerCenter{
        player.getPosition().x,
        player.getPosition().y - 52.f
    };

    for (std::size_t i = 0; i < beams.size();)
    {
        LightningBeam& beam = beams[i];
        beam.timer += deltaTime;

        if (beam.timer >= beam.warningDuration && !beam.hitPlayer && player.getHp() > 0)
        {
            const float dist =
                distancePointToSegment(playerCenter, beam.start, beam.end);
            if (dist <= GameConfig::FinalBoss::BeamHalfWidth + 18.f)
            {
                player.takeHazardDamage(beam.damage);
                beam.hitPlayer = true;
            }
        }

        if (beam.timer >= beam.warningDuration + beam.activeDuration)
        {
            beams.remove_pos(i);
        }
        else
        {
            ++i;
        }
    }
}

void FinalBoss::spawnOrbFan(const Player& player)
{
    const int count = phase == 1
        ? GameConfig::FinalBoss::Phase1OrbCount
        : (phase == 2
               ? GameConfig::FinalBoss::Phase2OrbCount
               : GameConfig::FinalBoss::Phase3OrbCount);
    const int damage = phase == 1
        ? GameConfig::FinalBoss::Phase1OrbDamage
        : (phase == 2
               ? GameConfig::FinalBoss::Phase2OrbDamage
               : GameConfig::FinalBoss::Phase3OrbDamage);

    const sf::Vector2f origin{getPosition().x, getPosition().y - 68.f};
    const sf::Vector2f target{player.getPosition().x, player.getPosition().y - 52.f};
    const sf::Vector2f toPlayer = target - origin;
    const float baseAngle = std::atan2(toPlayer.y, toPlayer.x);
    const float totalSpread = phase == 1 ? 0.42f : (phase == 2 ? 0.72f : 1.05f);
    const sf::Color color = getPhaseColor();

    for (int i = 0; i < count; ++i)
    {
        const float factor = count == 1
            ? 0.f
            : (static_cast<float>(i) / static_cast<float>(count - 1)) - 0.5f;
        const float angle = baseAngle + factor * totalSpread;
        const float speed = GameConfig::FinalBoss::OrbSpeed * (phase == 3 ? 1.15f : 1.f);

        orbs.append(EnergyOrb{
            origin,
            {std::cos(angle) * speed, std::sin(angle) * speed},
            GameConfig::FinalBoss::OrbRadius,
            GameConfig::FinalBoss::OrbLifetime,
            damage,
            color
        });
    }
}

void FinalBoss::spawnBeamAttack(const Player& player)
{
    const float leftX = arenaBounds.position.x;
    const float rightX = arenaBounds.position.x + arenaBounds.size.x;
    const float minY = arenaBounds.position.y;
    const float maxY = arenaBounds.position.y + arenaBounds.size.y;
    const float playerY = std::clamp(player.getPosition().y - 46.f, minY - 40.f, maxY);

    const int damage = phase == 1
        ? GameConfig::FinalBoss::Phase1BeamDamage
        : (phase == 2
               ? GameConfig::FinalBoss::Phase2BeamDamage
               : GameConfig::FinalBoss::Phase3BeamDamage);
    const sf::Color color = phase == 3
        ? sf::Color(255, 70, 145)
        : sf::Color(80, 235, 255);

    // Rayo horizontal fijado a la altura del jugador
    beams.append(LightningBeam{
        {leftX, playerY},
        {rightX, playerY},
        0.f,
        GameConfig::FinalBoss::BeamWarningDuration,
        GameConfig::FinalBoss::BeamActiveDuration,
        damage,
        false,
        color
    });

    if (phase == 2)
    {
        const float secondY = (playerY > (minY + maxY) * 0.5f)
            ? minY + 12.f
            : maxY - 24.f;
        beams.append(LightningBeam{
            {leftX, secondY},
            {rightX, secondY},
            -0.25f,
            GameConfig::FinalBoss::BeamWarningDuration,
            GameConfig::FinalBoss::BeamActiveDuration,
            damage,
            false,
            sf::Color(95, 245, 160)
        });
    }
    else if (phase >= 3)
    {
        // En Fase 3 cruza un segundo rayo diagonal por la posición del jugador
        const float pX = std::clamp(player.getPosition().x, leftX + 120.f, rightX - 120.f);
        beams.append(LightningBeam{
            {pX - 360.f, minY - 120.f},
            {pX + 360.f, maxY + 30.f},
            -0.15f,
            GameConfig::FinalBoss::BeamWarningDuration,
            GameConfig::FinalBoss::BeamActiveDuration,
            damage,
            false,
            sf::Color(255, 200, 75)
        });
    }
}

NodeStatus FinalBoss::stepStunned(float deltaTime)
{
    move({0.f, 0.f}, deltaTime);
    return NodeStatus::Running;
}

NodeStatus FinalBoss::stepTeleport(float deltaTime, const Player& player)
{
    move({0.f, 0.f}, deltaTime);

    if (!teleporting)
    {
        teleporting = true;
        teleportTimer = GameConfig::FinalBoss::TeleportTelegraphDuration;

        const float minX = arenaBounds.position.x + 95.f;
        const float maxX = arenaBounds.position.x + arenaBounds.size.x - 95.f;
        const float centerX = (minX + maxX) * 0.5f;
        const bool moveRight = player.getPosition().x < centerX;

        const float offsetX = std::sin(visualTimer * 5.3f) * 140.f;
        const float targetX = moveRight
            ? std::clamp(maxX - 180.f + offsetX, centerX + 90.f, maxX)
            : std::clamp(minX + 180.f + offsetX, minX, centerX - 90.f);

        const float minY = arenaBounds.position.y + 18.f;
        const float maxY = arenaBounds.position.y + arenaBounds.size.y - 18.f;
        const float lanePhase = 0.5f + 0.5f * std::cos(visualTimer * 3.7f);
        const float targetY = minY + (maxY - minY) * lanePhase;

        teleportTarget = {targetX, targetY};
        return NodeStatus::Running;
    }

    teleportTimer -= deltaTime;
    if (teleportTimer > 0.f)
    {
        return NodeStatus::Running;
    }

    setPosition(teleportTarget);
    setFacingRight(player.getPosition().x >= teleportTarget.x);
    teleporting = false;
    teleportBurstTimer = 0.28f;
    teleportCooldownTimer = getTeleportCooldown();
    return NodeStatus::Success;
}

NodeStatus FinalBoss::stepBeamCast(float deltaTime, const Player& player)
{
    setFacingRight(player.getPosition().x >= getPosition().x);
    move({0.f, 0.f}, deltaTime);
    spawnBeamAttack(player);
    beamCooldownTimer = getBeamCooldown();
    return NodeStatus::Success;
}

NodeStatus FinalBoss::stepOrbVolley(float deltaTime, const Player& player)
{
    setFacingRight(player.getPosition().x >= getPosition().x);
    move({0.f, 0.f}, deltaTime);
    spawnOrbFan(player);
    orbCooldownTimer = getOrbCooldown();
    return NodeStatus::Success;
}

NodeStatus FinalBoss::stepHover(float deltaTime, const Player& player)
{
    const sf::Vector2f diff = player.getPosition() - getPosition();
    setFacingRight(diff.x >= 0.f);

    const float desiredXDist = 520.f;
    sf::Vector2f dir{0.f, 0.f};

    if (std::abs(diff.x) < desiredXDist - 90.f)
    {
        dir.x = diff.x >= 0.f ? -0.8f : 0.8f;
    }
    else if (std::abs(diff.x) > desiredXDist + 140.f)
    {
        dir.x = diff.x >= 0.f ? 0.8f : -0.8f;
    }

    if (std::abs(diff.y) > 28.f)
    {
        dir.y = diff.y > 0.f ? 0.9f : -0.9f;
    }

    move(dir, deltaTime * (phase == 3 ? 1.25f : 1.f));
    return NodeStatus::Running;
}

void FinalBoss::draw(sf::RenderWindow& window)
{
    drawBeams(window);

    const sf::Vector2f pos = getPosition();
    const sf::Color phaseColor = getPhaseColor();

    // Marcador violeta de destino durante el teletransporte
    if (teleporting && getHp() > 0)
    {
        const float progress = 1.f -
            std::clamp(
                teleportTimer / GameConfig::FinalBoss::TeleportTelegraphDuration,
                0.f,
                1.f);
        const float ringRadius = 86.f - progress * 34.f;
        sf::CircleShape ring(ringRadius);
        ring.setOrigin({ringRadius, ringRadius});
        ring.setScale({1.f, 0.42f});
        ring.setPosition(teleportTarget);
        ring.setFillColor(sf::Color(165, 70, 255, 75));
        ring.setOutlineThickness(3.5f);
        ring.setOutlineColor(sf::Color(225, 165, 255, 235));
        window.draw(ring);

        sf::RectangleShape pillar({24.f * progress + 8.f, 220.f});
        pillar.setOrigin({(24.f * progress + 8.f) * 0.5f, 220.f});
        pillar.setPosition(teleportTarget);
        pillar.setFillColor(sf::Color(195, 110, 255, 120));
        window.draw(pillar);
    }
    else
    {
        // Aura de fase bajo el jefe
        if (getHp() > 0)
        {
            const float pulse = 0.5f + 0.5f * std::sin(visualTimer * 7.f);
            const float r = 68.f + pulse * 10.f;
            sf::CircleShape aura(r);
            aura.setOrigin({r, r});
            aura.setScale({1.f, 0.36f});
            aura.setPosition(pos);
            aura.setFillColor(sf::Color(
                phaseColor.r,
                phaseColor.g,
                phaseColor.b,
                static_cast<std::uint8_t>(65.f + pulse * 45.f)));
            window.draw(aura);
        }

        Enemy::draw(window);

        // Domo del Escudo Temporal
        if (shieldHp > 0 && getHp() > 0)
        {
            const float shieldRatio =
                static_cast<float>(shieldHp) /
                static_cast<float>(GameConfig::FinalBoss::MaxShieldHealth);
            const float domeR = 88.f;
            sf::CircleShape dome(domeR);
            dome.setOrigin({domeR, domeR});
            dome.setPosition({pos.x, pos.y - 78.f});
            dome.setFillColor(
                hitFlashTimer > 0.f
                    ? sf::Color(215, 250, 255, 115)
                    : sf::Color(
                          60,
                          215,
                          255,
                          static_cast<std::uint8_t>(38.f + shieldRatio * 42.f)));
            dome.setOutlineThickness(3.5f);
            dome.setOutlineColor(sf::Color(125, 240, 255, 230));
            window.draw(dome);
        }
        else if (stunTimer > 0.f && getHp() > 0)
        {
            // Anillo ámbar de vulnerabilidad cuando el escudo está roto
            const float pulse = 0.5f + 0.5f * std::sin(visualTimer * 18.f);
            const float stunR = 78.f;
            sf::CircleShape stunRing(stunR);
            stunRing.setOrigin({stunR, stunR});
            stunRing.setPosition({pos.x, pos.y - 78.f});
            stunRing.setFillColor(
                hitFlashTimer > 0.f
                    ? sf::Color(255, 255, 200, 110)
                    : sf::Color(255, 195, 50, static_cast<std::uint8_t>(35.f + pulse * 40.f)));
            stunRing.setOutlineThickness(3.5f);
            stunRing.setOutlineColor(sf::Color(255, 225, 80, 235));
            window.draw(stunRing);
        }
    }

    if (teleportBurstTimer > 0.f)
    {
        const float t = 1.f - (teleportBurstTimer / 0.28f);
        const float r = 40.f + t * 80.f;
        const auto alpha = static_cast<std::uint8_t>((1.f - t) * 190.f);
        sf::CircleShape burst(r);
        burst.setOrigin({r, r});
        burst.setPosition({pos.x, pos.y - 68.f});
        burst.setFillColor(sf::Color::Transparent);
        burst.setOutlineThickness(4.f);
        burst.setOutlineColor(sf::Color(215, 145, 255, alpha));
        window.draw(burst);
    }

    drawOrbs(window);
}

void FinalBoss::drawBeams(sf::RenderWindow& window) const
{
    for (std::size_t i = 0; i < beams.size(); ++i)
    {
        const LightningBeam& beam = beams[i];
        if (beam.timer < 0.f)
        {
            continue;
        }

        const sf::Vector2f diff = beam.end - beam.start;
        const float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        const float angleDeg = std::atan2(diff.y, diff.x) * 180.f / Pi;

        if (beam.timer < beam.warningDuration)
        {
            const float blink = 0.5f + 0.5f * std::sin(beam.timer * 34.f);
            sf::RectangleShape warn({length, 5.f + blink * 4.f});
            warn.setOrigin({0.f, (5.f + blink * 4.f) * 0.5f});
            warn.setPosition(beam.start);
            warn.setRotation(sf::degrees(angleDeg));
            warn.setFillColor(sf::Color(
                beam.color.r,
                beam.color.g,
                beam.color.b,
                static_cast<std::uint8_t>(95.f + blink * 120.f)));
            window.draw(warn);
        }
        else
        {
            const float activeProgress = std::clamp(
                (beam.timer - beam.warningDuration) / beam.activeDuration,
                0.f,
                1.f);
            const auto alpha =
                static_cast<std::uint8_t>((1.f - activeProgress) * 240.f);
            const float outerH =
                GameConfig::FinalBoss::BeamHalfWidth * 2.f * (1.f - 0.35f * activeProgress);

            sf::RectangleShape outer({length, outerH});
            outer.setOrigin({0.f, outerH * 0.5f});
            outer.setPosition(beam.start);
            outer.setRotation(sf::degrees(angleDeg));
            outer.setFillColor(sf::Color(beam.color.r, beam.color.g, beam.color.b, alpha));
            window.draw(outer);

            // Rayo zigzagueante central
            constexpr int segments = 12;
            const sf::Vector2f perp{-diff.y / std::max(1.f, length), diff.x / std::max(1.f, length)};
            sf::Vector2f prev = beam.start;
            for (int s = 1; s <= segments; ++s)
            {
                const float frac = static_cast<float>(s) / static_cast<float>(segments);
                const float jitter = (s == segments)
                    ? 0.f
                    : std::sin(visualTimer * 48.f + static_cast<float>(s) * 2.3f) * 16.f;
                const sf::Vector2f next = beam.start + diff * frac + perp * jitter;
                const sf::Vector2f segVec = next - prev;
                const float segLen = std::sqrt(segVec.x * segVec.x + segVec.y * segVec.y);
                const float segAng = std::atan2(segVec.y, segVec.x) * 180.f / Pi;

                sf::RectangleShape bolt({segLen + 2.f, 7.f});
                bolt.setOrigin({0.f, 3.5f});
                bolt.setPosition(prev);
                bolt.setRotation(sf::degrees(segAng));
                bolt.setFillColor(sf::Color(245, 252, 255, alpha));
                window.draw(bolt);

                prev = next;
            }
        }
    }
}

void FinalBoss::drawOrbs(sf::RenderWindow& window) const
{
    for (std::size_t i = 0; i < orbs.size(); ++i)
    {
        const EnergyOrb& orb = orbs[i];
        const float pulse = 0.88f + 0.16f * std::sin(visualTimer * 16.f + static_cast<float>(i));

        sf::CircleShape glow(orb.radius * 1.45f * pulse);
        glow.setOrigin({orb.radius * 1.45f * pulse, orb.radius * 1.45f * pulse});
        glow.setPosition(orb.position);
        glow.setFillColor(sf::Color(orb.color.r, orb.color.g, orb.color.b, 85));
        window.draw(glow);

        sf::CircleShape body(orb.radius);
        body.setOrigin({orb.radius, orb.radius});
        body.setPosition(orb.position);
        body.setFillColor(orb.color);
        body.setOutlineThickness(2.f);
        body.setOutlineColor(sf::Color(255, 255, 255, 220));
        window.draw(body);

        sf::CircleShape core(orb.radius * 0.45f);
        core.setOrigin({orb.radius * 0.45f, orb.radius * 0.45f});
        core.setPosition(orb.position);
        core.setFillColor(sf::Color(255, 252, 240));
        window.draw(core);
    }
}