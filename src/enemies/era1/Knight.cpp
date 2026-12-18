#include "include/enemies/era1/Knight.hpp"
#include "include/json.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

KnightData loadKnightData(const std::string& jsonPath)
{
    std::ifstream file(jsonPath);
    if (!file.is_open())
    {
        throw std::runtime_error(
            "No se pudo abrir la configuracion del caballero: " + jsonPath);
    }

    nlohmann::json json;
    file >> json;
    if (!json.is_object())
    {
        throw std::runtime_error(
            "La configuracion del caballero debe ser un objeto JSON: " +
            jsonPath);
    }

    const auto& combat = json.at("combat");
    const auto& spawn = json.at("spawn");

    KnightData data;
    data.jsonPath = jsonPath;
    data.health = json.at("maxHp").get<int>();
    data.visualScale = json.at("visualScale").get<float>();
    data.strikeDamage = json.at("attack").get<int>();
    data.approachSpeed = json.at("speed").get<float>();
    data.strikeRange = combat.at("strikeRange").get<float>();
    data.retreatSpeed = combat.at("retreatSpeed").get<float>();
    data.chargeSpeed = combat.at("chargeSpeed").get<float>();
    data.dodgeSpeed = combat.at("dodgeSpeed").get<float>();
    data.retreatDuration = combat.at("retreatDuration").get<float>();
    data.firstStrikeWindup =
        combat.at("firstStrikeWindup").get<float>();
    data.comboInterval = combat.at("comboInterval").get<float>();
    data.dodgeDuration = combat.at("dodgeDuration").get<float>();
    data.dodgeHorizontalMultiplier =
        combat.at("dodgeHorizontalMultiplier").get<float>();
    data.entryOffsetMapX =
        spawn.at("entryOffsetMapX").get<float>();
    data.maximumActive = spawn.at("maximumActive").get<std::size_t>();
    data.spawnMapPositions =
        spawn.at("mapPositions").get<std::vector<float>>();

    if (data.health <= 0 || data.visualScale <= 0.f ||
        data.strikeRange <= 0.f || data.entryOffsetMapX <= 0.f ||
        data.maximumActive == 0 || data.spawnMapPositions.empty() ||
        !std::is_sorted(
            data.spawnMapPositions.begin(),
            data.spawnMapPositions.end()))
    {
        throw std::runtime_error(
            "La configuracion del caballero contiene valores invalidos: " +
            jsonPath);
    }

    return data;
}

Knight::Knight(const KnightData& knightData)
    : Enemy(),
      data(knightData)
{
    if (!loadFromJson(data.jsonPath))
    {
        throw std::runtime_error(
            "No se pudo cargar el JSON del caballero medieval");
    }
    setMaxHp(data.health);
    setHp(data.health);
    setVisualScale(data.visualScale);
}

void Knight::beginDeathAnimation()
{
    if (deathAnimationStarted)
    {
        return;
    }

    deathAnimationStarted = true;
    if (hasAnimationClip("die"))
    {
        playAnimation("die", true);
    }
}

bool Knight::isDeathAnimationFinished() const
{
    return !hasAnimationClip("die") || isAnimationFinished();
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
            playMovementAnimation(true);
        }
        else
        {
            playMovementAnimation(false);
        }
    };
    const auto strikePlayer = [&]()
    {
        if (distance <= data.strikeRange * worldScale)
        {
            player.takeHazardDamage(data.strikeDamage);
        }
    };

    actionTimer = std::max(0.f, actionTimer - dt);
    switch (action)
    {
        case Action::Approach:
            if (distance <=
                data.strikeRange * worldScale)
            {
                action = Action::FirstStrike;
                actionTimer = data.firstStrikeWindup;
                strikeApplied = false;
                playAnimation("attack", true);
            }
            else
            {
                moveKnight(
                    direction,
                    data.approachSpeed * worldScale);
            }
            break;
        case Action::FirstStrike:
            if (actionTimer <= 0.f && !strikeApplied)
            {
                strikePlayer();
                strikeApplied = true;
                action = Action::Retreat;
                actionTimer = data.retreatDuration;
            }
            break;
        case Action::Retreat:
            moveKnight(
                {-direction.x, -direction.y},
                data.retreatSpeed * worldScale);
            if (actionTimer <= 0.f)
            {
                action = Action::Charge;
            }
            break;
        case Action::Charge:
            if (distance <=
                data.strikeRange * worldScale)
            {
                action = Action::ComboFirstStrike;
                actionTimer = data.comboInterval;
                strikeApplied = false;
                playAnimation("attack", true);
            }
            else
            {
                moveKnight(
                    direction,
                    data.chargeSpeed * worldScale);
            }
            break;
        case Action::ComboFirstStrike:
            if (actionTimer <= 0.f && !strikeApplied)
            {
                strikePlayer();
                strikeApplied = true;
                action = Action::ComboSecondStrike;
                actionTimer = data.comboInterval;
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
                actionTimer = data.dodgeDuration;
                dodgeDirection = difference.y >= 0.f ? 1 : -1;
            }
            break;
        case Action::Dodge:
            moveKnight(
                {
                    -direction.x * data.dodgeHorizontalMultiplier,
                    static_cast<float>(dodgeDirection)
                },
                data.dodgeSpeed * worldScale);
            if (actionTimer <= 0.f)
            {
                action = Action::Approach;
            }
            break;
    }

    Enemy::update(dt);
}
