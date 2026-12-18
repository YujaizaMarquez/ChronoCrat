#include "include/enemies/era2/Scientist.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

Scientist::Scientist()
    : Enemy("data/cientifico1.json")
{
    addAnimationClip("shoot", 0, 5, 0.1f, true);
    setCombatStats(
        GameConfig::Level2::ScientistDetectionRange,
        GameConfig::Level2::ScientistAttackRange,
        GameConfig::Level2::ScientistProjectileDamage,
        GameConfig::Level2::ScientistShotCooldown,
        GameConfig::Enemy::ExperienceReward);
}

void Scientist::setCollisionGeometry(
    const Designar::DynArray<sf::FloatRect>& projectileAreas,
    const sf::FloatRect& bounds)
{
    projectileCollisionAreas = &projectileAreas;
    worldBounds = bounds;
}

void Scientist::setSquadSlot(
    std::size_t slot,
    std::size_t squadSize,
    float worldScale)
{
    squadSize = std::max<std::size_t>(1, squadSize);
    const std::size_t flankerCount =
        squadSize == 1 ? 0 : (squadSize + 1) / 2;

    isFlanker = false;
    flankOffset = {0.f, 0.f};
    meleeRange = GameConfig::Soldier::MeleeRange * worldScale;
    laneTolerance = GameConfig::Soldier::LaneTolerance * worldScale;
    flankArrivalDistance =
        GameConfig::Soldier::FlankArrivalDistance * worldScale;
    flankReachedDistance =
        GameConfig::Soldier::FlankReachedDistance * worldScale;
    shotTimer = shotCooldown * GameConfig::Soldier::SquadShotStagger *
                static_cast<float>(slot) /
                static_cast<float>(squadSize);

    if (slot < flankerCount)
    {
        const float angle = GameConfig::Soldier::FlankStartAngleRadians +
            GameConfig::Soldier::FullCircleRadians *
                static_cast<float>(slot) /
                static_cast<float>(flankerCount);

        isFlanker = true;
        flankOffset = {
            std::cos(angle) * GameConfig::Soldier::FlankRadius * worldScale,
            std::sin(angle) * GameConfig::Soldier::FlankRadius * worldScale
        };
        preferredDistance =
            GameConfig::Soldier::MeleeRange * worldScale;
        minimumDistance = 0.f;
        return;
    }

    const std::size_t rangedCount = squadSize - flankerCount;
    const std::size_t rangedIndex = slot - flankerCount;
    preferredDistance = rangedCount == 1
        ? GameConfig::Soldier::SingleShooterDistance * worldScale
        : (GameConfig::Soldier::ClosestShooterDistance +
           (GameConfig::Soldier::FarthestShooterDistance -
            GameConfig::Soldier::ClosestShooterDistance) *
               static_cast<float>(rangedIndex) /
               static_cast<float>(rangedCount - 1)) * worldScale;
    minimumDistance =
        preferredDistance * GameConfig::Soldier::MinimumDistanceRatio;
}

void Scientist::buildBehaviorTree()
{
    auto root = std::make_unique<Selector>();

    auto deathSequence = std::make_unique<Sequence>();
    deathSequence->addChild(std::make_unique<ConditionNode>(
        [](BTContext& context)
        {
            return context.enemy.getHp() <= 0;
        }));
    deathSequence->addChild(std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            setShootingAnimation(false);
            return stepDeath(context.dt, context.player);
        }));

    auto meleeSequence = std::make_unique<Sequence>();
    meleeSequence->addChild(std::make_unique<ConditionNode>(
        [this](BTContext& context)
        {
            return context.player.getHp() > 0 &&
                   context.distanceToPlayer <= meleeRange &&
                   (!isFlanker || hasReachedFlankPosition(context.player));
        }));
    meleeSequence->addChild(std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            setShootingAnimation(false);
            Enemy::updateAttack(context.dt, context.player);
            return NodeStatus::Running;
        }));

    auto approachSequence = std::make_unique<Sequence>();
    approachSequence->addChild(std::make_unique<ConditionNode>(
        [this](BTContext& context)
        {
            return context.player.getHp() > 0 &&
                   context.distanceToPlayer <= context.enemy.getDetectionRange() &&
                   (isFlanker
                        ? !hasReachedFlankPosition(context.player)
                        : context.distanceToPlayer > preferredDistance);
        }));
    approachSequence->addChild(std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            updateChase(context.dt, context.player);
            return NodeStatus::Running;
        }));

    auto rangedSequence = std::make_unique<Sequence>();
    rangedSequence->addChild(std::make_unique<ConditionNode>(
        [](BTContext& context)
        {
            return context.player.getHp() > 0 &&
                   context.distanceToPlayer <=
                       context.enemy.getDetectionRange();
        }));
    rangedSequence->addChild(std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            updateAttack(context.dt, context.player);
            return NodeStatus::Running;
        }));

    auto patrolSequence = std::make_unique<Sequence>();
    patrolSequence->addChild(std::make_unique<ConditionNode>(
        [](BTContext& context)
        {
            return context.enemy.hasPatrolPoints();
        }));
    patrolSequence->addChild(std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            return stepPatrol(context.dt);
        }));

    auto idleAction = std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            setShootingAnimation(false);
            return stepIdle(context.dt);
        });

    root->addChild(std::move(deathSequence));
    root->addChild(std::move(meleeSequence));
    root->addChild(std::move(approachSequence));
    root->addChild(std::move(rangedSequence));
    root->addChild(std::move(patrolSequence));
    root->addChild(std::move(idleAction));
    behaviorTree = std::move(root);
}

void Scientist::updateAdditionalSystems(float deltaTime, Player& player)
{
    shotTimer = std::max(0.f, shotTimer - deltaTime);

    static const Designar::DynArray<sf::FloatRect> noCollisionAreas;
    const Designar::DynArray<sf::FloatRect>& areas =
        projectileCollisionAreas != nullptr
            ? *projectileCollisionAreas
            : noCollisionAreas;

    for (std::size_t index = 0; index < projectiles.size();)
    {
        if (!projectiles[index].update(
                deltaTime,
                player,
                areas,
                worldBounds,
                projectileHitCallback))
        {
            projectiles.remove_pos(index);
        }
        else
        {
            ++index;
        }
    }
}

void Scientist::updateChase(
    float deltaTime,
    const Player& player)
{
    if (isFlanker)
    {
        const sf::Vector2f targetPosition =
            player.getPosition() + flankOffset;
        const sf::Vector2f difference = targetPosition - getPosition();
        const float distance =
            std::sqrt(difference.x * difference.x + difference.y * difference.y);
        setFacingRight(player.getPosition().x >= getPosition().x);
        setShootingAnimation(false);

        if (distance > flankArrivalDistance)
        {
            move(difference / distance, deltaTime);
        }
        else
        {
            move({0.f, 0.f}, deltaTime);
        }
        return;
    }

    const sf::Vector2f difference =
        player.getPosition() - getPosition();
    setFacingRight(difference.x >= 0.f);
    setShootingAnimation(false);

    if (std::abs(difference.y) > laneTolerance)
    {
        move({0.f, difference.y > 0.f ? 1.f : -1.f}, deltaTime);
        return;
    }

    if (std::abs(difference.x) > preferredDistance)
    {
        move({difference.x > 0.f ? 1.f : -1.f, 0.f}, deltaTime);
        return;
    }

    move({0.f, 0.f}, deltaTime);
}

void Scientist::updateAttack(float deltaTime, Player& player)
{
    const sf::Vector2f difference =
        player.getPosition() - getPosition();
    const float horizontalDistance = std::abs(difference.x);
    const float laneDifference = difference.y;
    const bool playerIsRight = difference.x >= 0.f;
    setFacingRight(playerIsRight);

    const float distanceSquared =
        difference.x * difference.x + difference.y * difference.y;
    if (distanceSquared <= meleeRange * meleeRange)
    {
        setShootingAnimation(false);
        Enemy::updateAttack(deltaTime, player);
        return;
    }

    if (std::abs(laneDifference) > laneTolerance)
    {
        setShootingAnimation(false);
        move({0.f, laneDifference > 0.f ? 1.f : -1.f}, deltaTime);
        return;
    }

    if (horizontalDistance > preferredDistance)
    {
        setShootingAnimation(false);
        move({playerIsRight ? 1.f : -1.f, 0.f}, deltaTime);
        return;
    }

    if (horizontalDistance < minimumDistance)
    {
        setShootingAnimation(false);
        move({playerIsRight ? -1.f : 1.f, 0.f}, deltaTime);
        return;
    }

    move({0.f, 0.f}, deltaTime);
    setShootingAnimation(true);

    if (shotTimer > 0.f || !hasLineOfSight(player.getPosition()))
    {
        return;
    }

    const float direction = playerIsRight ? 1.f : -1.f;
    projectiles.append(Bullet(
        {
            getPosition().x +
                direction * GameConfig::Level2::ScientistMuzzleOffset,
            getPosition().y -
                GameConfig::Level2::ScientistMuzzleHeight
        },
        direction,
        GameConfig::Level2::ScientistProjectileSpeed,
        GameConfig::Level2::ScientistProjectileDamage,
        GameConfig::Level2::ScientistProjectileColor,
        GameConfig::Level2::ScientistProjectileRadius));
    shotTimer = shotCooldown;
}

bool Scientist::hasReachedFlankPosition(const Player& player) const
{
    const sf::Vector2f targetPosition =
        player.getPosition() + flankOffset;
    const sf::Vector2f difference = targetPosition - getPosition();
    return difference.x * difference.x + difference.y * difference.y <=
           flankReachedDistance * flankReachedDistance;
}

bool Scientist::hasLineOfSight(const sf::Vector2f& target) const
{
    if (projectileCollisionAreas == nullptr)
    {
        return true;
    }

    const float startX = getPosition().x;
    const float endX = target.x;
    const int steps = std::max(
        1,
        static_cast<int>(std::ceil(
            std::abs(endX - startX) /
            GameConfig::Bullet::CollisionStep)));

    for (int step = 1; step < steps; ++step)
    {
        const float fraction =
            static_cast<float>(step) / static_cast<float>(steps);
        const sf::Vector2f point(
            startX + (endX - startX) * fraction,
            getPosition().y -
                GameConfig::Level2::ScientistMuzzleHeight);
        const sf::FloatRect projectileBounds(
            {
                point.x - GameConfig::Bullet::Radius,
                point.y - GameConfig::Bullet::Radius
            },
            {
                GameConfig::Bullet::Radius * 2.f,
                GameConfig::Bullet::Radius * 2.f
            });

        for (std::size_t index = 0;
             index < projectileCollisionAreas->size();
             ++index)
        {
            if ((*projectileCollisionAreas)[index]
                    .findIntersection(projectileBounds))
            {
                return false;
            }
        }
    }

    return true;
}

void Scientist::setShootingAnimation(bool active)
{
    if (shootingAnimationActive == active)
    {
        if (active)
        {
            playAnimation("shoot");
        }
        return;
    }

    const std::string& spritePath = active
        ? GameConfig::Level2::ScientistAttackSpritePath
        : "assets/level_pandemia/transparente_cientifico_1_caminando.png";
    if (!loadSpriteSheet(spritePath, 64, 64))
    {
        throw std::runtime_error(
            "No se pudo cargar el spritesheet del cientifico");
    }

    shootingAnimationActive = active;
    playAnimation(active ? "shoot" : "walk", true);
}

void Scientist::draw(sf::RenderWindow& window)
{
    Enemy::draw(window);
    for (const Bullet& projectile : projectiles)
    {
        projectile.draw(window);
    }
}