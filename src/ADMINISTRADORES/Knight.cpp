#include "Knight.hpp"
#include "GameConfig.hpp"
#include <algorithm>
#include <cmath>

Knight::Knight()
    : Enemy(GameConfig::Enemy::SoldierDataPath)
{
    setMaxHp(GameConfig::PastLevel3::KnightHealth);
    setHp(GameConfig::PastLevel3::KnightHealth);
    setVisualScale(GameConfig::PastLevel3::KnightVisualScale);
}

void Knight::updateCombat(float deltaTime, Player& player, float worldScale)
{
    const float dt = std::max(0.f, deltaTime);
    const sf::Vector2f difference = player.getPosition() - getPosition();
    const float distance = std::sqrt(
        difference.x * difference.x + difference.y * difference.y);
    const sf::Vector2f direction = distance > 0.f
        ? difference / distance
        : sf::Vector2f(1.f, 0.f);
    setFacingRight(difference.x >= 0.f);

    const auto moveKnight = [&](const sf::Vector2f& movement, float speed)
    {
        const float length = std::sqrt(
            movement.x * movement.x + movement.y * movement.y);
        if (length > 0.f)
        {
            setPosition(getPosition() + movement / length * speed * dt);
            playAnimation("walk");
        }
        else
        {
            playAnimation("idle");
        }
    };
    const auto strikePlayer = [&]()
    {
        if (distance <= GameConfig::PastLevel3::KnightStrikeRange * worldScale)
        {
            player.takeHazardDamage(
                GameConfig::PastLevel3::KnightStrikeDamage);
        }
    };

    actionTimer = std::max(0.f, actionTimer - dt);
    switch (action)
    {
        case Action::Approach:
            if (distance <=
                GameConfig::PastLevel3::KnightStrikeRange * worldScale)
            {
                action = Action::FirstStrike;
                actionTimer = 0.25f;
                strikeApplied = false;
                playAnimation("attack", true);
            }
            else
            {
                moveKnight(
                    direction,
                    GameConfig::PastLevel3::KnightApproachSpeed * worldScale);
            }
            break;
        case Action::FirstStrike:
            if (actionTimer <= 0.f && !strikeApplied)
            {
                strikePlayer();
                strikeApplied = true;
                action = Action::Retreat;
                actionTimer = GameConfig::PastLevel3::KnightRetreatDuration;
            }
            break;
        case Action::Retreat:
            moveKnight(
                {-direction.x, -direction.y},
                GameConfig::PastLevel3::KnightRetreatSpeed * worldScale);
            if (actionTimer <= 0.f)
            {
                action = Action::Charge;
            }
            break;
        case Action::Charge:
            if (distance <=
                GameConfig::PastLevel3::KnightStrikeRange * worldScale)
            {
                action = Action::ComboFirstStrike;
                actionTimer = GameConfig::PastLevel3::KnightComboInterval;
                strikeApplied = false;
                playAnimation("attack", true);
            }
            else
            {
                moveKnight(
                    direction,
                    GameConfig::PastLevel3::KnightChargeSpeed * worldScale);
            }
            break;
        case Action::ComboFirstStrike:
            if (actionTimer <= 0.f && !strikeApplied)
            {
                strikePlayer();
                strikeApplied = true;
                action = Action::ComboSecondStrike;
                actionTimer = GameConfig::PastLevel3::KnightComboInterval;
                strikeApplied = false;
                playAnimation("attack", true);
            }
            break;
        case Action::ComboSecondStrike:
            if (actionTimer <= 0.f && !strikeApplied)
            {
                strikePlayer();
                strikeApplied = true;
                action = Action::Dodge;
                actionTimer = GameConfig::PastLevel3::KnightDodgeDuration;
                dodgeDirection = difference.y >= 0.f ? 1 : -1;
            }
            break;
        case Action::Dodge:
            moveKnight(
                {-direction.x * 0.55f, static_cast<float>(dodgeDirection)},
                GameConfig::PastLevel3::KnightDodgeSpeed * worldScale);
            if (actionTimer <= 0.f)
            {
                action = Action::Approach;
            }
            break;
    }

    Enemy::update(dt);
}
