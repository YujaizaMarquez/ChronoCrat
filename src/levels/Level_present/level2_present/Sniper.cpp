#include "include/levels/Level_present/level2_present/Sniper.hpp"

#include "include/GameConfig.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
namespace Level2Config = GameConfig::PresentLevel2;
}

Sniper::Sniper(
    const sf::Vector2f& position,
    float scale)
    : worldScale(scale),
      shotTimer(Level2Config::SniperInitialShotDelay)
{
    if (!texture.loadFromFile(Level2Config::SniperSpritePath))
    {
        throw std::runtime_error(
            std::string("No se pudo cargar el francotirador: ") +
            Level2Config::SniperSpritePath);
    }

    texture.setSmooth(false);
    const int frameSize = std::max(1, static_cast<int>(texture.getSize().y));
    sprite.emplace(texture);
    sprite->setTextureRect(sf::IntRect({0, 0}, {frameSize, frameSize}));
    sprite->setOrigin({
        static_cast<float>(frameSize) * 0.5f,
        static_cast<float>(frameSize)
    });
    sprite->setScale({
        -scale * Level2Config::SniperVisualScale,
        scale * Level2Config::SniperVisualScale
    });

    setPosition(position);
    setMaxHp(Level2Config::SniperHealth);
    Entity::setHp(Level2Config::SniperHealth);
    setCombatStats(0.f, -1.f, 0, Level2Config::SniperShotInterval, 0);

    buildBehaviorTree();
}

void Sniper::activate()
{
    activated = true;
}

void Sniper::setProjectileCallback(ProjectileCallback callback)
{
    onFireProjectile = std::move(callback);
}

void Sniper::buildBehaviorTree()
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
            return stepDeath(context.dt, context.player);
        }));
    root->addChild(std::move(deathSequence));

    root->addChild(std::make_unique<ActionNode>(
        [this](BTContext& context)
        {
            move({0.f, 0.f}, context.dt);
            return NodeStatus::Success;
        }));

    behaviorTree = std::move(root);
}

void Sniper::updateAdditionalSystems(
    float deltaTime,
    Player& player)
{
    if (!sprite || getHp() <= 0)
    {
        return;
    }

    sprite->setPosition(getPosition());
    if (!activated)
    {
        return;
    }

    const int frameSize = std::max(1, static_cast<int>(texture.getSize().y));
    const int frameCount =
        std::max(1, static_cast<int>(texture.getSize().x) / frameSize);
    animationTimer += deltaTime;
    while (animationTimer >= Level2Config::SniperAnimationFrameDuration)
    {
        animationTimer -= Level2Config::SniperAnimationFrameDuration;
        frame = (frame + 1) % frameCount;
        sprite->setTextureRect(
            sf::IntRect({frame * frameSize, 0}, {frameSize, frameSize}));
    }

    shotTimer -= deltaTime;
    if (shotTimer <= 0.f)
    {
        ++shotsFired;
        const bool homesIn = shotsFired % 6 == 0;
        if (onFireProjectile)
        {
            onFireProjectile(
                getPosition() +
                    sf::Vector2f{
                        0.f,
                        Level2Config::SniperMuzzleOffsetY * worldScale
                    },
                homesIn);
        }
        shotTimer = Level2Config::SniperShotInterval;
    }
}

void Sniper::draw(sf::RenderWindow& window)
{
    if (sprite && getHp() > 0)
    {
        sprite->setPosition(getPosition());
        window.draw(*sprite);
    }
}

bool Sniper::shouldResolveWorldCollision() const
{
    return false;
}
