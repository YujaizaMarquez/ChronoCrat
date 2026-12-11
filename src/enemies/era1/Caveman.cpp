#include "include/enemies/era1/Caveman.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>

Caveman::Caveman(Variant variant)
    : Enemy(
          variant == Variant::Melee
              ? GameConfig::PastLevel2::MeleeDataPath
              : GameConfig::PastLevel2::SpearDataPath),
      variant(variant)
{
    if (variant == Variant::Melee)
    {
        setCombatStats(
            GameConfig::PastLevel2::MeleeDetectionRange,
            GameConfig::PastLevel2::MeleeAttackRange,
            GameConfig::PastLevel2::MeleeAttackDamage,
            GameConfig::PastLevel2::MeleeAttackCooldown,
            GameConfig::PastLevel2::MeleeExperienceReward);
    }
    else
    {
        setCombatStats(
            GameConfig::PastLevel2::SpearDetectionRange,
            GameConfig::PastLevel2::SpearMinimumDistance,
            GameConfig::PastLevel2::SpearAttackDamage,
            GameConfig::PastLevel2::SpearAttackCooldown,
            GameConfig::PastLevel2::SpearExperienceReward);
    }
}

void Caveman::setCollisionGeometry(
    const Designar::DynArray<sf::FloatRect>& areas,
    const sf::FloatRect& bounds)
{
    collisionAreas = &areas;
    worldBounds = bounds;
}

void Caveman::buildBehaviorTree()
{
    auto root = std::make_unique<Selector>();

    auto deathSequence = std::make_unique<Sequence>();
    deathSequence->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
        return ctx.enemy.getHp() <= 0;
    }));
    deathSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepDeath(ctx.dt, ctx.player);
    }));
    root->addChild(std::move(deathSequence));

    if (variant == Variant::Melee)
    {
        auto lungeSequence = std::make_unique<Sequence>();
        lungeSequence->addChild(std::make_unique<ConditionNode>([this](BTContext& ctx) {
            return ctx.player.getHp() > 0 &&
                   frenzied &&
                   (lungePhase != LungePhase::None ||
                    (lungeCooldownTimer <= 0.f &&
                     ctx.distanceToPlayer <=
                         GameConfig::PastLevel2::MeleeLungeRange));
        }));
        lungeSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
            return stepLunge(ctx.dt, ctx.player);
        }));
        root->addChild(std::move(lungeSequence));

        auto meleeSequence = std::make_unique<Sequence>();
        meleeSequence->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
            return ctx.player.getHp() > 0 &&
                   ctx.distanceToPlayer <= ctx.enemy.getAttackRange();
        }));
        meleeSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
            setFacingRight(ctx.player.getPosition().x >= getPosition().x);
            const bool attackReady = attackTimer <= 0.f;
            const NodeStatus status = stepAttack(ctx.dt, ctx.player);
            if (attackReady)
            {
                playAnimation("attack", true);
            }
            return status;
        }));
        root->addChild(std::move(meleeSequence));

        auto chaseSequence = std::make_unique<Sequence>();
        chaseSequence->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
            return ctx.player.getHp() > 0 &&
                   ctx.distanceToPlayer <= ctx.enemy.getDetectionRange();
        }));
        chaseSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
            return stepMeleeChase(ctx.dt, ctx.player);
        }));
        root->addChild(std::move(chaseSequence));
    }
    else
    {
        auto spearSequence = std::make_unique<Sequence>();
        spearSequence->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
            return ctx.player.getHp() > 0 &&
                   ctx.distanceToPlayer <= ctx.enemy.getDetectionRange();
        }));
        spearSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
            return stepSpearAttack(ctx.dt, ctx.player);
        }));
        root->addChild(std::move(spearSequence));
    }

    auto patrolSequence = std::make_unique<Sequence>();
    patrolSequence->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
        return ctx.enemy.hasPatrolPoints();
    }));
    patrolSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepPatrol(ctx.dt);
    }));
    root->addChild(std::move(patrolSequence));

    root->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepIdle(ctx.dt);
    }));
    behaviorTree = std::move(root);
}

void Caveman::updateAdditionalSystems(float deltaTime, Player& player)
{
    visualTimer += deltaTime;
    lungeCooldownTimer = std::max(0.f, lungeCooldownTimer - deltaTime);
    spearCooldownTimer = std::max(0.f, spearCooldownTimer - deltaTime);
    updateSpears(deltaTime, player);

    if (variant == Variant::Melee &&
        !frenzied &&
        getHp() > 0 &&
        getMaxHp() > 0 &&
        getHp() * 100 <=
            getMaxHp() * GameConfig::PastLevel2::MeleeFrenzyThresholdPercent)
    {
        frenzied = true;
        setCombatStats(
            GameConfig::PastLevel2::MeleeDetectionRange,
            GameConfig::PastLevel2::MeleeAttackRange,
            GameConfig::PastLevel2::MeleeFrenzyDamage,
            GameConfig::PastLevel2::MeleeFrenzyAttackCooldown,
            GameConfig::PastLevel2::MeleeExperienceReward);
    }
}

NodeStatus Caveman::stepMeleeChase(float deltaTime, const Player& player)
{
    const sf::Vector2f difference = player.getPosition() - getPosition();
    const float distance =
        std::sqrt(difference.x * difference.x + difference.y * difference.y);
    setFacingRight(difference.x >= 0.f);

    if (distance > 0.001f)
    {
        const float speedMultiplier = frenzied
            ? GameConfig::PastLevel2::MeleeFrenzyChaseMultiplier
            : 1.f;
        move(difference / distance, deltaTime * speedMultiplier);
    }
    else
    {
        move({0.f, 0.f}, deltaTime);
    }

    return NodeStatus::Running;
}

NodeStatus Caveman::stepLunge(float deltaTime, Player& player)
{
    const sf::Vector2f toPlayer = player.getPosition() - getPosition();
    const float distance =
        std::sqrt(toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y);

    if (lungePhase == LungePhase::None)
    {
        lungePhase = LungePhase::Retreat;
        retreatStartPosition = getPosition();
        lungePhaseTimer = 0.f;
        setFacingRight(toPlayer.x >= 0.f);
        move({0.f, 0.f}, deltaTime);
        return NodeStatus::Running;
    }

    if (lungePhase == LungePhase::Retreat)
    {
        sf::Vector2f retreatDirection = getPosition() - player.getPosition();
        float retreatDistance = std::sqrt(
            retreatDirection.x * retreatDirection.x +
            retreatDirection.y * retreatDirection.y);
        if (retreatDistance <= 0.001f)
        {
            retreatDirection = {isFacingRight() ? -1.f : 1.f, 0.f};
            retreatDistance = 1.f;
        }

        const sf::Vector2f fromStart = getPosition() - retreatStartPosition;
        const float distanceRetreated =
            std::sqrt(fromStart.x * fromStart.x + fromStart.y * fromStart.y);
        lungePhaseTimer += deltaTime;
        if (distanceRetreated >= GameConfig::PastLevel2::MeleeRetreatDistance ||
            lungePhaseTimer >=
                GameConfig::PastLevel2::MeleeRetreatMaximumDuration)
        {
            lungeDirection = distance > 0.001f
                ? toPlayer / distance
                : sf::Vector2f(isFacingRight() ? 1.f : -1.f, 0.f);
            lungePhase = LungePhase::Charge;
            lungePhaseTimer = GameConfig::PastLevel2::MeleeLungeDuration;
            lungeHitApplied = false;
            playAnimation("attack", true);
            return NodeStatus::Running;
        }

        retreatDirection /= retreatDistance;
        setFacingRight(retreatDirection.x >= 0.f);
        move(
            retreatDirection,
            deltaTime * GameConfig::PastLevel2::MeleeRetreatSpeedMultiplier);
        return NodeStatus::Running;
    }

    move(
        lungeDirection,
        deltaTime * GameConfig::PastLevel2::MeleeLungeSpeedMultiplier);
    const sf::Vector2f afterCharge = player.getPosition() - getPosition();
    const float distanceAfterCharge = std::sqrt(
        afterCharge.x * afterCharge.x + afterCharge.y * afterCharge.y);
    if (!lungeHitApplied &&
        distanceAfterCharge <= GameConfig::PastLevel2::MeleeAttackRange)
    {
        player.setHp(std::max(0, player.getHp() - attackDamage));
        lungeHitApplied = true;
    }

    lungePhaseTimer -= deltaTime;
    if (lungePhaseTimer <= 0.f)
    {
        lungePhase = LungePhase::None;
        lungeCooldownTimer = GameConfig::PastLevel2::MeleeLungeCooldown;
        move({0.f, 0.f}, deltaTime);
        return NodeStatus::Success;
    }

    return NodeStatus::Running;
}

NodeStatus Caveman::stepSpearAttack(float deltaTime, Player& player)
{
    const sf::Vector2f difference = player.getPosition() - getPosition();
    const float horizontalDistance = std::abs(difference.x);
    setFacingRight(difference.x >= 0.f);

    if (std::abs(difference.y) > GameConfig::PastLevel2::SpearLaneTolerance)
    {
        move({0.f, difference.y > 0.f ? 1.f : -1.f}, deltaTime);
        return NodeStatus::Running;
    }

    if (horizontalDistance > GameConfig::PastLevel2::SpearPreferredDistance)
    {
        move({difference.x > 0.f ? 1.f : -1.f, 0.f}, deltaTime);
        return NodeStatus::Running;
    }

    if (horizontalDistance < GameConfig::PastLevel2::SpearMinimumDistance)
    {
        move(
            {difference.x > 0.f ? -1.f : 1.f, 0.f},
            deltaTime * GameConfig::PastLevel2::SpearFleeSpeedMultiplier);
        return NodeStatus::Running;
    }

    move({0.f, 0.f}, deltaTime);
    if (spearCooldownTimer <= 0.f)
    {
        const float direction = difference.x >= 0.f ? 1.f : -1.f;
        spears.append({
            {
                getPosition().x +
                    direction * GameConfig::PastLevel2::SpearMuzzleOffset,
                getPosition().y - GameConfig::PastLevel2::SpearMuzzleHeight
            },
            direction,
            GameConfig::PastLevel2::SpearProjectileLifetime
        });
        playAnimation("spear", true);
        spearCooldownTimer = GameConfig::PastLevel2::SpearAttackCooldown;
    }

    return NodeStatus::Running;
}

void Caveman::updateSpears(float deltaTime, Player& player)
{
    static const Designar::DynArray<sf::FloatRect> noCollisionAreas;
    const Designar::DynArray<sf::FloatRect>& areas =
        collisionAreas != nullptr ? *collisionAreas : noCollisionAreas;

    for (std::size_t index = 0; index < spears.size();)
    {
        SpearProjectile& spear = spears[index];
        spear.remainingLifetime -= deltaTime;
        bool alive = spear.remainingLifetime > 0.f;
        const float travel = GameConfig::PastLevel2::SpearProjectileSpeed *
                             std::max(0.f, deltaTime);
        const int steps = std::max(
            1,
            static_cast<int>(std::ceil(
                travel / GameConfig::Bullet::CollisionStep)));

        for (int step = 0; alive && step < steps; ++step)
        {
            spear.position.x += spear.direction * travel / steps;
            const sf::FloatRect spearBounds(
                {
                    spear.position.x -
                        GameConfig::PastLevel2::SpearVisualLength * 0.5f,
                    spear.position.y -
                        GameConfig::PastLevel2::SpearProjectileRadius
                },
                {
                    GameConfig::PastLevel2::SpearVisualLength,
                    GameConfig::PastLevel2::SpearProjectileRadius * 2.f
                });

            if (spear.position.x < worldBounds.position.x ||
                spear.position.x > worldBounds.position.x + worldBounds.size.x ||
                spear.position.y < worldBounds.position.y ||
                spear.position.y > worldBounds.position.y + worldBounds.size.y)
            {
                alive = false;
                break;
            }

            for (std::size_t areaIndex = 0; areaIndex < areas.size(); ++areaIndex)
            {
                if (areas[areaIndex].findIntersection(spearBounds))
                {
                    alive = false;
                    break;
                }
            }
            if (!alive)
            {
                break;
            }

            const sf::Vector2f playerPosition = player.getPosition();
            const sf::FloatRect playerBounds(
                {
                    playerPosition.x - GameConfig::Bullet::TargetHalfWidth,
                    playerPosition.y - GameConfig::Bullet::TargetHeight
                },
                {
                    GameConfig::Bullet::TargetHalfWidth * 2.f,
                    GameConfig::Bullet::TargetHeight
                });
            if (playerBounds.findIntersection(spearBounds))
            {
                player.setHp(std::max(
                    0,
                    player.getHp() -
                        GameConfig::PastLevel2::SpearAttackDamage));
                alive = false;
            }
        }

        if (!alive)
        {
            spears.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }
}

void Caveman::draw(sf::RenderWindow& window)
{
    if (getHp() > 0)
    {
        const float pulse = 0.5f + 0.5f * std::sin(visualTimer * 5.f);
        const float radius = variant == Variant::Melee ? 26.f : 23.f;
        sf::CircleShape marker(radius);
        marker.setOrigin({radius, radius});
        marker.setScale({1.f, 0.35f});
        marker.setPosition(getPosition());
        marker.setFillColor(
            variant == Variant::Melee
                ? sf::Color(204, 132, 70, 105)
                : sf::Color(175, 205, 95, 105));
        if (frenzied)
        {
            marker.setFillColor(sf::Color(
                245,
                45,
                35,
                static_cast<std::uint8_t>(100.f + pulse * 90.f)));
        }
        window.draw(marker);
    }

    Enemy::draw(window);
    drawSpears(window);

    if (lungePhase == LungePhase::Retreat ||
        lungePhase == LungePhase::Charge)
    {
        sf::CircleShape alert(9.f);
        alert.setOrigin({9.f, 9.f});
        alert.setPosition({
            getPosition().x,
            getPosition().y - 115.f
        });
        alert.setFillColor(
            lungePhase == LungePhase::Charge
                ? sf::Color(245, 45, 35)
                : sf::Color(245, 180, 55));
        window.draw(alert);
    }
}

void Caveman::drawSpears(sf::RenderWindow& window) const
{
    for (std::size_t index = 0; index < spears.size(); ++index)
    {
        const SpearProjectile& spear = spears[index];
        sf::RectangleShape shaft({
            GameConfig::PastLevel2::SpearVisualLength,
            6.f
        });
        shaft.setOrigin({
            GameConfig::PastLevel2::SpearVisualLength * 0.5f,
            3.f
        });
        shaft.setPosition(spear.position);
        shaft.setFillColor(sf::Color(112, 73, 42));
        window.draw(shaft);

        const float tipRadius =
            GameConfig::PastLevel2::SpearProjectileRadius;
        sf::CircleShape tip(tipRadius, 3);
        tip.setOrigin({tipRadius, tipRadius});
        tip.setPosition({
            spear.position.x +
                spear.direction * GameConfig::PastLevel2::SpearVisualLength * 0.5f,
            spear.position.y
        });
        tip.setRotation(sf::degrees(spear.direction > 0.f ? 90.f : 270.f));
        tip.setFillColor(sf::Color(178, 169, 142));
        window.draw(tip);
    }
}
