#include "include/enemies/era1/Dinosaur.hpp"
#include <algorithm>
#include <cmath>
#include <memory>

Dinosaur::Dinosaur()
    : Enemy(GameConfig::PastLevel2::DinosaurDataPath),
      observedHealth(getHp())
{
    setCombatStats(
        GameConfig::PastLevel2::DinosaurDetectionRange,
        GameConfig::PastLevel2::DinosaurAttackRange,
        GameConfig::PastLevel2::DinosaurAttackDamage,
        GameConfig::PastLevel2::DinosaurAttackCooldown,
        GameConfig::PastLevel2::DinosaurExperienceReward);
}

void Dinosaur::buildBehaviorTree()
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

    auto retreatSequence = std::make_unique<Sequence>();
    retreatSequence->addChild(std::make_unique<ConditionNode>([this](BTContext&) {
        return retreatTimer > 0.f;
    }));
    retreatSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepRetreat(ctx.dt, ctx.player);
    }));
    root->addChild(std::move(retreatSequence));

    auto biteSequence = std::make_unique<Sequence>();
    biteSequence->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
        return ctx.player.getHp() > 0 &&
               ctx.distanceToPlayer <= ctx.enemy.getAttackRange();
    }));
    biteSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepBite(ctx.dt, ctx.player);
    }));
    root->addChild(std::move(biteSequence));

    auto chaseSequence = std::make_unique<Sequence>();
    chaseSequence->addChild(std::make_unique<ConditionNode>([](BTContext& ctx) {
        return ctx.player.getHp() > 0 &&
               ctx.distanceToPlayer <= ctx.enemy.getDetectionRange();
    }));
    chaseSequence->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepChase(ctx.dt, ctx.player);
    }));
    root->addChild(std::move(chaseSequence));

    root->addChild(std::make_unique<ActionNode>([this](BTContext& ctx) {
        return stepIdle(ctx.dt);
    }));
    behaviorTree = std::move(root);
}

void Dinosaur::updateAdditionalSystems(float deltaTime, Player&)
{
    const int currentHealth = getHp();
    if (currentHealth < observedHealth)
    {
        retreatTimer = GameConfig::PastLevel2::DinosaurRetreatDuration;
    }
    else
    {
        retreatTimer = std::max(0.f, retreatTimer - deltaTime);
    }
    observedHealth = currentHealth;
}

NodeStatus Dinosaur::stepBite(float deltaTime, Player& player)
{
    const sf::Vector2f difference = player.getPosition() - getPosition();
    setFacingRight(difference.x >= 0.f);
    move({0.f, 0.f}, deltaTime);

    if (attackTimer <= 0.f)
    {
        player.setHp(player.getHp() - attackDamage);
        attackTimer = attackCooldown;
        playAnimation("attack", true);
    }

    return NodeStatus::Running;
}

NodeStatus Dinosaur::stepChase(float deltaTime, const Player& player)
{
    const sf::Vector2f difference = player.getPosition() - getPosition();
    const float distance =
        std::sqrt(difference.x * difference.x + difference.y * difference.y);
    setFacingRight(difference.x >= 0.f);
    if (distance > 0.001f)
    {
        move(difference / distance, deltaTime);
    }
    else
    {
        move({0.f, 0.f}, deltaTime);
    }

    return NodeStatus::Running;
}

NodeStatus Dinosaur::stepRetreat(float deltaTime, const Player& player)
{
    sf::Vector2f direction = getPosition() - player.getPosition();
    const float distance =
        std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (distance <= 0.001f)
    {
        direction = {isFacingRight() ? -1.f : 1.f, 0.f};
    }
    else
    {
        direction /= distance;
    }

    setFacingRight(direction.x >= 0.f);
    move(
        direction,
        deltaTime * GameConfig::PastLevel2::DinosaurRetreatSpeedMultiplier);
    return NodeStatus::Running;
}
