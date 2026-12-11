#include "include/levels/Level_present/PresentGuard.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
constexpr float GuardSpriteScale = 2.3f;
constexpr float DeathDuration = 0.55f;
constexpr float FormationArrivalTolerance = 10.f;
constexpr float FormationMoveSpeedMap = 240.f;
constexpr float AmbushMoveSpeedMap = 165.f;
}

void GuardTextures::load()
{
    load(
        "assets/level_maduro/guardias/guardia_caminando.png",
        "assets/level_maduro/guardias/guardia_atacando.png",
        "assets/level_maduro/guardias/disparando.png",
        "assets/level_maduro/guardias/muerte.png");
}

void GuardTextures::load(
    const char* walkPath,
    const char* attackPath,
    const char* firePath,
    const char* deathPath)
{
    auto loadTex = [](sf::Texture& tex, const char* path)
    {
        if (!tex.loadFromFile(path))
        {
            throw std::runtime_error(
                std::string("No se pudo cargar textura de guardia: ") + path);
        }
        tex.setSmooth(false);
    };

    loadTex(walk, walkPath);
    loadTex(attack, attackPath);
    loadTex(fire, firePath);
    loadTex(death, deathPath);
}

PresentGuard::PresentGuard(
    Role guardRole,
    const GuardTextures& sharedTextures,
    float scale)
    : role(guardRole),
      textures(sharedTextures),
      worldScale(scale),
      visualScale(GuardSpriteScale)
{
    if (role == Role::AmbushMelee)
    {
        setMaxHp(170);
        Entity::setHp(170);
        setCombatStats(1600.f, 76.f, 12, 1.05f, 20);
        moveSpeed = AmbushMoveSpeedMap * worldScale;
        switchVisualClip(VisualClip::Walk, true);
    }
    else if (role == Role::ShieldFormation)
    {
        setMaxHp(210);
        Entity::setHp(210);
        setCombatStats(1500.f, 78.f, 14, 1.15f, 25);
        moveSpeed = FormationMoveSpeedMap * worldScale;
        shotCooldown = 2.6f;
        shotTimer = 1.2f;
        rangedDamage = 6;
        switchVisualClip(VisualClip::Fire, true);
    }
    else
    {
        setMaxHp(180);
        Entity::setHp(180);
        setCombatStats(
            GameConfig::PresentLevel3::GuardDetectionRangeMap * worldScale,
            82.f * worldScale,
            10,
            1.2f,
            25);
        moveSpeed = FormationMoveSpeedMap * worldScale;
        rangedAttackRange =
            GameConfig::PresentLevel3::GuardRangedAttackRangeMap * worldScale;
        shotCooldown = 2.2f;
        shotTimer = 1.f;
        rangedDamage = 8;
        switchVisualClip(VisualClip::Walk, true);
    }

    buildBehaviorTree();
}

void PresentGuard::switchVisualClip(VisualClip clip, bool loop)
{
    if (guardSprite.has_value() && activeClip == clip)
    {
        return;
    }

    activeClip = clip;
    const sf::Texture* tex = &textures.walk;
    float frameDuration = 0.12f;

    switch (clip)
    {
        case VisualClip::Walk:
            tex = &textures.walk;
            frameDuration = 0.12f;
            break;
        case VisualClip::Attack:
            tex = &textures.attack;
            frameDuration = 0.10f;
            break;
        case VisualClip::Fire:
            tex = &textures.fire;
            frameDuration = 0.13f;
            break;
        case VisualClip::Death:
            tex = &textures.death;
            frameDuration = 0.11f;
            break;
    }

    const sf::Vector2u size = tex->getSize();
    const int frameH = std::max(1, static_cast<int>(size.y));
    const int frameW = frameH;
    const int frameCount = std::max(1, static_cast<int>(size.x) / frameW);

    guardSprite.emplace(*tex);
    guardSprite->setTextureRect(sf::IntRect({0, 0}, {frameW, frameH}));
    guardSprite->setOrigin({
        static_cast<float>(frameW) * 0.5f,
        static_cast<float>(frameH)
    });

    guardAnimation.emplace(frameW, frameH);
    guardAnimation->attachSprite(*guardSprite);
    guardAnimation->addClip("clip", 0, frameCount, frameDuration, loop);
    guardAnimation->play("clip", true);
}

void PresentGuard::setFormationSlot(
    std::size_t slotIndex,
    const sf::Vector2f& targetPos)
{
    formationSlot = slotIndex;
    formationTarget = targetPos;
}

void PresentGuard::updateFormationTarget(const sf::Vector2f& targetPos)
{
    formationTarget = targetPos;
}

std::size_t PresentGuard::getFormationSlot() const
{
    return formationSlot;
}

PresentGuard::Role PresentGuard::getRole() const
{
    return role;
}

void PresentGuard::setProjectileCallback(ProjectileCallback callback)
{
    onFireProjectile = std::move(callback);
}

void PresentGuard::setStaggerCooldown(float initialCooldown)
{
    shotTimer = std::max(0.25f, initialCooldown);
}

void PresentGuard::setGuardVisualScale(float scale)
{
    visualScale = std::max(0.1f, scale);
}

void PresentGuard::setRangedAttackStats(
    float range,
    int damage,
    float cooldown)
{
    rangedAttackRange = std::max(0.f, range);
    rangedDamage = std::max(0, damage);
    shotCooldown = std::max(0.1f, cooldown);
    shotTimer = shotCooldown;
}

void PresentGuard::setHp(int newHp)
{
    const int current = getHp();
    Entity::setHp(newHp);
    if (newHp < current)
    {
        hitFlashTimer = 0.12f;
    }
    if (getHp() <= 0 && !dying)
    {
        dying = true;
        deathTimer = 0.f;
        switchVisualClip(VisualClip::Death, false);
    }
}

void PresentGuard::buildBehaviorTree()
{
    auto root = std::make_unique<Selector>();

    // 1. Muerte
    auto deathSeq = std::make_unique<Sequence>();
    deathSeq->addChild(std::make_unique<ConditionNode>(
        [this](BTContext&) { return getHp() <= 0 || dying; }));
    deathSeq->addChild(std::make_unique<ActionNode>(
        [this](BTContext& ctx) { return stepGuardDeath(ctx.dt, ctx.player); }));
    root->addChild(std::move(deathSeq));

    if (role == Role::PursuitShooter)
    {
        auto meleeSeq = std::make_unique<Sequence>();
        meleeSeq->addChild(std::make_unique<ConditionNode>(
            [this](BTContext& ctx)
            {
                return !ctx.player.isDead() &&
                       ctx.distanceToPlayer <= attackRange;
            }));
        meleeSeq->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx)
            {
                return stepGuardMelee(ctx.dt, ctx.player);
            }));
        root->addChild(std::move(meleeSeq));

        auto rangedSeq = std::make_unique<Sequence>();
        rangedSeq->addChild(std::make_unique<ConditionNode>(
            [this](BTContext& ctx)
            {
                return !ctx.player.isDead() &&
                       ctx.distanceToPlayer <= rangedAttackRange &&
                       shotTimer <= 0.f;
            }));
        rangedSeq->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx)
            {
                return stepGuardRangedShot(ctx.dt, ctx.player);
            }));
        root->addChild(std::move(rangedSeq));

        auto chaseSeq = std::make_unique<Sequence>();
        chaseSeq->addChild(std::make_unique<ConditionNode>(
            [this](BTContext& ctx)
            {
                return !ctx.player.isDead() &&
                       ctx.distanceToPlayer > rangedAttackRange &&
                       ctx.distanceToPlayer <= detectionRange;
            }));
        chaseSeq->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx)
            {
                return stepGuardChase(ctx.dt, ctx.player);
            }));
        root->addChild(std::move(chaseSeq));

        root->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx)
            {
                return stepGuardHold(ctx.dt, ctx.player);
            }));
    }
    else if (role == Role::ShieldFormation)
    {
        // 2. Marchar hasta ocupar su ranura del anillo escudo de Maduro
        auto formationSeq = std::make_unique<Sequence>();
        formationSeq->addChild(std::make_unique<ConditionNode>(
            [this](BTContext&)
            {
                const sf::Vector2f diff = formationTarget - getPosition();
                return std::hypot(diff.x, diff.y) > FormationArrivalTolerance;
            }));
        formationSeq->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx)
            {
                return stepMarchToFormation(ctx.dt, ctx.player);
            }));
        root->addChild(std::move(formationSeq));

        // 3. Golpe cuerpo a cuerpo si el jugador se pega al escudo
        auto meleeSeq = std::make_unique<Sequence>();
        meleeSeq->addChild(std::make_unique<ConditionNode>(
            [this](BTContext& ctx)
            {
                return !ctx.player.isDead() && ctx.distanceToPlayer <= attackRange;
            }));
        meleeSeq->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx) { return stepGuardMelee(ctx.dt, ctx.player); }));
        root->addChild(std::move(meleeSeq));

        // 4. Disparo coordinado desde la formación escudo
        auto rangedSeq = std::make_unique<Sequence>();
        rangedSeq->addChild(std::make_unique<ConditionNode>(
            [this](BTContext& ctx)
            {
                return !ctx.player.isDead() &&
                       ctx.distanceToPlayer <= detectionRange &&
                       shotTimer <= 0.f;
            }));
        rangedSeq->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx)
            {
                return stepGuardRangedShot(ctx.dt, ctx.player);
            }));
        root->addChild(std::move(rangedSeq));

        // 5. Mantener guardia apuntando al jugador
        root->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx) { return stepGuardHold(ctx.dt, ctx.player); }));
    }
    else
    {
        // Guardia de emboscada: cuerpo a cuerpo -> persecución -> espera
        auto meleeSeq = std::make_unique<Sequence>();
        meleeSeq->addChild(std::make_unique<ConditionNode>(
            [this](BTContext& ctx)
            {
                return !ctx.player.isDead() && ctx.distanceToPlayer <= attackRange;
            }));
        meleeSeq->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx) { return stepGuardMelee(ctx.dt, ctx.player); }));
        root->addChild(std::move(meleeSeq));

        auto chaseSeq = std::make_unique<Sequence>();
        chaseSeq->addChild(std::make_unique<ConditionNode>(
            [this](BTContext& ctx)
            {
                return !ctx.player.isDead() && ctx.distanceToPlayer <= detectionRange;
            }));
        chaseSeq->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx) { return stepGuardChase(ctx.dt, ctx.player); }));
        root->addChild(std::move(chaseSeq));

        root->addChild(std::make_unique<ActionNode>(
            [this](BTContext& ctx) { return stepGuardHold(ctx.dt, ctx.player); }));
    }

    behaviorTree = std::move(root);
}

NodeStatus PresentGuard::stepGuardDeath(float dt, Player& player)
{
    dying = true;
    switchVisualClip(VisualClip::Death, false);
    deathTimer += std::max(0.f, dt);

    if (!rewardGranted)
    {
        player.addExp(expReward);
        rewardGranted = true;
    }

    if (deathTimer >= DeathDuration || (guardAnimation && guardAnimation->isFinished()))
    {
        dead = true;
        return NodeStatus::Success;
    }
    return NodeStatus::Running;
}

NodeStatus PresentGuard::stepMarchToFormation(float dt, const Player& player)
{
    switchVisualClip(VisualClip::Walk, true);
    const sf::Vector2f pos = getPosition();
    const sf::Vector2f toSlot = formationTarget - pos;
    const float dist = std::hypot(toSlot.x, toSlot.y);
    const float step = moveSpeed * std::max(0.f, dt);

    if (dist <= step || dist <= 0.001f)
    {
        setPosition(formationTarget);
    }
    else
    {
        setPosition(pos + (toSlot / dist) * step);
    }

    setFacingRight(player.getPosition().x >= getPosition().x);
    return NodeStatus::Running;
}

NodeStatus PresentGuard::stepGuardMelee(float dt, Player& player)
{
    switchVisualClip(VisualClip::Attack, true);
    setFacingRight(player.getPosition().x >= getPosition().x);

    if (attackTimer <= 0.f)
    {
        player.setHp(player.getHp() - attackDamage);
        attackTimer = attackCooldown;
    }
    (void)dt;
    return NodeStatus::Running;
}

NodeStatus PresentGuard::stepGuardRangedShot(float, const Player& player)
{
    switchVisualClip(VisualClip::Fire, true);
    const bool facingRight = player.getPosition().x >= getPosition().x;
    setFacingRight(facingRight);

    if (onFireProjectile)
    {
        const sf::Vector2f pos = getPosition();
        const sf::Vector2f muzzle{
            pos.x + (facingRight ? 28.f : -28.f),
            pos.y - 68.f
        };
        onFireProjectile(muzzle, rangedDamage);
    }

    shotTimer = shotCooldown;
    return NodeStatus::Success;
}

NodeStatus PresentGuard::stepGuardChase(float dt, const Player& player)
{
    switchVisualClip(VisualClip::Walk, true);
    const sf::Vector2f pos = getPosition();
    const sf::Vector2f toPlayer = player.getPosition() - pos;
    const float dist = std::hypot(toPlayer.x, toPlayer.y);

    if (dist > 1.f)
    {
        const float step = moveSpeed * std::max(0.f, dt);
        setPosition(pos + (toPlayer / dist) * step);
        setFacingRight(toPlayer.x >= 0.f);
    }
    return NodeStatus::Running;
}

NodeStatus PresentGuard::stepGuardHold(float, const Player& player)
{
    switchVisualClip(
        role == Role::AmbushMelee ? VisualClip::Walk : VisualClip::Fire,
        true);
    setFacingRight(player.getPosition().x >= getPosition().x);
    return NodeStatus::Success;
}

void PresentGuard::updateAdditionalSystems(float dt, Player&)
{
    const float safeDt = std::max(0.f, dt);
    shotTimer = std::max(0.f, shotTimer - safeDt);
    hitFlashTimer = std::max(0.f, hitFlashTimer - safeDt);

    if (guardAnimation)
    {
        guardAnimation->update(safeDt);
    }
    if (guardSprite)
    {
        const float scaleX = isFacingRight() ? visualScale : -visualScale;
        guardSprite->setScale({scaleX, visualScale});
        guardSprite->setPosition(getPosition());
        guardSprite->setColor(
            hitFlashTimer > 0.f ? sf::Color(255, 160, 160) : sf::Color::White);
    }
}

void PresentGuard::draw(sf::RenderWindow& window)
{
    if (guardSprite)
    {
        window.draw(*guardSprite);
    }
}