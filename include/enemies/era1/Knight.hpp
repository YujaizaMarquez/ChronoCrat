#pragma once

#include "include/enemies/shared/Enemy.hpp"
#include <cstddef>
#include <string>
#include <vector>

struct KnightData
{
    std::string jsonPath;
    int health = 0;
    int strikeDamage = 0;
    float visualScale = 1.f;
    float strikeRange = 0.f;
    float approachSpeed = 0.f;
    float retreatSpeed = 0.f;
    float chargeSpeed = 0.f;
    float dodgeSpeed = 0.f;
    float retreatDuration = 0.f;
    float firstStrikeWindup = 0.f;
    float comboInterval = 0.f;
    float dodgeDuration = 0.f;
    float dodgeHorizontalMultiplier = 0.f;
    float entryOffsetMapX = 0.f;
    std::size_t maximumActive = 0;
    std::vector<float> spawnMapPositions;
};

KnightData loadKnightData(const std::string& jsonPath);

class Knight final : public Enemy
{
public:
    explicit Knight(const KnightData& data);

    void updateCombat(float deltaTime, Player& player, float worldScale);
    void beginDeathAnimation();
    bool isDeathAnimationFinished() const;

private:
    KnightData data;
    bool deathAnimationStarted = false;

    enum class Action
    {
        Approach,
        FirstStrike,
        Retreat,
        Charge,
        ComboFirstStrike,
        ComboSecondStrike,
        Dodge
    };

    Action action = Action::Approach;
    float actionTimer = 0.f;
    bool strikeApplied = false;
    int dodgeDirection = 1;
};
