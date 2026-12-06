#pragma once

#include "Enemy.hpp"

class Knight final : public Enemy
{
public:
    Knight();

    void updateCombat(float deltaTime, Player& player, float worldScale);

private:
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
